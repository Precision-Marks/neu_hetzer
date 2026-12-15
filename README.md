# NEU HETZER

PC-9801 版 3D ワイヤフレーム戦車ゲーム **HETZER**（井上 健, Turbo C + BGI）を、ブラウザ（Chrome 想定）向けにリニューアルするプロジェクト。

現在は **Step 1: ほぼそのままの移植**。元の C ソースは残っていないため、`org/HETZER.EXE` を逆アセンブル・逆コンパイルして解析し、その結果をもとに TypeScript で再実装している。

- ベクタースキャンモニタ風の描画（緑の単色、グロー、残光、奥行きで輝度を変える）
- 文字はベクター描画のストロークフォント
- 角度や三角関数は元の 8/16bit 最適化をやめて高精度で計算する。ゲームバランスは元の値を保つ
- 元は約 11.3fps（56.42Hz VSYNC の 5 フレームごと）で動いていた。これを 60Hz 固定ステップに換算して動かす

## 遊び方

```sh
npm install
npm run dev
```

ブラウザで http://localhost:5173/ を開く。デモ画面でスペースを押すとゲームが始まる。

### キー操作

| キー | 動作 |
|---|---|
| ↑ / ↓ | 前進 / 後退 |
| ← / → | 車体の左旋回 / 右旋回 |
| Z / X | 砲塔の左旋回 / 右旋回 |
| Space | 砲弾発射 |
| Esc | 一時停止（`PAUSED` を表示。何かキーを押すと再開） |

効果音は WebAudio で元のビープ音を再現している。ブラウザの自動再生制限のため、最初にキーを押したときから鳴る。

### ゲームの目的

ホバータンク「ヘッツアー」で敵の防衛部隊（LINX / BLITZ / PIKE）を排除し、すべての敵司令部（HQ）を破壊する。そのあと味方のジェットヘリとドッキングして戦域を離脱する。詳細は元のマニュアル `org/HETZER.TXT`（Shift_JIS）を参照。

ハイスコアは localStorage（キー `neu_hetzer_hiscore`）に保存される。

## 開発

| コマンド | 内容 |
|---|---|
| `npm run dev` | 開発サーバ（Vite） |
| `npm run build` | 型チェックのあと `dist/` に出力（`base: './'` なので静的ホスティングでそのまま動く） |
| `npm run preview` | ビルド結果を確認する |
| `npm run typecheck` | 型チェックだけを行う |
| `npx tsx tools/simulate.ts [steps] [inputBits] [demo0/1]` | ブラウザなしでゲームロジックを走らせ、状態を表示する |

### デバッグ用 URL パラメータ

| パラメータ | 内容 |
|---|---|
| `?debug=1` | デバッグキーを有効にする（C = ラウンドクリア、U = 無敵トグル）。タイトルバーに内部状態を表示する |
| `&start=1` | デモを飛ばしてゲームを開始する |
| `&hold=N` | 入力ビット N を常に押した状態にする（例: 17 = 前進＋発射） |
| `&pre=N` | 最初の描画前に N ステップ進める。ヘッドレス Chrome でスクリーンショットを撮るときに使う |
| `?viewer` | モデルビューア（`&m=モデル番号&h=向き`。矢印キーでモデルと距離を切り替える） |

例: `http://localhost:5173/?debug=1&start=1&hold=17&pre=900`

## ディレクトリ構成

```
docs/
  plan.md            全体の方針（Step 1 の要件）
  analysis.md        EXE 解析結果の仕様書（座標系、敵 AI、テーブル類など）
  implementation.md  Step 1 の実装方針と作業計画
org/                 オリジナルの HETZER.EXE とマニュアル HETZER.TXT
src/
  main.ts            60Hz 固定ステップのメインループ
  core/              時間換算(K)、256 分割角度、入力、Turbo C 互換乱数
  render/            ベクター描画、ストロークフォント、3D 投影、ゲーム画面描画
  game/              ゲームロジック（自車、ヘリ、敵、砲弾、ラウンド進行、テキスト画面）
  audio/             ビープ音（8253 タイマーの分周値を再現）
  data/              EXE から抽出したモデルとテーブル
  debug/             モデルビューア
tools/simulate.ts    ヘッドレスシミュレータ
analysis/            EXE 解析用のツールと中間生成物
```

## EXE 解析

詳細は `docs/analysis.md`。手順の概略は次のとおり。

1. `deark -m diet org/HETZER.EXE` で DIET 圧縮を展開し、`analysis/hetzer.000.exe` を得る。
2. Ghidra（headless、JDK 25 が必要）で逆コンパイルする。`analysis/run_ghidra.sh` を実行すると、`names.txt` の関数名・変数名を当てたうえで `analysis/ghidra_out/` に C コードを出力する。
3. `analysis/extract_data.py` で、データセグメントからモデルとテーブルを `analysis/data/hetzer_data.json` に抽出する。`src/data/hetzer_data.json` はこのファイルのコピー。
4. 原作の動作確認には DOSBox-X（PC-98 モード）を使う。設定は `analysis/dosbox-pc98.conf`。

## 原作との違い（Step 1）

- 60fps で動かすため、速度・タイマー・旋回量などの定数をすべて換算している
- バトルゾーン操作モード（`-B`）とステラー7 操作モード（`-S`）は省略した
- Shift による砲塔旋回（左右トグル）と、照準上の砲塔旋回方向の矢印は廃止した
- 一時停止メニュー（CTRL-R / CTRL-D）は廃止した。Esc で停止して `PAUSED` を表示し、何かキーを押すと再開する
- HQ との当たり判定は、生きている HQ だけを対象にしている
- 隠しコマンドは `?debug=1` のときだけ使える
- メッセージの英語を見直した: `DOCK WITH FRIEND` → `PREPARE FOR SKYHOOK`、`RUSH INTO NEXT MISSION` → `PROCEED TO NEXT MISSION`、`TURLET` → `TURRET`、`GOOD WORK ! BONUS n` → `GOOD WORK! BONUS n`（敵全滅の 2 倍ボーナスは `BONUS n X 2` と表示）
- 画面中央のメッセージは白で表示する
