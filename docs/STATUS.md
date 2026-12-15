# Stand und nächste Schritte

Stand: 2026-12-15

## Läuft

- Native exe per psxrecomp (Pin `e49a2b82`), nur OpenBIOS, PAL 50 fps: Titelbild, Menü und Spiel laufen.
- `game.toml`-Verbesserungen über den Launcher: PGXP (`geometry_correction`, `perspective_texturing`),
  `internal_resolution = "1080p"`, Stick-Totzone `13107`. Build damit geprüft, Titelbild rendert.
- Launcher: Disc prüfen, Toolchain laden (SHA256 gepinnt), psxrecomp klonen und pinnen, bauen, starten.
  Tastaturbedienung (Tab, Enter, Leertaste), Fehler-, Lade- und Leerzustand geprüft (Screenshots).
- Tests: `python -m pytest tests` (Launcher-Logik ohne Spieldaten), `python tools/disc_image.py <bin>` (EDC/ECC).

## Wüstenlook (fertig)

Eigene Grafiken aus `tools/make_art.py`, beide Launcher mit denselben Farben. Im Spiel-Launcher laufen Farben, Cover,
Marke und Icon über die Haken von recomp-ui/psxrecomp (`theme/`); nur Fensterhintergrund, Tab-Farben und das Abschalten
von Leuchteffekten brauchen `patches/recomp-ui-backdrop.patch`. Bei neuem `RECOMP_UI_SHA` den Patch neu erzeugen.

## Nicht automatisch prüfbar

- `title.py add/build` und der Launcher-Komplettlauf werden in Claude Code vom Auto-Modus blockiert;
  sie laufen nur, wenn der Nutzer sie selbst startet. `cmake --build build/release` im Projekt geht.

## Level-Auswahl (fertig)

Mod `kwr.start-level` in `mods/`: Manifest (Optionen World 1–10, Level 1–15) plus Plugin
`mods/src/kwr_start_level.c`. Der Launcher kopiert `mods/` ins Projekt, das CMakeLists bindet `mods/src/*.c` ein.
Im Spiel geprüft: Welt 3 / Level 5 und Welt 10 / Level 15 starten über Arcade richtig.

Warum ein Plugin und kein `[[patch]]`: psxrecomp übersetzt den Code statisch. Ein RAM-Patch mitten in einer
Funktion (getestet an `0x42554`/`0x42584`) ändert nichts, weil die übersetzte Funktion den alten Befehl fest
enthält. Ein Funktions-Override über den Dispatcher greift dagegen ohne Neu-Generierung.

Ablauf: Override auf SinglePlayerMenu (`0x000491A8`, Prolog `addiu $sp,$sp,-0x30` als Schutz). Ruft das Original
auf. Wechselt der Spielzustand dabei von Menü auf Spielen (gameMode 0, ohne Ladeanforderung, also Arcade),
setzt es curWorld/curLevel sowie loadNewWorld = 1 und skipNextLoad = (Welt bereits geladen). Das ist dieselbe
Anforderung, die „Load Game“ stellt. main lädt die Weltdatei dann vor dem Levelstart (`0x40AC0`–`0x40BC0`).

| Name | Adresse |
|---|---|
| gameMode | 0x000A2E48 |
| curLevel (Level in der Welt, 0–14) | 0x000A2EA0 |
| curWorld (0–9) | 0x000A2EA4 |
| curWorld2 (geladene Welt) | 0x000A2EA8 |
| loadNewWorld | 0x000A2EAC |
| skipNextLoad | 0x000A2EB0 |
| Spielzustand (0 Menü, 1 Spiel) | 0x000A2EC0 |

Nicht geprüft: „Load Game“ mit eingeschalteter Mod (braucht einen Spielstand auf der Memory Card).

## Detail Distance (fertig)

Mod `kwr.detail-distance`, zwei Funktions-Overrides:

- `func_000263F8` (baut nach jedem Weltladen die 9×7-LOD-Tabelle `0x000D0430` aus den 7 Distanzen der TGI bei
  `tgi+0x110`, Zeiger `0x000A52F0`): vorher die TGI-Werte skalieren. Phase 0 = Normalwert, Phasen 1–8 blenden beim
  Drehen auf feste kürzere Werte (`0x000A2CD8`, Prozente `0x000A2CF4`). Welt 1 normal: `90 70 40 20 80 60 40`.
- `func_000431B8` (einziger Aufruf direkt nach dem Setzen des Primitiv-Zeigers `0x000A4CEC` bei `0x412B8`):
  Zeiger auf eine eigene GPU-DMA-Arena (`psx_mod_alloc_gpu_dma_memory`, 2 × 256 KB) umlegen. Grund: Spiel-Puffer
  ist 48 KB je Display-Puffer ab `0x179000` ohne Überlaufschutz. Gemessene Spitze (Max `0x000A2CBC`): Welt 1
  8,6 → 23 KB, Welt 5 19 → 40 KB, Welt 10 32 → 66 KB bei 100 → 300 %. Welt 10 bei 300 % stürzte ohne Arena ab,
  mit Arena stabil. `0x000A2CB8`/`0x000A2CBC` (Verbrauchs-Statistik) sind mit Arena bedeutungslos, nur dort gelesen.

## Weitere Ideen (eigene Umsetzung nötig)

- Breitbild-Lücken am Himmel beheben: Mod `kwr.widescreen` (Plugin: `psx_mod_set_fixed_display_aspect(16, 9)`
  plus Weltszenen-Prädikat „Spielzustand 0x000A2EC0 == 1“, sonst pillarboxt psxrecomp wegen des
  Vollbild-Himmels) läuft, im Spiel geprüft. Am Rand fehlen Himmels-Polygone: Cull-Stellen des Spiels finden
  und als `[[widescreen.cull.keep]]` / `[[widescreen.cull.sxy]]` in game.toml eintragen. Das braucht
  `title.py` zum Neu-Generieren (für Claude blockiert).
- Schnellere Ladezeiten: erledigt als eigene Mod `kwr.fast-loading` (`psx_mod_set_load_acceleration`, nur Host-Takt
  während CD-Ladephasen, Guest-Timing unverändert). Boot bis Titelbild 13 s auf 9 s bei 8× gemessen. Die
  eingebauten psxrecomp-Mods `cd-speed`/`fast-loading` schließt der Release-Build aus, eigene Pakete nicht.
  Echtes schnelleres Disc-Timing (`psx_mod_set_disc_speed`) bewusst nicht genutzt: verändert, wann das Spiel
  CD-Interrupts bekommt, und kann Timing-Fehler im Spiel auslösen.
