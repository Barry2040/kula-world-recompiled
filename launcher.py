"""Kula World Recompiled – Launcher

Spieler bringen ihr eigenes Disc-Image (.cue + .bin, PAL SCES-01000) mit. Der Launcher
  1. prüft das Image (SHA1 der Haupt-exe),
  2. holt einmalig Toolchain + psxrecomp (feste Versionen) und übersetzt den Spielcode
     der Disc mit psxrecomp in eine native Windows-exe (läuft beim Spieler, nichts wird verteilt),
  3. startet diese exe – ohne Emulator, mit der freien OpenBIOS.

GUI:      python launcher.py
CLI:      python launcher.py --cli "Pfad/zum/Image.cue" [--play]
Decomp:   python launcher.py --decomp "Pfad/zum/Image.cue"   (Entwickler: Matching-Build mit splat + Docker)
"""
import hashlib
import json
import os
import shutil
import subprocess
import sys
import urllib.request
import zipfile

FROZEN = getattr(sys, 'frozen', False)  # running as PyInstaller exe
# the exe sits in the project folder; everything it creates lives next to it
ROOT = os.path.dirname(sys.executable if FROZEN else os.path.abspath(__file__))
if not FROZEN:
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
import disc_image  # noqa: E402
import extract_iso  # noqa: E402

EXE_NAME = 'SCES_010.00'
EXE_SHA1 = '1f3aebfc8f5f6da368915eaa02f1b3ff1249d299'  # Kula World (Europe), SCES-01000
CONFIG = os.path.join(ROOT, 'launcher.json')
NO_WINDOW = getattr(subprocess, 'CREATE_NO_WINDOW', 0)

# native build (psxrecomp) – versions pinned to what was tested
RECOMP_DIR = os.path.join(ROOT, 'recomp')
TOOLCHAIN_URL = ('https://github.com/RetroPortingToolKit/RetroPorting-Toolchains/releases/download/'
                 'v1.0.14/cmake-clang-v1-windows-x64.zip')
TOOLCHAIN_SHA256 = '28da9742385e7ff875b3d9311e8ed89dbdc84f27b6ecba2bc0d0acc11f6d2b4d'
TOOLCHAIN_DIR = os.path.join(RECOMP_DIR, 'toolchain')
PSXRECOMP_URL = 'https://github.com/RetroPortingToolKit/psxrecomp.git'
PSXRECOMP_SHA = 'e49a2b82f3686e29c408fb6fa73b2b43e5a082b4'
RECOMP_UI_SHA = '8957688aa52ff101145da0a8afffab23bd6cc54a'
ENGINE_DIR = os.path.join(RECOMP_DIR, 'psxrecomp')
# our CMakeLists replaces the generated one: OpenBIOS only, so nobody needs a Sony BIOS
# game.toml settings the framework already supports, added to the generated project:
# PGXP (no PS1 wobble, needs >= 2x), sharp 1080p rendering, and a 40 % stick deadzone,
# because the stick folds onto the D-pad and a slightly diagonal push otherwise turns the ball
GAME_TOML_SETTINGS = {
    'video': {'geometry_correction': 'true', 'perspective_texturing': 'true', 'internal_resolution': '"1080p"'},
    'controller': {'deadzone': '13107'},
}

TITLE_CMAKELISTS = """cmake_minimum_required(VERSION 3.20)
project(PSXTitle C CXX)
set(PSXRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/psxrecomp" CACHE PATH "Shared engine")
include("${PSXRECOMP_ROOT}/cmake/PsxTitle.cmake")
set(PSXT_BIOS_STEMS OpenBIOS)
set(PSXRECOMP_BIOS_STEMS OpenBIOS CACHE STRING "Precompiled BIOS backends" FORCE)
# our desert look (theme/) for the game launcher: colours, cover, backdrop, icon
set(PSXT_LAUNCHER_ART theme)
set(PSXT_COVER theme/assets/img/boxart.tga)
set(PSXT_ICON theme/kula.ico)
psxrecomp_add_title()
# our own mods (mods/src/*.c), switched on in the game launcher's Mods page
file(GLOB KWR_MOD_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/mods/src/*.c")
target_sources(psx-runtime PRIVATE ${KWR_MOD_SOURCES})
"""
RES_DIR = getattr(sys, '_MEIPASS', ROOT)  # files of this repo that are bundled into the frozen exe
# mods/ and theme/ of this repo are copied over the project's folders of the same name
MODS_DIR = os.path.join(RES_DIR, 'mods')
THEME_DIR = os.path.join(RES_DIR, 'theme')
UI_PATCH = os.path.join(RES_DIR, 'patches', 'recomp-ui-backdrop.patch')  # lets theme/ bring a window backdrop
NATIVE_EXE_NAME = 'Kula_World__EU_.exe'

