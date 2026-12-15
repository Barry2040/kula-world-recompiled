"""Launcher logic that needs no game data. Run: python -m pytest tests"""
import os
import subprocess
import sys

import pytest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
import launcher  # noqa: E402

GENERATED_TOML = """[game]
name = "Kula World (EU)"

[video]
renderer = "opengl"
aspect_ratio = "4:3"

[controller]
default_mode = "digital"

[netplay]
require_cue = true
"""


def test_patch_game_toml_adds_settings_once(tmp_path):
    p = tmp_path / 'game.toml'
    p.write_text(GENERATED_TOML, encoding='utf-8')
    launcher.patch_game_toml(str(p))
    once = p.read_text(encoding='utf-8')
    launcher.patch_game_toml(str(p))
    assert p.read_text(encoding='utf-8') == once
    video = once.split('[video]')[1].split('[controller]')[0]
    assert 'geometry_correction = true' in video and 'internal_resolution = "1080p"' in video
    assert 'deadzone = 13107' in once.split('[controller]')[1].split('[netplay]')[0]
    assert '\n\n[controller]' in once  # blank line between sections kept


def test_patch_game_toml_keeps_existing_values(tmp_path):
    p = tmp_path / 'game.toml'
    p.write_text(GENERATED_TOML.replace('aspect_ratio = "4:3"', 'internal_resolution = "4k"'), encoding='utf-8')
    launcher.patch_game_toml(str(p))
    text = p.read_text(encoding='utf-8')
    assert 'internal_resolution = "4k"' in text and '1080p' not in text


def test_resolve_bin_reads_cue(tmp_path):
    (tmp_path / 'Game (EU).bin').write_bytes(b'')
    cue = tmp_path / 'game.cue'
    cue.write_text('FILE "Game (EU).bin" BINARY\n  TRACK 01 MODE2/2352\n', encoding='utf-8')
    assert launcher.resolve_bin(str(cue)) == (str(tmp_path / 'Game (EU).bin'), str(cue))


def test_resolve_bin_missing_bin(tmp_path):
    cue = tmp_path / 'game.cue'
    cue.write_text('FILE "gone.bin" BINARY\n', encoding='utf-8')
    with pytest.raises(launcher.LauncherError, match='gone.bin'):
        launcher.resolve_bin(str(cue))


def test_select_image_rejects_bin_and_garbage(tmp_path, monkeypatch):
    monkeypatch.setattr(launcher, 'CONFIG', str(tmp_path / 'launcher.json'))
    with pytest.raises(launcher.LauncherError, match='.cue'):
        launcher.step_select_image(str(tmp_path / 'x.bin'), print)
    (tmp_path / 'x.bin').write_bytes(b'\0' * 2352 * 20)
    cue = tmp_path / 'x.cue'
    cue.write_text('FILE "x.bin" BINARY\n', encoding='utf-8')
    with pytest.raises(launcher.LauncherError, match='Kein Kula-World-Image'):
        launcher.step_select_image(str(cue), print)
    assert not os.path.exists(launcher.CONFIG)  # nothing saved for a rejected image


def test_play_without_build(tmp_path, monkeypatch):
    monkeypatch.setattr(launcher, 'CONFIG', str(tmp_path / 'launcher.json'))
    monkeypatch.setattr(launcher, 'RECOMP_DIR', str(tmp_path / 'recomp'))
    with pytest.raises(launcher.LauncherError, match='Bauen'):
        launcher.step_play(print)


def test_install_theme_patches_once(tmp_path):
    ui = tmp_path / 'recomp-ui'
    ui.mkdir()
    subprocess.run(['git', 'init', '-q', str(ui)], check=True)
    # the smallest file the patch fits on: its own context and removed lines, at the right line numbers
    with open(launcher.UI_PATCH, encoding='utf-8') as f:
        patch = f.read().splitlines()
    name = next(l[6:] for l in patch if l.startswith('--- a/'))
    old, pos = {}, 0
    for line in patch:
        if line.startswith('@@'):
            pos = int(line.split()[1][1:].split(',')[0])
        elif pos and line[:1] in (' ', '-'):
            old[pos] = line[1:]
            pos += 1
    target = ui / name
    target.parent.mkdir(parents=True)
    target.write_text('\n'.join(old.get(i, '') for i in range(1, max(old) + 1)) + '\n', encoding='utf-8')
    launcher.install_theme(str(tmp_path), print, None)
    once = target.read_text(encoding='utf-8')
    launcher.install_theme(str(tmp_path), print, None)
    assert 'backdrop_game.png' in once and target.read_text(encoding='utf-8') == once
    for art in ('assets/theme_game.ini', 'assets/img/backdrop_game.png', 'assets/img/boxart.tga', 'kula.ico'):
        assert (tmp_path / 'theme' / art).is_file()


@pytest.mark.parametrize('pkg_id, source', [('kwr.start-level', 'kwr_start_level.c'),
                                             ('kwr.widescreen', 'kwr_widescreen.c'),
                                             ('kwr.fast-loading', 'kwr_fast_loading.c'),
                                             ('kwr.detail-distance', 'kwr_detail_distance.c')])
def test_shipped_mods_are_wired(pkg_id, source):
    import tomllib
    pkg = os.path.join(launcher.MODS_DIR, 'preloaded', 'packages', pkg_id, '1.0.0', 'manifest.toml')
    with open(pkg, 'rb') as f:
        manifest = tomllib.load(f)
    src = open(os.path.join(launcher.MODS_DIR, 'src', source), encoding='utf-8').read()
    # the C plugin registers under the id the manifest activates, for the title it was written for
    assert manifest['plugin'][0]['id'] == pkg_id and f'"{pkg_id}"' in src
    assert manifest['target'][0]['game_id'] == 'SCES-01000'
    assert 'mods/src/*.c' in launcher.TITLE_CMAKELISTS
