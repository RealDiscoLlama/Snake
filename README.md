# Snake (Game Boy, GBDK-2020)

A tiny Snake for original Game Boy (DMG/CGB), built with **GBDK-2020**.

## Controls
- D-Pad: move
- START: pause/resume
- SELECT: restart

Wraps around edges. Each food = +10 points. 
Max length ~200 segments.

## Build (macOS/Windows/Linux)

1. Install **GBDK-2020** (https://github.com/gbdk-2020/gbdk-2020/releases)
2. Set `GBDK_HOME` to your install path:
   - macOS (example): `export GBDK_HOME=/usr/local/gbdk`
   - Windows (PowerShell): `$env:GBDK_HOME="C:\gbdk"`
3. In this folder, run:
   ```
   make
   ```
4. Your ROM will be at `build/snake.gb`

If you don’t have `make`, you can compile directly:
```
%GBDK_HOME%\bin\lcc -o build\snake.gb src\main.c   (Windows)
$GBDK_HOME/bin/lcc -o build/snake.gb src/main.c    (macOS/Linux)
```

## Play in Delta
- Open Delta → **+** → Import `snake.gb` from Files / AirDrop.
- If it shows a white screen, re-import or toggle the console type to GB.

## Notes
- Graphics are minimal on purpose for clarity on DMG.
- The tile data is embedded—no external assets needed.
- Feel free to tweak speed (search for `speed = 8;` in `main.c`). Lower = faster.
