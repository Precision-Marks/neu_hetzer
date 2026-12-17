# NEU HETZER

[日本語](README.md) | **English**

**A browser revival of _HETZER_, a 3D wireframe hover-tank game for the NEC PC-9801 (1989).**

The original C source was lost long ago, so the game was rebuilt from its own executable: the DOS binary was unpacked, disassembled and decompiled, and its logic, models and tables were ported to TypeScript. The result plays like the original and looks like a vector-scan arcade monitor.

### ▶ [Play in your browser](https://hetzer.precision-marks.com/)

The game page uses Cloudflare Web Analytics to count visits. It is anonymous, sets no cookies and collects nothing that identifies you.

<p align="center">
  <img src="docs/images/title.png" width="48%" alt="NEU HETZER title screen">
  <img src="docs/images/gameplay.png" width="48%" alt="NEU HETZER gameplay">
</p>

## The mission

You command HETZER, a light, fast hover tank built to strike deep behind enemy lines together with an airborne unit. A friendly jet helicopter drops you into the combat zone. Destroy every enemy headquarters while fighting off its defenders, then dock with the helicopter to get out.

- **LINX**: fast scout cars. They patrol around their HQ and report your position.
- **BLITZ**: medium tanks sent out by an alerted HQ.
- **PIKE**: heavy tanks with an independent turret. They show up more as your level rises.
- **HQ**: the target. An HQ that spots you keeps sending out tanks.

Armor matters. A hit from behind does double damage and a hit from the side does 1.5×, for you and for the enemy alike. Hits can also damage your engine, rudder, turret or gun. Wipe out every defender before docking to double your mission bonus.

| | Points |
|---|---|
| LINX / BLITZ / PIKE | 500 / 1,000 / 1,500 |
| HQ | 2,000 |
| Mission bonus | 500 × mission number (× 2 if no enemy is left) |

You get an extra tank at 10,000 points and then every 100,000 points.

## Controls

| Key | Action |
|---|---|
| ↑ / ↓ | Forward / reverse |
| ← / → | Turn the hull |
| Z / X | Turn the turret |
| Space | Fire (and start the game) |
| P / Pause | Pause; press any key to resume |

A gamepad works too: D-pad or left stick to move, LB / RB or the right stick for the turret, A or RT to fire, START to pause.

On a phone or tablet, on-screen controls appear instead: a stick on the left to move, and turret (◁ ▷) and FIRE buttons on the right. A finger can slide without lifting, from forward to reverse on the stick or from one button to another. Hold the phone upright (game on top, controls below) or sideways. The game goes full screen at your first touch where the browser allows it (Android). Add the page to your home screen to play it full screen, offline too.

Chrome is the recommended desktop browser. Browsers keep pages silent until you press a key (or lift your finger on a touch screen), so the sound starts then; gamepad buttons alone do not count. On an iPhone in silent mode there is no sound.

## Faithful, with a few changes

The game logic follows the original closely, and the speeds, AI and scoring match the 1989 release:

- The original ran at about 11.3 fps. NEU HETZER runs a fixed 60 Hz step, with every speed, timer and turn rate converted so the game plays at the original pace.
- The original used lookup tables for angles and trigonometry. NEU HETZER computes them in floating point, but keeps the speed quantization that shapes the game's balance.
- The original drew raster lines on the PC-9801. NEU HETZER draws vector-scan style graphics instead: green phosphor, glow, persistence and depth-based brightness, with a stroke font.
- A row of icons sits under the spare tanks. Hover over one to see what it does.
  - Cube: turns on hidden line removal, which the original did not have. It is on by default; turn it off to see the original see-through wireframes. The icon shows what a click does: a see-through cube while it is on, a solid cube while it is off. Your browser remembers the setting.
  - Corner brackets (computers only): switches to full screen and back. Leaving full screen pauses the game.
  - Circled i (in the demo and while paused only): opens the game's About page, the web version of this README.
- High score tables were added: your own top 30, kept in your browser (YOUR HI-SCORE), and this month's top 30 online (WORLD HI-SCORE, reset on the 1st of every month). Make either one and you enter three initials after the game over: pick each letter with ← → and FIRE, or type it on the keyboard. Your last initials are filled in, so if they stay the same, just press FIRE three times. The tables show between demo rounds, with your own scores in white in the WORLD table. In the demo, click (or tap) the high score at the top right to show them at once.

Some controls, messages and timings were changed on purpose. [docs/changes.md](docs/changes.md) lists every change (in Japanese).

## Documents (Japanese)

- [docs/development.md](docs/development.md): how to build and debug the game (commands, debug URL parameters, directory layout) and the reverse-engineering workflow
- [docs/analysis.md](docs/analysis.md): specification of the original, recovered from the executable
- [docs/implementation.md](docs/implementation.md): design of the port
- [docs/changes.md](docs/changes.md): every intentional change from the original
- [docs/hiscore.md](docs/hiscore.md): specification of the high score tables

If you work on the code with a coding agent, [AGENTS.md](AGENTS.md) explains the project's rules and commands in English.

## Author

**Takeshi Inoue (Precision Marks)** ([@tinoue](https://github.com/tinoue)) wrote the original HETZER for the PC-9801 in 1989 with Turbo C and BGI, and rebuilt it as NEU HETZER in 2026.

## License

[Apache License 2.0](LICENSE). Copyright (C) 1989-2026 Takeshi Inoue (Precision Marks).
