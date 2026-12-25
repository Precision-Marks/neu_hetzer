# AGENTS.md

Guide for coding agents working on **NEU HETZER**, a browser revival of HETZER, a 1989 PC-9801 3D wireframe hover-tank game. The original C source is lost. Everything under `src/` was rebuilt from the decompiled DOS executable, so **the decompiled code is the specification**.

## Ground rules

1. **Stay faithful to the original.** Gameplay constants, AI, timing and scoring come from the executable. Before changing game behavior, read the original code (see [Finding the original behavior](#finding-the-original-behavior)). Do not guess and do not "improve" on the original.
2. **Record every intentional change.** Any change from the original (controls, visuals, messages, timing) goes into [docs/changes.md](docs/changes.md), with the original behavior, the new behavior and the reason. `docs/analysis.md` describes the *original* only. Do not rewrite it to match the port; fix it only when the analysis itself is wrong.
3. **Write code comments in English. Write documents in `docs/` in Japanese.** README.md is in Japanese and README.en.md is its English version: keep the two in step. AGENTS.md is in English.
4. **The original files are private.** `org/` (HETZER.EXE and its manual) is git-ignored and may be missing on your machine. Never re-add it. The unpacked binary `analysis/hetzer.000.exe` and the files derived from it are tracked on purpose.
5. **Don't add runtime dependencies.** The game is plain TypeScript, Canvas2D and WebAudio, bundled by Vite.

## Commands

```sh
npm install
npm run dev          # http://localhost:5173/
npm run typecheck    # tsc --noEmit (strict)
npm run build        # typecheck + vite build → dist/
npx tsx tools/simulate.ts [steps] [inputBits] [demo0/1]   # headless game logic
```

There is no test suite. Check your work with the typecheck, the headless simulator and screenshots (see [Verifying changes](#verifying-changes)).

## Architecture

```
src/main.ts              fixed 60 Hz accumulator loop → Scene.update() / draw()
src/core/timing.ts       K = original frames per 60 Hz step (≈0.188)
src/core/angle.ts        256-step angles: sin256, cos256, atan256, turnToward
src/core/input.ts        keys, touch and gamepads → original input bits (IN_FORWARD … IN_FIRE)
src/game/gameScene.ts    flow: demo ⇄ play, pause, round results
src/game/round.ts        initRound + gameStep (update order matches the original loop)
src/game/world.ts        Game state, Player, collision helpers, wrap16 / wrapRel, mulBig
src/game/player.ts       hover physics, turret, damage, destroyed sequence
src/game/heli.ts         rescue helicopter state machine (drop / leave / pickup / dock)
src/game/enemies.ts      LINX, BLITZ, PIKE, HQ
src/game/shells.ts       shells, hit tests, explosions
src/game/effects.ts      cosmetic impact effects (real time, Math.random; never touch game state)
src/game/textScreen.ts   emulated PC-98 80×25 text VRAM (gotoxy / cprintf semantics)
src/game/hiscoreTable.ts high score tables (shared with the Worker), see docs/hiscore.md
src/game/hiscoreStore.ts YOUR HI-SCORE and last initials in localStorage
src/game/hiscoreScreens.ts  initials entry and ranking screens (written on Game.overlay)
src/net/worldScores.ts   client of the WORLD HI-SCORE API
src/render/vector.ts     vector-scan renderer (beam, glow, persistence; Green / White)
src/render/view3d.ts     camera, projection, clipping, drawModel, view enlargement
src/render/gameRender.ts frame, mountains, objects, radar, sight, HUD
src/render/font.ts       stroke font (4×6 grid glyphs)
src/render/effectsRender.ts  draws the impact effects as 3D vector lines
src/render/hiddenLine.ts     optional hidden line removal (cube icon on the HUD); cuts edges by faces
src/render/modelFaces.ts     hand-written model faces for it (the original has edges only)
src/audio/beep.ts        8253 beeper emulation (divisors, priorities, VSYNC ticks)
src/data/                models and tables extracted from the executable (do not hand-edit)
src/ui/touchControls.ts  on-screen stick and buttons for touch screens (sets keys on Input)
src/ui/sideAds.ts        Ninja AdMax banners beside the game screen (desktops only, built site only)
src/ui/adConfig.ts       AdMax slot IDs and banner size, shared with the About pages (tools/aboutPages.ts)
src/debug/modelViewer.ts ?viewer
public/                  PWA manifest, service worker (sw.js), icons (tools/make_icons.py)
tools/aboutPages.ts      Vite plugin: About pages (about/, ja/about/) from the READMEs, their AdMax banners, sitemap.xml, robots.txt
worker/                  Cloudflare Worker: /api/scores on Workers KV (one key per month of the player's local time)
tools/devScoresApi.ts    Vite plugin: the same API in memory for `npm run dev`
```

## Concepts you must know

- **Time is in original frames.** The original ran at about 11.3 fps (5 VSYNC ticks at 56.42 Hz). State keeps the original units. Each 60 Hz step advances `position += v * K`, `timer -= K` and `rate * K`. When porting a per-frame event (a sound retrigger, a "lines per frame" effect), fire it when `Math.floor(counter)` crosses an integer. Don't fire it on every step.
- **Angles have 256 steps per circle.** 0 = +X, 64 = +Y, counter-clockwise. Use `wrap256` and `diff256`, not radians.
- **Speeds are quantized.** The original computed movement as `((v >> 6) * sin) >> 2`, so speeds snap to multiples of 64. `mulBig` / `moveBig` reproduce this, and it sets the real enemy speeds. Keep it.
- **Coordinates are absolute, and relative positions wrap.** The original stored int16 coordinates relative to the player. The port stores absolute positions and rebuilds relative ones with `g.relX` / `g.relY`, which wrap with `wrap16` (±0x8000). Obstacles wrap with a 0x3fff period (`obstacleRel`). Any difference between two positions must go through one of these. The helicopter is the exception: its coordinates are already player-relative, because the original never subtracted the player's motion from them.
- **The text HUD is a character grid.** Write with `g.text.put(col, row, text, color)` (1-based, like `gotoxy`) or `g.text.putCentered`. Text persists until overwritten or until `initRound` clears the screen, just like text VRAM. Keep text on the grid; don't add pixel offsets. Use the original row numbers: rows 9 and below lie on the 3D view and are drawn lower down to follow its enlargement (`textDisplayRow`). The high score screens are the exception: they write on `g.overlay`, whose rows are the display's own 16 px rows, so that table rows are evenly spaced.
- **The 3D view is enlarged.** The logical screen is 640×464. The original 512×256 view is scaled 1.25× to the full width. Draw on the view in the original coordinates (`VIEW`) between `beginView(r)` and `endView(r)`; draw the radar and HUD outside them.
- **Touch screens get on-screen controls; desktops must not change.** `src/ui/touchControls.ts` turns fingers into virtual keys on `Input` (`setVirtual`, `tap`), so the game reads them like keyboard keys. It only runs on `pointer: coarse` devices (or `?touch=1`). Keep desktop behavior unchanged when you touch this code.
- **Colors.** Green is the default. White is for shells, the centered player-facing messages and the demo prompts. Brightness falls with depth (`depthBrightness`). The renderer quantizes brightness to 16 levels.

## Finding the original behavior

- **Spec**: [docs/analysis.md](docs/analysis.md) (Japanese). It covers structure, coordinates, the enemy AI, the tables and the round flow.
- **Decompiled code**: `analysis/ghidra_out/game.c` holds the game code. Function and global names come from `analysis/names.txt`. Print selected functions by offset:
  ```sh
  python3 analysis/extract.py analysis/ghidra_out/game.c 33ba 3d5f
  ```
- **Data**: `analysis/data/hetzer_data.json`, written by `analysis/extract_data.py`. `src/data/hetzer_data.json` is a copy of it.
- **Re-decompiling**: run `analysis/run_ghidra.sh`. It needs Ghidra and JDK 25. Add new names to `names.txt` before you re-run it.
- **Running the original**: use DOSBox-X in PC-98 mode with `analysis/dosbox-pc98.conf`. It needs the private `org/` folder.

## Verifying changes

1. Run `npm run typecheck`.
2. For logic changes, write a small `tsx` script in a scratch directory. Import from `src/` and shim `localStorage`, as `tools/simulate.ts` does. Drive `gameStep` and check the state, for example that the helicopter docks or that the destroyed sequence lasts the expected time.
3. For visual changes, take a headless screenshot. `pre=N` runs N steps before the first frame, so the result is deterministic:
   ```sh
   "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --headless=new --disable-gpu \
     --hide-scrollbars --window-size=640,464 --virtual-time-budget=8000 \
     --screenshot=/tmp/shot.png "http://localhost:5173/?debug=1&start=1&hold=17&pre=900"
   ```
   Headless Chrome sometimes returns a black frame. Retry until the image is not black.
4. Update `docs/changes.md` (and `docs/development.md` if the workflow changed).

## Code style

- TypeScript in strict mode with `isolatedModules`. Use `const` objects plus a union type instead of `enum`.
- Name magic numbers from the original after their meaning, and keep the original hex value next to them when it helps cross-referencing (`GAME_OVER_END = 0x38`).
- Point to the original routine in comments, for example `(original 1000:33ba)` or `(original player_update)`.
- Keep game logic (`src/game`) separate from rendering (`src/render`). Game code may write to the text screen, but must not draw.

## Git and deployment

- Commit messages: an imperative summary line, then a short bullet list of what changed.
- The repository lives at https://github.com/Precision-Marks/neu_hetzer. The site is https://hetzer.precision-marks.com/, a Cloudflare Worker serving static assets plus `/api/scores` (`worker/`, Workers KV binding `SCORES`): on every push to `main`, Workers Builds runs `npm run build` and `npx wrangler deploy` with `wrangler.jsonc`. Other branches get `npx wrangler preview` instead, which needs the `previews` block there; it is empty so that previews cannot touch the production scores (`/api/scores` answers 503). Cloudflare does not inject the Web Analytics beacon there, so `vite.config.ts` adds it to production builds only (`CF_BEACON_TOKEN`). The old GitHub Pages workflow (`.github/workflows/deploy.yml`, https://precision-marks.github.io/neu_hetzer/) now runs only by hand (`workflow_dispatch`). `vite.config.ts` uses `base: './'`; keep it so that the build works under the repository subpath.
