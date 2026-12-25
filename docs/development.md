# NEU HETZER 開発メモ

開発者向けの内部資料。公開向けの説明はリポジトリ直下の [README.md](../README.md)（英語版は [README.en.md](../README.en.md)）、コーディングエージェント向けの指示は [AGENTS.md](../AGENTS.md) を参照。

PC-9801 版 3D ワイヤフレーム戦車ゲーム **HETZER**（井上 健, Turbo C + BGI）を、ブラウザ（Chrome 想定）向けにリニューアルするプロジェクト。PC-9801 版のほかに SMC-777 版（Z80, CP/M-80）もあった（プレイ動画: https://www.youtube.com/watch?v=0pzvvfsUxZU ）。

現在は **Step 1: ほぼそのままの移植**。元の C ソースは残っていないため、`org/HETZER.EXE` を逆アセンブル・逆コンパイルして解析し、その結果をもとに TypeScript で再実装している。`org/` は Git の管理外で、作者の手元にだけある。

Step 1 の要件:

- ベクタースキャンモニタ風の描画（緑の単色、グロー、残光、奥行きで輝度を変える）
- 文字はベクター描画のストロークフォント
- 角度や三角関数は元の 8/16bit 最適化をやめて高精度で計算する。ゲームバランスは元の値を保つ
- 元は約 11.3fps（56.42Hz VSYNC の 5 フレームごと）で動いていた。これを 60Hz 固定ステップに換算して動かす
- キー操作は当初 WASD 案だったが、カーソルキーで移動、Z / X で砲塔に変更した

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
| P / Pause | 一時停止（`PAUSED` を表示。何かキーを押すと再開） |

ゲームパッド（十字キー / 左スティック = 移動、LB / RB / 右スティック = 砲塔、A / RT = 発射、START = 一時停止）でも操作できる。

スマートフォン・タブレットでは画面上にコントローラーが出る（左: スティック、右: `◁` `▷` 砲塔、`FIRE` 発射、`II` 一時停止）。詳細は [changes.md](changes.md) の 2.1。

効果音は WebAudio で元のビープ音を再現している。ブラウザの自動再生制限のため、最初にキーを押したとき（タッチ画面では最初に指を離したとき）から鳴る。

### ゲームの目的

ホバータンク「ヘッツアー」で敵の防衛部隊（LINX / BLITZ / PIKE）を排除し、すべての敵司令部（HQ）を破壊する。そのあと味方のジェットヘリとドッキングして戦域を離脱する。詳細は元のマニュアル `org/HETZER.TXT`（Shift_JIS）を参照。

ハイスコアは 2 種類ある。YOUR HI-SCORE は localStorage（キー `neu_hetzer_scores`、前回のイニシャルは `neu_hetzer_initials`）、WORLD HI-SCORE はサーバー（下の「ハイスコア API」）に保存される。仕様は [hiscore.md](hiscore.md)。

## 開発

Node.js 22 以降が必要。最初に `npm install` で依存パッケージを入れる。

| コマンド | 内容 |
|---|---|
| `npm run dev` | 開発サーバ（Vite） |
| `npm run build` | 型チェックのあと `dist/` に出力（`base: './'` なので静的ホスティングでそのまま動く） |
| `npm run preview` | ビルド結果を確認する |
| `npm run typecheck` | 型チェックだけを行う |
| `npx tsx tools/simulate.ts [steps] [inputBits] [demo0/1]` | ブラウザなしでゲームロジックを走らせ、状態を表示する |

公開先は https://hetzer.precision-marks.com/ （Cloudflare Workers の静的アセット）。`main` にプッシュするたびに、Workers Builds が Git 連携で `npm run build` を実行し、続けて `npx wrangler deploy` で `dist/` を上げる。設定は [wrangler.jsonc](../wrangler.jsonc) にある。`name` はダッシュボードの Worker 名と一致させること。

`main` 以外のブランチにプッシュすると、`npx wrangler deploy` の代わりに `npx wrangler preview` が動き、本番とは別のプレビュー版ができる。これには [wrangler.jsonc](../wrangler.jsonc) の `previews` ブロックが必要で、ないとプルリクエストのチェックが失敗する。本番のスコアに書き込まないように、ブロックは空にしてある。そのため、プレビュー版では WORLD HI-SCORE の API（`/api/scores`）は 503 を返す。

