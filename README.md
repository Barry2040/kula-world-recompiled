# Kula World Recompiled

Kula World (PS1, EU, SCES-01000) als native Windows-exe – gebaut aus deiner eigenen Disc.
Dieses Repo enthält keine Spieldaten; `src/main.c` enthält nur einige wenige in C nachgebaute Funktionen. Der Launcher erzeugt alles auf deinem PC aus deinem Dump.

## Spielen

1. [`KulaWorldLauncher.exe` herunterladen](https://github.com/Barry2040/kula-world-recompiled/releases/latest/download/KulaWorldLauncher.exe),
   in einen leeren Ordner legen und starten. Python oder ein Compiler müssen nicht installiert sein.
   Die exe ist nicht signiert, Windows SmartScreen kann deshalb beim ersten Start warnen.
2. **Disc-Image**: die `.cue` deines eigenen Dumps wählen (die `.bin` liegt daneben). Geprüft wird
   `SCES_010.00` per SHA1 (`1f3aebfc8f5f6da368915eaa02f1b3ff1249d299`, PAL); andere Versionen werden abgelehnt.
3. **Bauen**: lädt einmalig die Compiler-Toolchain (~200 MB, RetroPorting-Toolchains v1.0.14) und
   [psxrecomp](https://github.com/RetroPortingToolKit/psxrecomp) in einer festen Version nach `recomp/`,
   übersetzt den MIPS-Code der Disc statisch nach C und kompiliert ihn zu `Kula_World__EU_.exe`. Dauert einige Minuten.
4. **Spielen**: startet die native exe – kein Emulator, keine Sony-BIOS (es wird die freie OpenBIOS mitkompiliert).

Gegenüber der PlayStation stellt der Launcher ein: kein Polygon-Wackeln (PGXP), Rendering in 1080p und eine
40-%-Totzone am Analogstick (sonst lenkt ein leicht schräger Druck die Kugel). Im Spiel-Launcher von psxrecomp
lassen sich Auflösung, Steuerung, Memory Cards und Mods weiter einstellen.

Eigene Mod, im Spiel-Launcher unter Mods → Gameplay: **Start Level** lässt „Arcade“ in einer frei gewählten
Welt (1–10) und einem Level (1–15) beginnen. Load Game und Time Trial bleiben unverändert. Quelle:
`mods/` (Manifest plus ein kleines C-Plugin, das das 1-Spieler-Menü umschließt).
**Widescreen 16:9 (experimentell)** unter Mods → Display zeigt im Level mehr links und rechts; Menüs bleiben 4:3.
Am äußeren Rand kann der Himmel Lücken haben.
**Fast Loading** unter Mods → Loading lässt Ladephasen schneller ablaufen (2–16×, Standard 8×). Das Spiel selbst
sieht normales Disc-Timing, das Gameplay bleibt gleich. Boot bis zum Titelbild: etwa 13 s ohne, 9 s mit 8×.
**Detail Distance** unter Mods → Display: ferne Würfel behalten ihre Textur und ferne Gegenstände ihr volles Modell
länger (100–300 %, Standard 200 %). Die kurze Unschärfe beim Drehen bleibt. Wirkt ab dem nächsten Weltladen.

Voraussetzung: Windows 10/11 x64 und [Git](https://git-scm.com/) (`winget install Git.Git`).
Ohne Oberfläche: `KulaWorldLauncher.exe --cli "Pfad\zum\Spiel.cue" [--play]` (Ausgabe in `launcher-cli.log`).

### Rechtliches

- Kula World ist eine Marke von Sony Interactive Entertainment; Entwickler Game Design Sweden AB.
  Dieses Projekt ist inoffiziell und steht in keiner Verbindung zu ihnen. Nutze nur einen Dump deiner eigenen Disc.
- psxrecomp steht unter der PolyForm Noncommercial License 1.0.0. Es wird nicht mitgeliefert, sondern beim Bauen
  geladen; die gebaute exe enthält dessen Runtime und darf deshalb nur nichtkommerziell genutzt werden.
- Die Grafiken beider Launcher (Wüste, Kugel, Icon) rechnet `tools/make_art.py` selbst; es werden keine Spielgrafiken verwendet.

### Verwandtes Projekt

[Kula World Rerolled](https://github.com/zap0xfce2/Kula-World-Rerolled) geht denselben Weg mit psxrecomp und hat eigene
Mods: echtes Breitbild bis 21:9, Level-Auswahl, volle Detailstufe in der Ferne, HD-Texturen. Dessen Code steht unter
keiner Lizenz und ist deshalb hier nicht enthalten.

## Entwicklung

Neben dem nativen Weg liegt hier eine klassische Dekompilierung (splat, Matching-Build), die Grundlage für einen
späteren echten PC-Port ist. Alles Weitere in diesem Abschnitt betrifft nur Entwickler.

## Fakten zur Disc

| Datei | Inhalt |
|---|---|
| `SCES_010.00` | Haupt-exe, PS-X EXE, 604 160 B |
| `*/*.PAK`, `*FI.PAK` | Level-Daten pro Welt (vermutlich zlib/deflate, siehe unten) |
| `*/*.TGI` | Texturen/Grafik pro Welt (~650 KB) |
| `HIRO/*.GGI`, `HIRO/*.SFX` | Grafik / Soundeffekte |
| `XA/MUSIC_*.XA` | XA-ADPCM-Musik (Mode 2 Form 2) |
| `XA/FINAL.STR` | FMV-Video |
| `3.00` | 31 MB – unbekannt, noch untersuchen |

## PS-EXE-Header

- Load-Adresse `0x00011000` (KUSEG), Textgröße `0x93000` (Ende `0x000A4000`)
- Entry (PC) `0x00069F60`, GP im Header `0`, SP `0x801FFFF0`; splat-GP `0x000A29E0`
- Region-String: "Sony Computer Entertainment Inc. for Europe area"

## Toolchain-Hinweise (aus Strings)

- PsyQ-Bibliotheken, `sys.c v1.140 1998/01/12` -> PsyQ ~4.1/4.2-Ära
- `inflate 1.0.4` (zlib, Mark Adler) eingelinkt -> PAK-Dateien vermutlich deflate-komprimiert

## Bestehende Arbeit

- Kein öffentliches Kula-World-Decomp-Projekt gefunden (Stand 2026-12).
- Alternative: PS1-Static-Recompiler (PSXRecomp, RecompOne) existieren seit 2026.

## Analyse (Ghidra 12.1.4 + ghidra_psx_ldr)

- Projekt: `ghidra/kula.gpr`, Programm `SCES_010.00` (Loader "PSX Executables Loader", PsyQ-Signaturen aktiv)
- `main` = `0x000407DC`
- 1410 Funktionen laut Ghidra, 991 per Signatur benannt (PsyQ, ~80 KB)
- Liste: `ghidra/functions.tsv` (Adresse, Größe, Name), erzeugt von `tools/ghidra_scripts/FuncStats.java`

```powershell
$env:JAVA_HOME = "C:\Program Files\Eclipse Adoptium\jdk-21.0.13.10002-hotspot"
& "$HOME\tools\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat" ghidra kula -process SCES_010.00 -noanalysis -scriptPath tools\ghidra_scripts -postScript FuncStats.java ghidra\functions.tsv
```

## Matching-Build (splat + Docker) – Stand: MATCH

`build/sces_010.00.exe` ist byte-identisch mit `disc/SCES_010.00` (SHA1 `1f3aebfc8f5f6da368915eaa02f1b3ff1249d299`).

```powershell
docker build -t kula-decomp tools/docker            # Debian + binutils-mips + old-gcc + maspsx
python -m splat split sces_010.00.yaml              # asm/ neu erzeugen (src/main.c und include/ bleiben unangetastet)
docker run --rm -v "${PWD}:/work" kula-decomp make  # compile, link, SHA1-Vergleich
```

- `sces_010.00.yaml`: `[0x800, .rodata, main]`, `[0x1B0C, c, main]`, `[0x622D0, data, 622D0]`, BSS ab `0xA4000`.
  Grenzen von Hand korrigiert: 0x1B04 ist noch ein String-Ende, 0x622D0 erste Daten nach dem letzten Code.
- BSS: `start()` löscht `0xA3CB0..0xFA790`; die Datei reicht bis `0xA4000`, Rest = `bss_size: 0x56790`.
- `func_00052D4C` steht von Hand in `symbol_addrs.txt` (Adresse wird in `func_00052CF4` geladen, sonst undefiniertes `D_`-Symbol).
- `ld_align_section_vram_end: False` nötig, sonst richtet der Linker `.text` auf 16 Byte aus und alles verrutscht um 4 Byte.
- `symbol_addrs.txt`: 991 PsyQ-Namen aus Ghidra, ohne Ghidra-Größen (die zerschossen die Funktionsgrenzen).
- `asm/` und `build/` enthalten disassemblierten Originalcode bzw. Binaries -> nicht veröffentlichen.

## C-Dekompilierung – Stand

- `src/main.c`: gesamter Spielcode als ein C-Segment; jede Funktion ist `INCLUDE_ASM` auf `asm/nonmatchings/main/<name>.s` (1323 Funktionen).
- Pipeline: host-`cpp` -> `cc1` (decompals/old-gcc) -> `maspsx --aspsx-version=2.79` -> `mips-linux-gnu-as`.
  Der alte 32-bit-`cpp` scheitert auf Docker-Bind-Mounts ("Value too large for defined data type"), daher host-`cpp`.
- Rodata ist ins C-Segment migriert, sonst sind die Sprungtabellen-Labels `.L...` nicht linkbar.
- **Compiler: GCC 2.7.2-psx matcht**, 2.8.1-psx nicht. Andere Version testen: `make GCC_VER=2.8.1-psx`.
- **`-G8`** (cc1 und maspsx), `maspsx --use-comm-section`. In C sind 4 Funktionen fertig:
  `func_0001230C`, `func_00037330` (nur Aufrufe), `func_00020B10`, `func_000230C4` (gp-Globals).
- Mit `-G8` sortiert gcc 2.7.2 C-Funktionen hinter freistehendes `__asm__` -> `include_asm_macro_style: maspsx_hack`
  und `INCLUDE_RODATA` in `include/include_asm.h` von Hand ebenfalls als Hack-Funktion gewrappt.
  Damit splat das nicht zurücksetzt: `generate_asm_macros_files: False` (Include-Dateien jetzt handgepflegt).

### Globale Variablen in C – Regeln

| Zugriff im asm | Deklaration in C |
|---|---|
| `%gp_rel(D_x)($gp)` (≤ 8 Byte, `.sdata/.sbss`) | `s32 D_x;` – vorläufige Definition **ohne** `extern` (wird `.comm`, maspsx erzeugt gp-Zugriff; die echte Adresse kommt aus `undefined_syms_auto.txt`) |
| `lui/%lo(D_x)` (größer als 8 Byte) | `extern s32 D_x[];` (oder passender Struct-Typ) |

`extern s32 D_x;` bei gp-Variablen funktioniert nicht: maspsx wertet `.extern` nicht aus, gas macht dann `lui`+`sw` (2 statt 1 Befehl).

Funktion nach C bringen: `INCLUDE_ASM`-Zeile in `src/main.c` durch C ersetzen, `make` -> muss `MATCH` melden.

## Launcher – Aufbau

- `launcher.py`: Ablauf und CLI. Native Schritte: `step_select_image`, `step_build_native`, `step_play`.
  Toolchain-URL, psxrecomp- und recomp-ui-Commit sind oben in der Datei fest eingetragen.
  `title.py add` legt das psxrecomp-Projekt unter `recomp/kula-world/` an; danach ersetzt der Launcher dessen
  `CMakeLists.txt`, damit nur OpenBIOS gebaut wird (psxrecomp verlangt im Release-Modus sonst eine Sony-BIOS `SCPH1001.BIN`).
  `launcher.json` kann mit `recomp_project` auf ein vorhandenes Projekt zeigen.
- `launcher_ui.py`: Oberfläche (nur tkinter) – Wüstenszene `assets/scene.png`, die Kugel rollt, solange gearbeitet wird,
  Tastaturbedienung.
- `theme/` + `patches/recomp-ui-backdrop.patch`: Wüstenlook des Spiel-Launchers (Farben, Cover, Hintergrund, Icon).
  Der Launcher kopiert `theme/` ins Projekt und patcht das gepinnte recomp-ui einmalig.
- Decomp-Matching-Build über den Launcher: `python launcher.py --decomp "Pfad\zum\Spiel.cue"`
  (braucht Python mit `pip install "splat64[mips]"` und Docker Desktop).

exe neu bauen (PyInstaller, einmalig `pip install pyinstaller`):

```powershell
python tools\make_art.py   # nur nach Änderungen an den Grafiken (braucht numpy und Pillow)
python -m PyInstaller --noconfirm --onefile --windowed --name KulaWorldLauncher --icon "$PWD\theme\kula.ico" --paths "$PWD\tools" --add-data "$PWD\mods;mods" --add-data "$PWD\theme;theme" --add-data "$PWD\patches;patches" --add-data "$PWD\assets\scene.png;assets" --hidden-import launcher_ui --workpath .pyinstaller\work --specpath .pyinstaller --distpath .pyinstaller\dist launcher.py
Copy-Item .pyinstaller\dist\KulaWorldLauncher.exe .
```

## Fahrplan

1. ~~Tooling~~, ~~splat-Matching-Build~~, ~~C-Pipeline + Compiler~~, ~~`-G8`/Globals~~, ~~Launcher~~, ~~native exe per psxrecomp~~
2. Weitere Funktionen nach C (m2c / Ghidra-Pseudocode -> decomp.me, Scratch mit gcc 2.7.2-psx + maspsx).
3. `src/main.c` in thematische Dateien aufteilen (Datei-Grenzen über Rodata-/Jumptable-Hinweise von splat).
4. Spiel-Code funktionsweise nach C (Ghidra-Pseudocode / m2c -> decomp.me).
5. PC-Port: PsyQ-API (libgpu/libgte/libspu/libcd/libpad) durch PC-Implementierung (z. B. SDL2 + OpenGL) ersetzen.
6. Dateizugriff auf die extrahierten Disc-Dateien umbiegen; XA/STR dekodieren.

## Tools in diesem Ordner

- `tools/extract_iso.py <bin> <outdir>` – extrahiert alle Dateien aus dem MODE2/2352-Image.
- `tools/ghidra_scripts/FuncStats.java` – Funktionsliste aus Ghidra.
- `tools/docker/Dockerfile` – Build-Umgebung.
- `tools/disc_image.py` – Datei im Image finden/lesen/ersetzen inkl. EDC/ECC; `python tools/disc_image.py <bin>` = Selbsttest.
- `launcher.py` (Ablauf + CLI), `launcher_ui.py` (Oberfläche, Icon-Generator), `Kula-Launcher.bat` – Launcher aus dem Quellcode starten.
