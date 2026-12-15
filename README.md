# NEU HETZER

**A browser revival of _HETZER_, a 3D wireframe hover-tank game for the NEC PC-9801 (1989).**

The original C source was lost long ago, so the game was rebuilt from its own executable: the DOS binary was unpacked, disassembled and decompiled, and its logic, models and tables were ported to TypeScript. The result plays like the original and looks like a vector-scan arcade monitor.

### ▶ [Play in your browser](https://tinoue.github.io/neu_hetzer/)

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
| Esc | Pause; press any key to resume |

A gamepad works too: D-pad or left stick to move, LB / RB or the right stick for the turret, A or RT to fire, START to pause.

On a phone or tablet, on-screen controls appear instead: a stick on the left to move, and turret (◁ ▷) and FIRE buttons on the right. A finger can slide without lifting, from forward to reverse on the stick or from one button to another. Hold the phone upright (game on top, controls below) or sideways. The game goes full screen at your first touch where the browser allows it (Android). Add the page to your home screen to play it full screen, offline too.

Chrome is the recommended desktop browser. Browsers keep pages silent until you press a key (or lift your finger on a touch screen), so the sound starts then; gamepad buttons alone do not count. On an iPhone in silent mode there is no sound. The high score is kept in your browser's local storage.

## Faithful, with a few changes

The game logic follows the original closely, and the speeds, AI and scoring match the 1989 release:

- The original ran at about 11.3 fps. NEU HETZER runs a fixed 60 Hz step, with every speed, timer and turn rate converted so the game plays at the original pace.
- The original used lookup tables for angles and trigonometry. NEU HETZER computes them in floating point, but keeps the speed quantization that shapes the game's balance.
- The original drew raster lines on the PC-9801. NEU HETZER draws vector-scan style graphics instead: green phosphor, glow, persistence and depth-based brightness, with a stroke font.
- The SOLID checkbox under the spare tanks turns on hidden line removal, which the original did not have. It is on by default; clear it to see the original see-through wireframes. Your browser remembers the setting.

Some controls, messages and timings were changed on purpose. [docs/changes.md](docs/changes.md) lists every change (in Japanese).

## Development

You need Node.js 22 or later.

```sh
npm install
npm run dev        # dev server at http://localhost:5173/
npm run build      # type check + production build into dist/
npm run typecheck
```

The build uses relative paths, so `dist/` can be served from any static host. Every push to `main` is built and deployed to GitHub Pages by [.github/workflows/deploy.yml](.github/workflows/deploy.yml).

Useful URL parameters while developing:

| Parameter | What it does |
|---|---|
| `?debug=1` | Debug keys: C = clear the round, U = toggle invincibility |
| `&start=1` | Skip the demo and start a game |
| `&hold=N` | Hold input bits N down (e.g. 17 = forward + fire) |
| `&pre=N` | Run N steps before the first frame (for headless screenshots) |
| `?fx=orig` | Use the original impact dots instead of the ricochet streaks and debris |
| `&fxtest=1` | Spawn impact effects in front of the player every 48 steps |
| `?viewer` | Model viewer |
| `?touch=1` / `?touch=0` | Force the on-screen touch controls on / off |

`npx tsx tools/simulate.ts [steps] [inputBits] [demo0/1]` runs the game logic without a browser.

```
src/
  core/     timing (60 Hz conversion), 256-step angles, input, Turbo C compatible RNG
  game/     player, helicopter, enemies, shells, rounds, 80x25 text screen
  render/   vector-scan renderer, stroke font, 3D projection, HUD
  audio/    PC-98 beeper emulation with WebAudio
  data/     models and tables extracted from the original executable
analysis/   reverse-engineering scripts (Ghidra, data extraction, DOSBox-X config)
docs/       design notes, written in Japanese
```

### Documents (Japanese)

- [docs/development.md](docs/development.md): development notes and the reverse-engineering workflow
- [docs/analysis.md](docs/analysis.md): specification of the original, recovered from the executable
- [docs/implementation.md](docs/implementation.md): design of the port
- [docs/changes.md](docs/changes.md): every intentional change from the original

If you work on the code with a coding agent, [AGENTS.md](AGENTS.md) explains the project's rules.

## 日本語

NEU HETZER(ノイ ヘッツァー) は、1989 年に PC-9801 向けに作った 3D ワイヤフレーム戦車ゲーム「HETZER」を、ブラウザで遊べるように復刻したものです。

C のソースは残っていなかったので、実行ファイルを逆アセンブル・逆コンパイルし、ゲームロジック・モデル・各種テーブルを TypeScript に移植しました。ゲームの中身は原作に忠実です。表示はベクタースキャンモニタ風にしました。

- **遊ぶ**: https://tinoue.github.io/neu_hetzer/
- **操作**: ↑↓ で前進・後退、←→ で車体の旋回、Z / X で砲塔の旋回、スペースで発射、Esc で一時停止
- **資料**: 開発メモ、原作の解析結果、原作からの変更点は [docs/](docs/) にあります
- **作者**: 井上 健（1989 年の原作と、2026 年の NEU HETZER）

## Author

**Takeshi Inoue** ([@tinoue](https://github.com/tinoue)) wrote the original HETZER for the PC-9801 in 1989 with Turbo C and BGI, and rebuilt it as NEU HETZER in 2026.

## License

[Apache License 2.0](LICENSE). Copyright (C) 1989-2026 Takeshi Inoue.