# decomp (developer) build
DOCKER_IMAGE = 'kula-decomp'
BUILT_EXE = os.path.join(ROOT, 'build', 'sces_010.00.exe')


class LauncherError(Exception):
    pass


# ---------------------------------------------------------------- helpers

def load_config():
    try:
        with open(CONFIG, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def save_config(cfg):
    with open(CONFIG, 'w', encoding='utf-8') as f:
        json.dump(cfg, f, indent=2)


def resolve_bin(image):
    """Accept .cue or .bin; return (bin_path, cue_path_or_None)."""
    if image.lower().endswith('.cue'):
        with open(image, encoding='utf-8', errors='replace') as f:
            for line in f:
                line = line.strip()
                if line.upper().startswith('FILE'):
                    name = line[line.index('"') + 1:line.rindex('"')] if '"' in line else line.split()[1]
                    bin_path = os.path.join(os.path.dirname(image), name)
                    if not os.path.isfile(bin_path):
                        raise LauncherError(f'Die .cue verweist auf "{name}", die Datei fehlt.')
                    return bin_path, image
        raise LauncherError('Keine FILE-Zeile in der .cue gefunden.')
    return image, None


def run(cmd, log, cwd=ROOT, env=None):
    """Run a command, stream its output into log(); raise on failure."""
    log('> ' + ' '.join(cmd))
    try:
        p = subprocess.Popen(cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             text=True, encoding='utf-8', errors='replace', creationflags=NO_WINDOW)
    except FileNotFoundError:
        raise LauncherError(f'Programm nicht gefunden: {cmd[0]}') from None
    last = []
    for line in p.stdout:
        line = line.rstrip()
        if line.startswith(('mips-linux-gnu-as ', 'cpp ')):
            continue  # one line per asm file: too noisy for the log
        last = (last + [line])[-200:]
        log(line)
    if p.wait() != 0:
        raise LauncherError(f'Befehl fehlgeschlagen (Exit {p.returncode}): {" ".join(cmd[:3])} …\n'
                            'Details stehen im Protokoll.')
    return last


def project_dir():
    return load_config().get('recomp_project') or os.path.join(RECOMP_DIR, 'kula-world')


def native_exe():
    return os.path.join(project_dir(), 'build', 'release', NATIVE_EXE_NAME)


def verified_image():
    """The saved image path, if it still exists (it was verified when it was chosen)."""
    image = load_config().get('image')
    return image if image and os.path.isfile(image) else None


# ---------------------------------------------------------------- step 1: disc image

def step_select_image(image, log):
    if not image.lower().endswith('.cue'):
        raise LauncherError('Bitte die .cue-Datei deines Dumps wählen (die .bin muss daneben liegen).')
    bin_path, _ = resolve_bin(image)
    log(f'Image: {bin_path}')
    try:
        exe = disc_image.read_file(bin_path, EXE_NAME)
    except (ValueError, FileNotFoundError) as e:
        raise LauncherError(f'Kein Kula-World-Image ({e}).') from e
    sha = hashlib.sha1(exe).hexdigest()
    if sha != EXE_SHA1:
        raise LauncherError(f'{EXE_NAME} hat SHA1 {sha}.\nErwartet wird die PAL-Version '
                            f'(SCES-01000, {EXE_SHA1}). Andere Versionen werden noch nicht unterstützt.')
    log('Version erkannt: Kula World (Europe) SCES-01000 ✓')
    cfg = load_config()
    cfg['image'] = os.path.abspath(image)
    save_config(cfg)


# ---------------------------------------------------------------- step 2: native build (psxrecomp)

def ensure_toolchain(log):
    if os.path.isfile(os.path.join(TOOLCHAIN_DIR, 'bin', 'cmake.exe')):
        return
    os.makedirs(RECOMP_DIR, exist_ok=True)
    zpath = os.path.join(RECOMP_DIR, 'toolchain.zip')
    log('Lade Compiler-Toolchain (~200 MB, einmalig) …')
    digest = hashlib.sha256()
    with urllib.request.urlopen(TOOLCHAIN_URL) as r, open(zpath, 'wb') as f:  # noqa: S310 (fixed https URL)
        total, done, step = int(r.headers.get('Content-Length') or 0), 0, 0
        while chunk := r.read(1 << 20):
            f.write(chunk)
            digest.update(chunk)
            done += len(chunk)
            if total and done * 10 // total > step:
                step = done * 10 // total
                log(f'Toolchain: {step * 10} %')
    if digest.hexdigest() != TOOLCHAIN_SHA256:
        os.remove(zpath)
        raise LauncherError('Die geladene Toolchain hat eine falsche Prüfsumme. Bitte erneut versuchen.')
    log('Entpacke Toolchain …')
    tmp = TOOLCHAIN_DIR + '.tmp'
    shutil.rmtree(tmp, ignore_errors=True)
    with zipfile.ZipFile(zpath) as z:
        z.extractall(tmp)
    inner = [d for d in os.listdir(tmp) if os.path.isdir(os.path.join(tmp, d))]
    root = tmp if os.path.isdir(os.path.join(tmp, 'bin')) or len(inner) != 1 else os.path.join(tmp, inner[0])
    if not os.path.isfile(os.path.join(root, 'bin', 'cmake.exe')):
        raise LauncherError('Toolchain-Archiv hat ein unerwartetes Format (bin\\cmake.exe fehlt).')
    os.replace(root, TOOLCHAIN_DIR)
    shutil.rmtree(tmp, ignore_errors=True)
    os.remove(zpath)


def toolchain_env():
    env = dict(os.environ)
    env['PSXRECOMP_TOOLCHAIN_DIR'] = TOOLCHAIN_DIR
    env['PATH'] = os.path.join(TOOLCHAIN_DIR, 'bin') + os.pathsep + env.get('PATH', '')
    return env


def toolchain_python():
    p = os.path.join(TOOLCHAIN_DIR, 'python', 'python.exe')
    return [p] if os.path.isfile(p) else python_cmd()


def git_pin(repo_dir, sha, log, env):
    run(['git', '-C', repo_dir, 'fetch', '--quiet', 'origin', sha], log, env=env)
    run(['git', '-C', repo_dir, 'checkout', '--quiet', sha], log, env=env)
    run(['git', '-C', repo_dir, 'submodule', 'update', '--init', '--recursive', '--quiet'], log, env=env)


def patch_game_toml(path, settings=GAME_TOML_SETTINGS):
    """Add missing keys to existing [section]s of the generated game.toml; keys already set stay."""
    with open(path, encoding='utf-8') as f:
        lines = f.read().split('\n')
    for section, keys in settings.items():
        start = lines.index(f'[{section}]')  # title.py add always writes [video] and [controller]
        end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith('[')), len(lines))
        present = {l.split('=')[0].strip() for l in lines[start + 1:end] if '=' in l}
        new = [f'{k} = {v}' for k, v in keys.items() if k not in present]
        while end > start + 1 and not lines[end - 1].strip():
            end -= 1  # insert before the blank line that separates sections
        lines[end:end] = new
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines))