以前の GitHub Pages 用ワークフロー [.github/workflows/deploy.yml](../.github/workflows/deploy.yml)（https://precision-marks.github.io/neu_hetzer/）は、リポジトリを Precision-Marks に移したときに自動実行を止めた。Actions タブから手動で実行したときだけ動く（`workflow_dispatch`）。

アクセス解析には Cloudflare Web Analytics（Cookie なし）を使う。Workers の独自ドメインでは Cloudflare がビーコンを自動で埋め込まないので、[vite.config.ts](../vite.config.ts) のプラグインが `npm run build` のときだけ埋め込む。そのため、開発サーバやヘッドレスでのスクリーンショット撮影は計測されない。サイトトークンは同じファイルの `CF_BEACON_TOKEN` にある（hetzer.precision-marks.com 用）。空にすると埋め込まれない。

### 広告（忍者AdMax）

デスクトップでは、ゲームのページと紹介ページの右側に、忍者AdMax のバナー（160×600）を 1 つ出す。ゲームのページは [src/ui/sideAds.ts](../src/ui/sideAds.ts)、紹介ページは [tools/aboutPages.ts](../tools/aboutPages.ts) の `adsHtml` が担当する。

- 広告を出すかどうかは [src/ui/adConfig.ts](../src/ui/adConfig.ts) の `ADS_ENABLED` で切り替える。現在は `false`（i-mobile への切り替えを検討中のため、忍者AdMax を止めている）。`false` のときは、ビルドしたページに広告も広告の処理も入らない。開発サーバの `?ads=1` の点線の枠は出る
- 広告枠の ID は [src/ui/adConfig.ts](../src/ui/adConfig.ts) の `ADMAX_ID` に書く（AdMax の管理画面で PC 用 160×600 の広告枠を作り、非同期タグの `data-admax-id` の値を写す）。空なら広告は出さず、広告に関わる処理も何もしない。2 つのページで同じ枠を使う
- ゲームのページの配置: 広告は常に出す（全画面表示中も）。端・ゲーム画面・広告・端の 3 つの間隔を揃える。余白が足りなければゲーム画面を縮めて場所を空ける。広告との間は最低 16px 空ける。高さが 600px に満たないウィンドウでは、広告を縮小して収める
- 紹介ページの配置: 幅が 1160px 以上なら、中央の本文の右側の余白の真ん中に出す。それより狭ければ右端に出し、本文をその分左に寄せる。どちらも画面に固定し、スクロールしても動かない
- 広告枠は読み込み時に作る。AdMax の SDK（`https://adm.shinobi.jp/st/t.js`）は読み込まれたときに一度だけ枠を探すため、あとから枠を足せない
- 広告をクリックしてキーボードのフォーカスが広告に移ったら、ゲームを一時停止する
- ゲームのページ（`index.html`）の `<noscript>` に、日本語の紹介文（ミッション、敵、操作、リンク）を置く。広告の入札業者やクローラーはスクリプトを動かさずに HTML を読むので、canvas だけのページでは内容が分からず、入札がほとんど付かなかった。内容を README から変えたときは、ここも合わせる
- タッチ画面（`pointer: coarse`）と `?viewer` では出さない
- 本物の広告は `npm run build` したページでだけ読み込む。開発サーバでは出さない。`?ads=1` を付けると、広告の位置に点線の枠を描く（ゲームのページ、紹介ページとも）
- ヘッドレス Chrome は、起動直後のウィンドウの高さが `--window-size` より 87px ほど小さい。広告の配置を撮るときは、その分を足す（例: 高さ 650 のつもりなら `--window-size=1280,737`）
- ads.txt を置くときは、AdMax の管理画面（広告枠設定 → ads.txt を取得）の内容を `public/ads.txt` に保存する（ビルドでサイトの直下に出る）

### ハイスコア API（WORLD HI-SCORE）

Worker のスクリプト [worker/index.ts](../worker/index.ts) が `/api/scores` だけを受け持ち、それ以外のパスは静的アセットとして配信される（`wrangler.jsonc` の `assets.run_worker_first`）。処理の本体は [worker/scoresApi.ts](../worker/scoresApi.ts)、表の操作はゲームと共通の `src/game/hiscoreTable.ts`。データは Workers KV（バインディング `SCORES`）に、月ごとのキー `scores:YYYY-MM` で置く（月はプレイヤーの現地時刻で決める。[hiscore.md](hiscore.md) の 7 節）。月が変わると新しいキーになるので、リセットの作業はいらない。

