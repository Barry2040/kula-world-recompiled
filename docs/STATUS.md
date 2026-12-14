# Stand und nächste Schritte

Stand: 2026-12-14

## Läuft

- Native exe per psxrecomp (Pin `e49a2b82`), nur OpenBIOS, PAL 50 fps: Titelbild, Menü und Spiel laufen.
- `game.toml`-Verbesserungen über den Launcher: PGXP (`geometry_correction`, `perspective_texturing`),
  `internal_resolution = "1080p"`, Stick-Totzone `13107`. Build damit geprüft, Titelbild rendert.
- Launcher: Disc prüfen, Toolchain laden (SHA256 gepinnt), psxrecomp klonen und pinnen, bauen, starten.
  Tastaturbedienung (Tab, Enter, Leertaste), Fehler-, Lade- und Leerzustand geprüft (Screenshots).
- Tests: `python -m pytest tests` (Launcher-Logik ohne Spieldaten), `python tools/disc_image.py <bin>` (EDC/ECC).

## Nicht automatisch prüfbar

- `title.py add/build` und der Launcher-Komplettlauf werden in Claude Code vom Auto-Modus blockiert;
  sie laufen nur, wenn der Nutzer sie selbst startet. `cmake --build build/release` im Projekt geht.

## Level-Auswahl (in Arbeit)

Ziel: eigene declarative Mod (psxrecomp `[[patch]]` mit `replace_from` aus einer Launcher-Option), kein Fremdcode.

Befunde aus dem eigenen asm (`asm/nonmatchings/main/func_00040ED8.s`) und Variablennamen aus dezgeg/kula-world-decomp:

| Name | Adresse | gp-Offset (gp = 0x000A29E0) |
|---|---|---|
| curLevel | 0x000A2EA0 | 0x4C0 |
| curWorld | 0x000A2EA4 | 0x4C4 |
| curWorld2 | 0x000A2EA8 | 0x4C8 |
| gameMode | 0x000A2E48 | |

- `0x00042554`: `sw $zero, 0x4C0($gp)` setzt curLevel beim Weg ins Hauptmenü auf 0.
- `0x00042584`: `sw $zero, 0x4C4($gp)` setzt curWorld bedingt auf 0.
- DecideNextLevel (`0x00042B38`): `0x42D00`/`0x42D08` erhöhen beide; `0x42D3C` vergleicht mit 10 (`slti 0xA`).
  Welcher der beiden Zähler die Welt (0–9) und welcher das Level in der Welt (0–14) ist, ist noch nicht empirisch geprüft.
- Offen: Patch-Variante für einen Startwert (z. B. `addiu $at, $zero, N` + `sw $at, off($gp)` über zwei Befehle,
  geschützt durch `expected`), dann im Spiel prüfen. Gepatchter Code läuft über den Dirty-RAM-Interpreter.

## Weitere Ideen (eigene Umsetzung nötig)

- Breitbild: psxrecomp `[widescreen]` mit `gte_game_mode` plus eigene Cull-Stellen-Analyse.
- Schnellere Ladezeiten: `psx.enhancement.cd-speed` wird im Release-Build vom Framework ausgeschlossen.