def install_theme(proj, log, env):
    """Copy theme/ into the project and patch the pinned recomp-ui once."""
    shutil.copytree(THEME_DIR, os.path.join(proj, 'theme'), dirs_exist_ok=True)
    apply = ['git', '-C', os.path.join(proj, 'recomp-ui'), 'apply', '--ignore-whitespace']
    if subprocess.run(apply + ['--reverse', '--check', UI_PATCH], env=env, capture_output=True,
                      creationflags=NO_WINDOW).returncode:  # not reversible = not applied yet
        run(apply + [UI_PATCH], log, env=env)


def step_build_native(log):
    image = verified_image()
    if not image:
        raise LauncherError('Bitte zuerst dein Disc-Image wählen.')
    if shutil.which('git') is None:
        raise LauncherError('Git wird gebraucht, um psxrecomp zu laden.\n'
                            'Installieren mit:  winget install Git.Git  – danach den Launcher neu starten.')
    ensure_toolchain(log)
    env = toolchain_env()
    py = toolchain_python()
    proj = project_dir()

    if not os.path.isfile(os.path.join(proj, 'title.toml')):
        if not os.path.isdir(os.path.join(ENGINE_DIR, '.git')):
            log('Lade psxrecomp …')
            run(['git', 'clone', '--quiet', PSXRECOMP_URL, ENGINE_DIR], log, env=env)
        git_pin(ENGINE_DIR, PSXRECOMP_SHA, log, env)
        log('Lege Kula-World-Projekt an und übersetze den Spielcode …')
        run(py + [os.path.join(ENGINE_DIR, 'tools', 'title.py'), 'add', '--project-root', proj, '--disc', image],
            log, cwd=ENGINE_DIR, env=env)
        git_pin(os.path.join(proj, 'psxrecomp'), PSXRECOMP_SHA, log, env)
        git_pin(os.path.join(proj, 'recomp-ui'), RECOMP_UI_SHA, log, env)

    with open(os.path.join(proj, 'CMakeLists.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(TITLE_CMAKELISTS)
    shutil.copytree(MODS_DIR, os.path.join(proj, 'mods'), dirs_exist_ok=True)
    install_theme(proj, log, env)

    patch_game_toml(os.path.join(proj, 'game.toml'))

    log('Baue native exe (dauert einige Minuten) …')
    run(py + [os.path.join('psxrecomp', 'tools', 'title.py'), 'build', '--project-root', '.',
              '--mode', 'release', '--disc', image], log, cwd=proj, env=env)
    if not os.path.isfile(native_exe()):
        raise LauncherError(f'Build fertig, aber {NATIVE_EXE_NAME} fehlt. Details im Protokoll.')
    log('Native Version gebaut ✓')


# ---------------------------------------------------------------- step 3: play

def step_play(log):
    exe = native_exe()
    if not os.path.isfile(exe):
        raise LauncherError('Noch nicht gebaut. Bitte zuerst "Bauen".')
    log(f'Starte {NATIVE_EXE_NAME} …')
    subprocess.Popen([exe], cwd=os.path.dirname(exe))


# ---------------------------------------------------------------- developer: decomp matching build

def python_cmd():
    """A real Python; inside the exe sys.executable is the launcher itself."""
    if not FROZEN:
        return [sys.executable]
    if shutil.which('py'):
        return ['py', '-3']
    if shutil.which('python'):
        return ['python']
    raise LauncherError('Python 3 wurde nicht gefunden. Bitte von python.org installieren.')


def step_decomp_build(image, log):
    """Extract the disc, splat + Docker make; must end in MATCH (see README)."""
    bin_path, _ = resolve_bin(image)
    disc_dir = os.path.join(ROOT, 'disc')
    shutil.rmtree(disc_dir, ignore_errors=True)
    log('Entpacke Disc-Dateien nach disc/ …')
    extract_iso.main(bin_path, disc_dir)
    py = python_cmd()
    if subprocess.run(py + ['-c', 'import splat'], capture_output=True, creationflags=NO_WINDOW).returncode:
        raise LauncherError(f'splat fehlt:  {" ".join(py)} -m pip install "splat64[mips]"')
    if subprocess.run(['docker', 'info'], capture_output=True, creationflags=NO_WINDOW).returncode:
        raise LauncherError('Docker läuft nicht. Bitte Docker Desktop starten.')
    if subprocess.run(['docker', 'image', 'inspect', DOCKER_IMAGE], capture_output=True,
                      creationflags=NO_WINDOW).returncode:
        run(['docker', 'build', '-t', DOCKER_IMAGE, 'tools/docker'], log)
    run(py + ['-m', 'splat', 'split', 'sces_010.00.yaml'], log)
    tail = run(['docker', 'run', '--rm', '-v', f'{ROOT}:/work', DOCKER_IMAGE, 'make', '-j8'], log)
    if not any(l.startswith('MATCH') for l in tail):
        raise LauncherError('Build lief durch, aber ohne MATCH-Meldung.')
    log('Decomp-Build identisch mit dem Original ✓')


# ---------------------------------------------------------------- entry points

def gui():
    import launcher_ui
    launcher_ui.run(sys.modules[__name__])


def cli(argv):
    if sys.stdout is None:  # windowed exe has no console: write the CLI output to a file
        sys.stdout = sys.stderr = open(os.path.join(ROOT, 'launcher-cli.log'), 'w', encoding='utf-8')
    else:
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')  # Windows console is cp1252

    def log(m):
        print(m, flush=True)

    try:
        if '--decomp' in argv:
            image = argv[argv.index('--decomp') + 1]
            step_select_image(image, log)
            step_decomp_build(image, log)
        else:
            step_select_image(argv[argv.index('--cli') + 1], log)
            step_build_native(log)
            if '--play' in argv:
                step_play(log)
    except LauncherError as e:
        print('FEHLER: ' + str(e), file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(cli(sys.argv) if ('--cli' in sys.argv or '--decomp' in sys.argv) else gui())