- 最初の 1 回だけ、KV のネームスペース `HETZER_SCORES` を作り、表示された id を `wrangler.jsonc` の `kv_namespaces` に書く: `npx wrangler kv namespace create HETZER_SCORES`。ネームスペースの名前（ダッシュボードでの表示名）とバインディング名は別物で、コードからはバインディング名 `SCORES` で使う。wrangler が表示する設定例のバインディング名は `HETZER_SCORES` になっているが、書き写すのは id だけでよい
- 開発サーバ（`npm run dev`）では、[tools/devScoresApi.ts](../tools/devScoresApi.ts) の Vite プラグインが同じ処理をメモリ上の KV で動かす。サーバを再起動すると消える。`curl -X POST -H 'content-type: application/json' --data '{"n":"ABC","s":1500}' localhost:5173/api/scores` で登録できる。
- 本番のデータを見る / 消す: `npx wrangler kv key get --binding SCORES --remote scores:2026-12`、`npx wrangler kv key delete --binding SCORES --remote scores:2026-12`
- Service Worker（`public/sw.js`）は `/api/` をキャッシュしない。

### 紹介ページ・サイトマップ

ゲームの紹介ページは、[tools/aboutPages.ts](../tools/aboutPages.ts) の Vite プラグインがビルド時に README から生成する。英語版 `about/` は README.en.md から、日本語版 `ja/about/` は README.md から作る。内容を直すときは README を直せばよい（2 つの README を揃える運用はそのまま）。黒地に緑の文字のスタイルも同じファイルにある。README 内のリンクは生成時に書き換える。もう一方の README は対応する紹介ページへ、`docs/images/` の画像はサイトの `images/` へ、それ以外の相対リンク（`docs/*.md`、`LICENSE` など）は GitHub 上のファイルへ向ける。ゲームの URL（https://hetzer.precision-marks.com/）へのリンクは相対リンクにする。ページの末尾には、親サイトのプライバシーポリシー、GitHub、Precision Marks へのリンクを置く。

同じプラグインが `sitemap.xml` と `robots.txt` も出力する。開発サーバでも同じパス（http://localhost:5173/about/ など）で確認できる。HUD の「丸に i」のアイコンは、ブラウザの言語設定に合わせてどちらかの紹介ページを開く。

### デバッグ用 URL パラメータ

| パラメータ | 内容 |
|---|---|
| `?debug=1` | デバッグキーを有効にする（C = ラウンドクリア、U = 無敵トグル）。タイトルバーに内部状態を表示する |
| `&start=1` | デモを飛ばしてゲームを開始する |
| `&hold=N` | 入力ビット N を常に押した状態にする（例: 17 = 前進＋発射） |
| `&pre=N` | 最初の描画前に N ステップ進める。ヘッドレス Chrome でスクリーンショットを撮るときに使う |
| `?fx=orig` | 命中エフェクトを原作の白い点の表示に戻す（既定は跳弾の筋 + 破片）。デバッグモードでなくても使える |
| `&fxtest=1` | 自車の正面 1200 の位置に、命中エフェクトを 48 ステップごとに発生させる（敵への命中と障害物への命中を交互に） |
| `?hlr=1` / `?hlr=0` | 陰線処理を ON / OFF にする（そのページを開いている間だけ。立方体のアイコンで保存した設定は変えない）。デバッグモードでなくても使える |
| `&entry=N` | スコア N でゲームオーバーになったものとして、イニシャル入力画面を出す（入賞しなければデモへ）。WORLD には開発サーバでだけ登録する |
| `?noworld=1` | WORLD HI-SCORE に登録しない（入賞判定は YOUR だけで行う。WORLD の取得と表示はふだんどおり）。デバッグモードでなくても使える |
| `&ranking=1` | デモのランキング表示（YOUR → WORLD）をすぐに出す |
| `?viewer` | モデルビューア（`&m=モデル番号&h=向き`。矢印キーでモデルと距離を切り替える。`&hlr=1` で陰線処理） |
| `?touch=1` / `?touch=0` | タッチ用コントローラーを強制的に出す / 出さない（既定は `pointer: coarse` の端末だけに出す） |
| `?ads=1` | 開発サーバで、広告の位置に点線の枠を描く（「広告（忍者AdMax）」を参照） |

例: `http://localhost:5173/?debug=1&start=1&hold=17&pre=900`

### スマートフォン対応の確認

- 画面の配置: ヘッドレス Chrome はウィンドウ幅に下限（約 500px）があるので、縦持ちの幅（390px など）は、その大きさの iframe に `?touch=1` のページを入れて撮る。
- タッチ操作: Chrome DevTools Protocol の `Emulation.setTouchEmulationEnabled` と `Input.dispatchTouchEvent` で指の動きを送り、`?debug=1` のタイトルバーの状態（速度 `v`、砲塔 `view`、砲弾数）で確かめる。ページ内で `import('/src/ui/touchControls.ts')` して `computeLayout` を呼ぶと、ボタンの座標が得られる。
- ゲームパッド: ヘッドレス Chrome では、ページ内で `navigator.getGamepads` を偽のパッドを返す関数に差し替えて確かめる（`Input.pollGamepads` が毎ステップ呼ぶ）。
- PWA: Service Worker は本番ビルドでだけ登録する（`npm run build && npm run preview` で確認）。アイコンは `python3 tools/make_icons.py`（Pillow が必要）で `public/icons/` に作る。

## ディレクトリ構成

```
docs/
  README.md          資料の一覧
  development.md     この開発メモ
  analysis.md        EXE 解析結果の仕様書（座標系、敵 AI、テーブル類など）
  implementation.md  Step 1 の実装方針と作業計画
  changes.md         オリジナルからの変更点
  hiscore.md         ハイスコア・ランキングの仕様
org/                 オリジナルの HETZER.EXE とマニュアル HETZER.TXT（Git 管理外）
src/
  main.ts            60Hz 固定ステップのメインループ
  core/              時間換算(K)、256 分割角度、入力、Turbo C 互換乱数
  render/            ベクター描画、ストロークフォント、3D 投影、ゲーム画面描画、陰線処理（モデルの面は modelFaces.ts に手で定義）
  game/              ゲームロジック（自車、ヘリ、敵、砲弾、ラウンド進行、テキスト画面）
  audio/             ビープ音（8253 タイマーの分周値を再現）
  data/              EXE から抽出したモデルとテーブル
  net/               WORLD HI-SCORE の API クライアント
  ui/                タッチ画面用のコントローラー、ツールチップ、デスクトップの広告
  debug/             モデルビューア
public/              PWA のマニフェスト、Service Worker（sw.js）、アイコン
worker/              Cloudflare Worker（/api/scores）
tools/simulate.ts    ヘッドレスシミュレータ
tools/devScoresApi.ts  開発サーバで /api/scores に答える Vite プラグイン
tools/aboutPages.ts  README から紹介ページ・サイトマップを生成する Vite プラグイン
tools/make_icons.py  アプリアイコンの生成
analysis/            EXE 解析用のツールと中間生成物
```

## EXE 解析

詳細は [analysis.md](analysis.md)。手順の概略は次のとおり。

1. `deark -m diet org/HETZER.EXE` で DIET 圧縮を展開し、`analysis/hetzer.000.exe` を得る。
2. Ghidra（headless、JDK 25 が必要）で逆コンパイルする。`analysis/run_ghidra.sh` を実行すると、`names.txt` の関数名・変数名を当てたうえで `analysis/ghidra_out/` に C コードを出力する。
3. `analysis/extract_data.py` で、データセグメントからモデルとテーブルを `analysis/data/hetzer_data.json` に抽出する。`src/data/hetzer_data.json` はこのファイルのコピー。
4. 原作の動作確認には DOSBox-X（PC-98 モード）を使う。設定は `analysis/dosbox-pc98.conf`。

## 原作との違い（Step 1）

原作から意図的に変えた点（操作、表示、メッセージ、演出のタイミングなど）は [changes.md](changes.md) にまとめている。主なものは次のとおり。

- 60fps で動かすため、速度・タイマー・旋回量などの定数をすべて換算している
- 操作は ↑↓←→ で移動、Z / X で砲塔旋回。Shift トグル、バトルゾーン / ステラー7 操作モード、一時停止メニューは廃止した
- ベクタースキャン風の描画とストロークフォント。画面中央のメッセージと砲弾は白で表示する
- 一部のメッセージの英語を見直した（`PREPARE FOR SKYHOOK` など）
