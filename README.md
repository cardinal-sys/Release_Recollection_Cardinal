◆══════════════════════════════════════◆

# << RELEASE RECOLLECTION >>

*記憶解放 — ZMK Firmware System Interface*

◆══════════════════════════════════════◆

> **[ SYSTEM ANNOUNCEMENT ]**
> 記憶は消えない。剣技は身体に刻まれている。
> トラックボールが軌跡を描いた瞬間、封じられた技が解放される。
> ── System Call, Enhance Armament. Release Recollection.

══════════════════════════════════════════════

## ◆ KEYMAP DISPLAY ── キーマップ図

> [ CARDINAL ] Push のたびに自動更新されます（`.github/workflows/draw-keymap.yml`）

![keymap](keymap.svg)

══════════════════════════════════════════════

## ◆ CARDINAL EDITOR ── 記憶書換術式

*管理者権限を以て神器の記憶を直接書き換える Web 術式。ブラウザ上で `keymap.yaml` のキーを視覚編集し、`config/` 以下の DTS / YAML / overlay / conf を全域編纂し、〈Sealing〉により GitHub へ一括封印（コミット）する。*

> **[ CARDINAL ]** 〈Cardinal Editor〉は静的サイトとして `editor/` 配下に構築されている。GitHub API + Tree API を直接叩いて複数ファイルを 1 コミットで送信する設計。

### ◆ 〈Live Sync Conduit〉── 直接接続術式（Phase 2 / PoC）

`editor/live.html` で **公式 ZMK Studio と同じ Web Bluetooth プロトコル**による直接接続を実現する PoC。`@zmkfirmware/zmk-studio-ts-client@0.0.18` を **esm.sh 経由でビルド不要に組み込み**、Service UUID `00000000-0196-6107-c967-c5cfb1c2482a` の GATT サービスへ接続する。

| 段階 | 状態 |
|---|---|
| Step 1: ZMK Studio 有効化（`CONFIG_ZMK_STUDIO=y`） | ✅ |
| Step 2: PoC（Web Bluetooth 接続 + Transport 確立） | ✅ |
| Step 3: RPC キーマップ取得・書換 + Visual Editor 同期 | ✅ |

> **[ SYSTEM ]** Live Sync Conduit を使うには Elucidator (central) に ZMK Studio 有効化版ファームウェアが書き込まれている必要がある。Chrome / Edge など Web Bluetooth API 対応ブラウザ必須。

### ◆ 起動方法 ── Invocation

#### 〈オンライン〉GitHub Pages（推奨）

`.github/workflows/deploy-editor.yml` により main ブランチの `editor/` が
自動的に GitHub Pages へデプロイされる。HTTPS なので Web Bluetooth API が
最も安定する。

| 入口 | URL |
|---|---|
| Cardinal Editor (git 編纂) | `https://cardinal-sys.github.io/Release_Recollection_Cardinal/index.html` |
| Live Sync Conduit (実機接続) | `https://cardinal-sys.github.io/Release_Recollection_Cardinal/live.html` |

> **[ SYSTEM ]** 初回利用時は GitHub の Settings → Pages で Source を
> "GitHub Actions" に設定する必要がある。

#### 〈オフライン〉launchd 常駐（macOS）

ローカルマシンに Cardinal Editor サーバを常駐させる：

```bash
# 常駐化
bash scripts/install_launchd.sh

# 解除
bash scripts/uninstall_launchd.sh
```

常駐後、`http://localhost:3001` でいつでも利用可能。
ログは `~/Library/Logs/cardinal-editor/server.log`。

#### 〈ワンショット〉手動起動

```bash
python3 scripts/cardinal_editor_server.py
# または
python3 -m http.server 3001 --directory editor
```

### ◆ 認証関門 ── Authentication Gate

GitHub Personal Access Token（`repo` スコープ必須）をブラウザに入力。トークンは localStorage にのみ保存され、GitHub API の Bearer 認証に使用される。

### ◆ 編纂対象 ── Editable Modules

| 領域 | ファイル |
|---|---|
| キーマップ描画 | `keymap.yaml` `keymap_drawer.yaml` |
| 神器エントリ | `config/Cardinal.keymap` |
| コンボ術式 | `config/keymap/10_combos.dtsi` |
| マクロ術式 | `config/keymap/20_macros.dtsi` |
| Enhance Armament | `config/keymap/30_*` `31_*` `35_*` |
| 剣技（ジェスチャー） | `config/keymap/40_*` 〜 `47_*` |
| 階層（レイヤー） | `config/keymap/layers/*.dtsi` |
| Shield 設定 | `config/boards/shields/Cardinal/*` |
| west.yml | `config/west.yml` |

### ◆ 編纂モード ── Edit Modes

- **Code Editor** — CodeMirror による DTS / YAML 構文ハイライト + 括弧マッチング + Active Line Highlight
- **Visual Editor**（`keymap.yaml` 限定）— `config/Cardinal.json` のレイアウト座標から **左右分割の物理キーボード配置を再現**。親指列の回転（`r:`）も `transform: rotate()` で忠実に表現。レイヤー切替タブ + キーのクリック編纂で `t:` `h:` を直接書換
- **Quick Pick**（神器選択候補）— レイヤー / 修飾キー / 文字 / 数字 / F1-F24 / 矢印 / 特殊キー / 記号 / ZMK behavior / **剣技 (Sword Skills)** / 使用中の値 の 11 カテゴリから値を選択可能。剣技カテゴリには 8 神器 × 4 方向 = 32 種の `&gE_*` 〜 `&gW_*` 全 mod-morph behavior が含まれる。Tap/Hold いずれにも適用ターゲットを切替可能。`<datalist>` でオートコンプリートも併設
- **Modifier Toggles**（修飾キー独立選択）— `Sft` / `Ctl` / `Alt` / `Gui` をチップ式チェックボックスで個別トグル。選択状態は対象フィールド（Tap / Hold）の値に **`Sft+Ctl+TAB` 形式で自動結合**される。既存値の修飾キープレフィックスもパースして UI に反映、双方向同期

### ◆ 封印術式 ── Sealing Protocol

複数ファイル変更を 1 コミットで送信する Tree API 連鎖：

1. ブランチ ref → base commit → base tree を取得
2. 変更ファイルごとに Blob 生成
3. 新規 Tree を作成（base_tree からの差分）
4. 新規 Commit を作成（parent = base commit）
5. ブランチ ref を新 Commit へ更新

> **[ SYSTEM ]** 〈Sealing〉は確認ダイアログを経由する。誤封印を防ぐカーディナル安全装置。

══════════════════════════════════════════════

## ◆ SYNTHESIS REGISTRY ── レイヤー構成

*カーディナルシステムにより展開されたシンセシス一覧。アクティブなシンセシスは STATUS CRYSTAL が示す。*

| SYNTHESIS | NAME | DESCRIPTION |
|---|---|---|
| [ Synthesis 00 ] | default | 通常入力 |
| [ Synthesis 01 ] | FUNCTION | ファンクションキー・カーソル |
| [ Synthesis 02 ] | SIGN | 記号入力（括弧・引用符・各種記号）|
| [ Synthesis 03 ] | NUM | 右手テンキー / 左手は編集ショートカット（⌘A/X/C/V/Z/Y, ^⌥V, ⌘↑3, ⌘↑4, END）|
| [ Synthesis 04 ] | MOUSE | マウス操作 |
| [ Synthesis 05 ] | SCROLL | スクロール |
| [ Synthesis 06 ] | Bluetooth | BT接続切替・bootloader |
| [ Synthesis 07 ] | GESTURE_E | ジェスチャー（E キー長押し）|
| [ Synthesis 08 ] | GESTURE_R | ジェスチャー（R キー長押し）|
| [ Synthesis 09 ] | GESTURE_S | ジェスチャー（S キー長押し）|
| [ Synthesis 10 ] | GESTURE_B | ジェスチャー（B キー長押し）|
| [ Synthesis 11 ] | GESTURE_T | ジェスチャー（T キー長押し）|
| [ Synthesis 12 ] | GESTURE_A | ジェスチャー（A キー長押し）|
| [ Synthesis 13 ] | GESTURE_D | ジェスチャー（D キー長押し）|
| [ Synthesis 14 ] | GESTURE_W | ジェスチャー（W キー長押し）|
| [ Synthesis 15 ] | SNIPE | スマートスネイプ（Tab ホールド or L2+L3 同時ホールドで起動。デフォルトと同一バインド、CPI 自動低減。クリック・キー入力で自動解除。**K ホールド中はトラックボールがスクロールホイールに変換される**）|
| [ Synthesis 16 ] | NUM_SMART | スマート数字入力（数字キーで自動維持） |

══════════════════════════════════════════════

## ◆ ENHANCE ARMAMENT ── 武装完全支配術

*神器に宿る記憶を辿り、武装の挙動と形態を支配する下位術式。〈Release Recollection〉が神器の真名そのものを解き放つ最上位術式であるのに対し、〈Enhance Armament〉はその挙動を細部まで支配する基盤術式群を司る。*

> **[ CARDINAL ]** 武装制御系 behavior の責務分割。`config/keymap/` 以下に術式階位ごと分離されている。

### ◆ 術式階位 ── Arts Hierarchy

| 階位 | 術式名 | 役割 |
|---|---|---|
| 上位 | **Release Recollection**（記憶解放術）| 神器の真名 ─ keymap entry point。全シンセシスを統括する最上位術式 |
| 下位 | **Enhance Armament**（武装完全支配術）| 武装の挙動制御 ─ 基礎behavior／階層behavior／拡張behavior の三系統で構成 |

### ◆ 術式構成ファイル ── Sacred Modules

| ファイル | 階層 | 担う術式 |
|---|---|---|
| `config/keymap/30_enhance_armament_base.dtsi` | 基礎術式 | hold-tap / sensor-rotate / sticky-key / tri-state（神器の根源挙動） |
| `config/keymap/31_enhance_armament_layers.dtsi` | 階層術式 | レイヤー制御behavior / auto-layer（神器の階層遷移） |
| `config/keymap/35_enhance_armament.dtsi` | 拡張術式 | 拡張behaviorの依代。将来の昇華に備えた予約領域 |

> **[ SYSTEM ]** 拡張術式ファイル `35_enhance_armament.dtsi` は現時点で空。新規導入する武器制御術式はこの依代に記される。

══════════════════════════════════════════════

## ◆ KEYSTROKE MECHANICS ── 操作感チューニング

*〈Enhance Armament〉基礎術式の調律。フラクトライトの応答特性を制御する hold-tap behavior。誤入力を防ぎながら意図した長押しを正確に認識する。*

### Hold-Tap Behavior Matrix

*各 behavior の設定は、双剣運用時の誤入力抑制と素早い反応のバランスを取っている。*

| Behavior | flavor | tapping-term-ms | quick-tap-ms | require-prior-idle-ms | hold-trigger-key-positions | 役割 |
|---|---|---|---|---|---|---|
| `gesture_mo_kp` | tap-preferred | 210 | 150 | 450 | — | ジェスチャーレイヤー（E,R,S,D,W等の長押し） |

──────────────────────────────────────────────

## ◆ SWORD SKILLS ── ジェスチャーマッピング表

*剣技は身体の記憶に刻まれている。対応キーを**長押ししながらセンサーを動かした瞬間**、技が解放される。*
*上下左右 4 方向を認識。Shift 同時押しで上位技へと昇華する。*

──────────────────────────────────────────────

### ◆ SWORD SKILL : SHARP NAIL  [ KEY : E ] ── GESTURE_E（E キー長押し）― 編集剣技

*素早い連続斬撃。コピー・カット・ペーストを一息に刻み込む。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Cmd+C` コピー | `Cmd+X` カット |
| ↓ 下 | `Cmd+V` ペースト | `Cmd+Shift+V` フォーマットなしペースト |
| ← 左 | `Cmd+Z` アンドゥ | `Cmd+P` |
| → 右 | `Cmd+Shift+Z` リドゥ | `Cmd+Return` |

──────────────────────────────────────────────

### ◆ SWORD SKILL : VORPAL STRIKE  [ KEY : R ] ── GESTURE_R（R キー長押し）― 選択剣技

*渾身の一撃でテキストを貫く。精密な範囲指定を一刀両断する。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Cmd+A` 全選択 | `Cmd+Shift+↑` |
| ↓ 下 | `Cmd+X` カット | `Cmd+Shift+↓` |
| ← 左 | `Alt+Shift+←` 単語選択（左） | `Cmd+Shift+←` 行頭まで選択 |
| → 右 | `Alt+Shift+→` 単語選択（右） | `Cmd+Shift+→` 行末まで選択 |

──────────────────────────────────────────────

### ◆ SWORD SKILL : THE ECLIPSE  [ KEY : S ] ── GESTURE_S（S キー長押し）― 捕捉剣技

*全てを覆い封じる最終奥義。画面そのものを闇に刻み込む。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Cmd+Shift+3` 全画面スクショ（ファイル保存） | `Ctrl+Cmd+Shift+3` 全画面（クリップボード） |
| ↓ 下 | `Escape` | `Escape` |
| ← 左 | `Cmd+Shift+4` 範囲選択スクショ | `Ctrl+Cmd+Shift+4` 範囲選択（クリップボード） |
| → 右 | `Cmd+Shift+5` スクショメニュー | `Cmd+Shift+5` |

──────────────────────────────────────────────

### ◆ SWORD SKILL : HOWLING OCTAVE  [ KEY : B ] ── GESTURE_B（B キー長押し）― 音響剣技

*8連の咆哮が空間を震わせる。輝度と音量を意のままに操る。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | 輝度上げる | `F13` |
| ↓ 下 | 輝度下げる | ミュート |
| ← 左 | 音量下げる | `F19` |
| → 右 | 音量上げる | `F18` |

──────────────────────────────────────────────

### ◆ SWORD SKILL : SONIC LEAP  [ KEY : T ] ── GESTURE_T（T キー長押し）― 航路剣技

*音速で次の場所へ跳躍する。タブという扉を瞬時に開閉する。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Cmd+T` 新規タブ | `Cmd+R` リロード |
| ↓ 下 | `Cmd+W` タブを閉じる | `Cmd+F` 検索 |
| ← 左 | `Ctrl+Shift+Tab` 前のタブ | `Cmd+-` ズームアウト |
| → 右 | `Ctrl+Tab` 次のタブ | `Cmd++` ズームイン |

──────────────────────────────────────────────

### ◆ SWORD SKILL : VERTICAL SQUARE  [ KEY : A ] ── GESTURE_A（A キー長押し）― 探索剣技

*四方を刻む連続剣技。アプリの格子を縦横に切り裂き、目標へ飛ぶ。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Ctrl+B` | `Ctrl+Alt+Cmd+1` |
| ↓ 下 | `Cmd+Space` Spotlight | `Ctrl+Alt+Cmd+4` |
| ← 左 | `Cmd+Shift+Tab` アプリ切替（前） | `Ctrl+Alt+Cmd+3` |
| → 右 | `Cmd+Tab` アプリ切替（次） | `Ctrl+Alt+Cmd+2` |

──────────────────────────────────────────────

### ◆ SWORD SKILL : STARBURST STREAM  [ KEY : D ] ── GESTURE_D（D キー長押し）― 空間剣技

*16連の星屑が全方位を薙ぎ払う。Mission Control で全シンセシスを一望する。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `Ctrl+↑` Mission Control | `F12` |
| ↓ 下 | `Cmd+H` ウィンドウを隠す | `Ctrl+↓` |
| ← 左 | `F14` | `F11` |
| → 右 | `F15` | `F20` |

──────────────────────────────────────────────

### ◆ SWORD SKILL : HORIZONTAL  [ KEY : W ] ── GESTURE_W（W キー長押し）― 踏破剣技

*水平に薙ぐ一閃。左右に刻まれた履歴の軌跡を自在に辿る。*

| 方向 | 通常 | Shift 同時押し |
|---|---|---|
| ↑ 上 | `F3` ウィンドウを最大化　| `F17` |
| ↓ 下 | `Cmd+M` ウィンドウを最小化 | `F11` |
| ← 左 | `Cmd+[` ブラウザ戻る | `Cmd+Q` アプリ終了 |
| → 右 | `Cmd+]` ブラウザ進む | `Cmd+W` タブ/ウィンドウを閉じる |

══════════════════════════════════════════════

## ◆ MOVEMENT PARAMETERS ── トラックボール → キー変換（アロープロファイル）

*特定のシンセシスでは、トラックボールの動きがキー入力へと変換される。剣技とは独立した力で、**動かし続ける限り連続入力**される。*

### ◆ PRIMARY FORMATION ── 通常プロファイル（arrows-profiles）

| SYNTHESIS | 上 | 下 | 左 | 右 | one_shot | 備考 |
|---|---|---|---|---|---|---|
| 2 SIGN | 選択↑ | 選択↓ | 選択← | 選択→ | なし | 自動リピートなし |
| 3 NUM | `↑` | `↓` | `←` | `→` | なし | 加速あり |
| 6 Bluetooth | `強制終了(Cmd+Opt+Esc)` | `画面ロック(Ctrl+Cmd+Q)` | `LANG2(英数)` | `LANG1(かな)` | あり | 斜め無効・余り有効 |

### ◆ ALT FORMATION ── Shift 同時押し or arrows_alt 起動時（arrows-alt-profiles）

| SYNTHESIS | 上 | 下 | 左 | 右 | one_shot |
|---|---|---|---|---|---|
| 15 SNIPE | `SCROLL_UP` | `SCROLL_DOWN` | `SCROLL_LEFT` | `SCROLL_RIGHT` | なし |
| 2 SIGN | `Cmd+A` | `Cmd+V` | `Cmd+X` | `Cmd+C` | あり |
| 3 NUM | `Undo` | `Redo` | `BS` | `Del` | あり |
| 6 Bluetooth | 再生/停止(`C_PP`) | 停止(`C_STOP`) | 前のトラック(`C_PREV`) | 次のトラック(`C_NEXT`) | なし |

> **[ SYSTEM ]** L15 はキーバインドではなく `&ht_arrows_alt 15 K`（K ホールド）で起動。ドライバ拡張コード `2000-2003` が `input_report_rel(REL_WHEEL/REL_HWHEEL)` を直接発行するためホスト側はマウスホイールとして認識する。

> **[ SYSTEM ]** **one_shot** — 有効時、センサーの動きに対してキーが 1 度だけ送出される。
> 押しっぱなし状態にはならない。連続入力が不要な操作に適用される。

### ◆ ACCELERATION SYSTEM ── 加速設定（Synthesis 03）

- 閾値を超えると最大 1/4 速度まで加速
- 初回入力から 250ms 後に連続入力開始、100ms 間隔でリピート

══════════════════════════════════════════════

## ◆ STATUS CRYSTAL REGISTRY ── LED カラー（シンセシスインジケーター）

*アクティブなシンセシスに応じてクリスタルの発光色が変化する。現在位置をフラクトライトに知らせるインジケーター。*

| SYNTHESIS | COLOR |
|---|---|
| 0 default | 0 |
| 1 FUNCTION | 1 |
| 2 SIGN | 2 |
| 3 NUM | 3 |
| 4 MOUSE | 4 |
| 5 SCROLL | 5 |
| 6 Bluetooth | 6 |
| 7 GESTURE_E | 3 |
| 8 GESTURE_R | 4 |
| 9 GESTURE_S | 5 |
| 10 GESTURE_B | 0 |
| 11 GESTURE_T | 6 |
| 12 GESTURE_A | 7 |
| 13 GESTURE_D | 1 |
| 14 GESTURE_W | 2 |
| 15 SNIPE | 7 |
| 16 NUM_SMART | 3 |

══════════════════════════════════════════════

## ◆ BATTERY SIGIL ── 残量インジケーター設定（zmk-rgbled-widget）

*クリスタルは己の生命だけを語る。連れの声は代弁しない。*

| 設定 | 値 | 効果 |
|---|---|---|
| RGBLED_WIDGET_BATTERY_SHOW | SELF（既定） | 起動時、自分（右手 Elucidator）の残量のみ1回点滅。左手（Dark Repulser）の残量は表示しない |
| RGBLED_WIDGET_BATTERY_LEVEL_HIGH | 50% | これ以上で緑 |
| RGBLED_WIDGET_BATTERY_LEVEL_LOW | 20% | これ未満〜HIGH未満で黄 |
| RGBLED_WIDGET_BATTERY_LEVEL_CRITICAL | 10% | これ以下で赤（Critical） |
| RGBLED_WIDGET_INTERVAL_MS | 250ms | 点滅間の最小待機時間 |

> **[ SYSTEM ]** かつて `CONFIG_RGBLED_WIDGET_BATTERY_SHOW_PERIPHERALS=y`（自分＋左手の残量を続けて2回点滅）を有効化していたが、起動直後の split BLE 再接続が間に合わないと左手側の残量取得が `0`（未確定）扱いとなり、実残量とは無関係な「missing」色（既定マゼンタ）が混ざって点滅する不具合が判明。原型 Cygnus-S-Lkeymouse には該当設定自体が存在せず既定の SELF（自分のみ）表示のままだったため、同じ挙動へ撤去した（2026-09-13, SYSTEM LOG参照）。

══════════════════════════════════════════════

## ◆ EQUIPPED MODULES ── 依存モジュール

*このシステムを支える仲間たち。一つでも欠ければ、剣技は発動しない。*

| MODULE | REPOSITORY | DESCRIPTION |
|---|---|---|
| zmk | zmkfirmware/zmk | ZMK 本体 |
| zmk-pmw3610-driver | cardinal-sys/zmk-pmw3610-driver | PMW3610 トラックボールドライバー |
| zmk-listeners | cardinal-sys/zmk-listeners | レイヤーリスナー |
| zmk-mouse-gesture | cardinal-sys/zmk-mouse-gesture | マウスジェスチャー認識 |
| zmk-scroll-snap | cardinal-sys/zmk-scroll-snap | スクロール軸スナップ（X/Y軸整列）。2026-12-13 から未使用（`scroller` から外した） |
| zmk-rgbled-widget | cardinal-sys/zmk-rgbled-widget | RGB LED インジケーター |
| zmk-pointing-acceleration-alpha | cardinal-sys/zmk-pointing-acceleration-alpha | ポインタ加速度 |
| zmk-behavior-insomnia | cardinal-sys/zmk-behavior-insomnia | BLE 接続中スリープ防止 |
| zmk-tri-state | cardinal-sys/zmk-tri-state | アプリ切替スワッパー |
| zmk-auto-layer | cardinal-sys/zmk-auto-layer | Smart Num（数字入力で自動レイヤー維持） |
| zmk-helpers | cardinal-sys/zmk-helpers | キーマップ記述ヘルパーマクロ |

> **[ CARDINAL ]** 8神器の依存モジュールは全て `cardinal-sys` 配下へ自前管理フォーク済み（〈Self-Governance Oath〉2026-09-18）。上流（ssbb / kot149 / caksoylar / nuovotaka / badjeff / urob）への参照は断ち切り、以後の更新は自らの意思で刻む。`revision` は各モジュールの動作確認済みコミットで固定のまま維持。

══════════════════════════════════════════════

## ◆ CHARACTER PARAMETERS ── 設定値サマリー

*フラクトライトの稼働を支える各種パラメータ。数値一つが安定と崩壊を分ける。*

### NERVE LINK STABILITY ── BLE・接続安定性

*STL とホストを繋ぐ生命線。接続が切れれば、フラクトライトは消滅する。*

| 設定 | 値 | 対象 | 効果 |
|---|---|---|---|
| Experimental Conn | R・L両側で無効 | ― | `CONFIG_ZMK_BLE_EXPERIMENTAL_CONN` は 2026-05-31 に撤去済み。なお ZMK 上流での唯一の効果は 2M PHY の既定無効化 (`app/Kconfig`: `config BT_CTLR_PHY_2M / default n if ZMK_BLE_EXPERIMENTAL_CONN`) であり、`CONFIG_BT_CTLR_PHY_2M`（下記）はいずれにせよ既定でyのため、撤去の前後で実際のビルド結果は不変だった |
| NFCT_PINS_AS_GPIOS | 有効 | R・L両側 | NFC無線とBLEの干渉防止（安定版2つともあり） |
| BT_CTLR_PHY_2M / BT_AUTO_PHY_UPDATE | 未設定（Zephyr既定のyのまま） | R・L両側 | 〈Redundant Sigil Cleanup〉（2026-09-14）。原型が使う古いZephyr `v3.5.0+zmk-fixes` でも `BT_CTLR_PHY_2M` の既定は同じく y と実機ソースで確認済み ―― 明示指定は原型との差分ではなく実効果ゼロと判明したため、可読性目的でコメントアウトのみ実施（容量・挙動は完全に不変）。2台目以降ペアリング不調の原因調査では対象外と結論 |
| BT_GAP_AUTO_UPDATE_CONN_PARAMS | 未設定（Zephyr既定の有効のまま） | R・L両側 | 接続後に自動パラメータ再交渉。既定が既に有効のため明示指定を撤去（無変化） |
| BT_CONN_PARAM_UPDATE_TIMEOUT | 未設定（Zephyr既定5000ms） | R・L両側 | 〈Conn Param Timeout Sigil Removal〉（2026-09-14）。従来1000ms（接続から1秒後にパラメータ更新要求）はBluetooth Core仕様「Peripheralは接続確立後5秒間は接続パラメータ更新手続きを行うべきではない」に違反。出典元のZMK本家Issue #3381（sub-7.5ms低遅延スプリットリンク向けレシピ）は投稿者自身が「Bluetoothスペック非準拠、Zephyrデバイス間のみで機能する」と明記しており、ホスト向け接続への転用は不適切だった疑い。新規ペアリング（2台目以降）不調の切り分けのため既定5秒へ委ねる |
| BT_CTLR_DATA_LENGTH_MAX / BT_BUF_ACL_RX・TX_SIZE | 未設定（Zephyr既定27） | R・L両側 | 〈Data Length Sigil Removal〉（2026-09-14）。従来251はZephyr本家Issue #38782で「Windows/タブレット/非SnapdragonスマホでBT_HCI_ERR_CONN_TIMEOUTを伴うペアリング失敗を招く既知の互換性問題」と判明した値とほぼ同一。原型Cygnus-S-Lkeymouseにも存在せず既定へ委ねる |
| BT_PERIPHERAL_PREF_TIMEOUT | 未設定（Zephyr既定） | R・L両側 | ホスト向け supervision timeout。従来 1000（10秒、Apple上限6秒を超過）だったが、〈Timeout Sigil Removal〉（2026-09-11）で設定ごと撤去し既定値へ委ねた。「両方動いていた」原型 Cygnus-S-Lkeymouse にはこの設定自体が存在せず、撤去により iPadOS 2個目以降のプロファイル接続不安定が実機で解消（Mac側も無影響）確認済み |
| BT_PERIPHERAL_PREF_LATENCY（ホスト接続） | 未設定（Zephyr既定30、R・L両側） | R側（Central、ホスト接続）／L側（split link） | ホストとの接続でデータ無しの接続イベントを何回スキップしてよいか。従来 0（毎接続イベント必須応答）だったが、〈Idle Tax Removal〉（2026-09-12）で設定ごと撤去し既定30へ委ねた。0だとホストのBLEスタックがアイドル時も休めず常時稼働し、PC側が他処理で混み合うとキー入力・トラックボール移動が両方遅延する症状の主要容疑だったが、撤去により実機で解消確認済み（アイドルからの復帰時の初動遅延等の新たな副作用も無し）。原型 Cygnus-S-Lkeymouse にはこの設定自体が存在せず既定30のまま。**当時のSYSTEM LOGはL側も同時撤去済みと記録していたが、実際にはL側に0が残置されたままだった非対称を2026-09-16〈Idle Tax Removal · Bilateral Sync〉で是正**（L側はsplit link向けの設定でホスト接続とは無関係だが、「左右完全一致」の方針に合わせ撤去）。左右分割リンク側の `ZMK_SPLIT_BLE_PREF_LATENCY`（Split BLE Latency 行、下記）とは別物で変更していない |
| TX Power | L: +8dBm ／ R: 0dBm（既定） | R・L両側 | R側は〈Peak Current Ward〉で撤去。2026-12-15 に一度再有効化したが同日撤回 |
| Split BLE Latency | 0 | R側（Central） | デフォルト 30 から 0 へ変更（Left 側キー入力の遅延パケット許容をゼロに） |
| Split BLE Timeout | 1000 | R・L両側 | スプリット接続タイムアウト（両側共通） |
| BT Max Conn | 6 | R・L両側 | 5プロファイル + 1スプリット接続（ZMK upstream の split central 既定値） |
| BT Max Paired | 6 | R・L両側 | `ZMK_BLE_PROFILE_COUNT = BT_MAX_PAIRED - PERIPHERALS = 6 - 1 = 5` で profile 0..4 全 5 枠を有効化 |
| BT_PERIPHERAL_PREF_MIN_INT | 6 (7.5ms) | R・L両側 | 接続インターバル下限 (Win/Android 最速側で 7.5ms 交渉) |
| BT_PERIPHERAL_PREF_MAX_INT | 12 (15ms) | R・L両側 | 接続インターバル上限 (Apple HID 互換上限。`MIN_INT=6` との範囲指定で macOS/iPadOS/iOS から最低 15ms を引き出す。L側もR側と同期) |
| Insomnia pingInterval | **実験的に無効化**（従来3秒、R・L両側） | R・L両側 | 〈Wakeful Vigil Suspension〉（2026-09-13）。バッテリー%変動疑惑への切り分けのためコメントアウト。無効化により端末が実際にIDLE化するようになり、`battery.c`のバッテリー再測定タイマーがIDLE中は停止する既定挙動に戻る。BLE切断が再発したら復帰 |
| ZMK_SLEEP（Deep Sleep） | **無効化**（従来有効、R・L両側） | R・L両側 | 〈Deep Sleep Sigil Removal〉（2026-09-14）。ZMK本家Issue #3195「Central side does not wake from sleep when ZMK Studio is enabled (Zephyr 4.1)」の既知バグ条件（`CONFIG_ZMK_STUDIO=y`+`CONFIG_ZMK_SLEEP=y`、本構成が固定するZephyrはちょうど4.1.0）に一致していたため撤去。原型Cygnus-S-Lkeymouseも`CONFIG_ZMK_SLEEP`自体を設定せず既定（Deep Sleep無効）のまま。Studioの利便性を維持しつつ既知バグを回避、長時間放置時の追加省電力（Deep Sleep分）は失うがIDLE（5分、軽量スリープ）は維持 |

### MOTION SENSOR CONFIG ── トラックボールセンサー（Elucidator.conf）

*センサーの挙動を制御するパラメータ。省電力モードへの移行速度を調整する。*

| 設定 | 値 | 効果 |
|---|---|---|
| PMW3610 REST移行時間 | 3000ms | RUN モード維持を延長し、短時間アイドル復帰の遅延を抑制 |
| PMW3610 REST1 サンプル間隔 | 10ms | REST 中のサンプリング間隔を半減し、復帰時の応答を改善 |
| PMW3610 ポーリングレート | 125Hz (POLLING_RATE_125) | 起動遅延を削除しポーリングレート固定モードに変更。**センサー側は据え置き**（250Hz 化は電流・SPI 倍増のため無線機では選ばない） |
| PMW3610 2サンプル蓄積 | `no-sample-accumulation`（無効化） | 〈Accumulation Gate〉。蓄積は `POLLING_RATE_250` 前提で書かれた処理で、125Hz と併用するとレポートが 62.5Hz (16ms) まで二重に半減し 60Hz ディスプレイ (16.67ms) とうなる。停止するとレポート周期のみ 8ms へ戻る（センサー電流は不変、増えるのは HID 通知頻度だけ） |
| PMW3610 force-awake | **再有効化**（2026-09-13〜09-16は無効化） | 〈Wakeful Vigil Suspension〉（2026-09-13）でバッテリー%変動切り分けのため無効化していたが、〈Silent Vigil Recall〉（2026-09-16）でBLE再接続直後にトラックボールのみ無反応になる症状の切り分け実験として再有効化。センサーを常時RUNモード（高消費電流）に固定し、REST復帰待ちが要因である可能性を一変数で検証中。実機シリアルログが採取できないため原因の確定はできておらず、効果がなければ再度無効化に戻す想定 |
| PMW3610 4ms モード | **無効**（削除済み） | BLE 7.5ms インターバルとのミスマッチによるポインタジャンプを防止 |
| PMW3610 IIR フィルタ | `iir-filter-alpha = <1024>`（α=1.0 = 無効） | 〈Filter Bypass〉。既定 614 (α≈0.6) は整数切り捨てで低速域のカウントを落とし、`filtered_x/y` が init 以外でリセットされないため停止後の再始動に残響が混じる。カクツキ切り分けの単一変数実験として恒等写像化 |
| PMW3610 CPI | 1400 | 通常カーソル CPI（2200 → 1000 → 1400。センサーは 200 刻み。〈Cursor Pace〉）。〈Native Feel Tuning〉）。`pointer_accel` は CUSTOM・弱い加速（sensitivity 1000 / max-factor 1800 / curve-type 1 / sensor-dpi 800）。macOS の「ポインタの加速」はオフにしてファーム側に一本化（〈Firmware Accel〉）。SNIPE 中はドライバが自動低減 |
| PMW3610 cpi-layers | `<4 1600>` | L4 MOUSE アクティブ時はセンサー CPI を 1600 に動的切替（〈Resolution Shift〉) |
| arrows-alt L15 tick | 80ms | K ホールドスクロールの精密度。値が大きいほど 1 ノッチが大きい動きを要求 |
| L5 SCROLL スケーラー | `1/1`（1x = 等速） | `zip_xy_to_scroll_mapper` 後段の `zip_snipe_scroll_scaler 1 1`。〈Cursor Pace〉で CPI を 1400 へ上げたため、スクロールの実効速度を維持する目的で 1.5 倍（`3 2`）から等速へ戻した（1000×1.5 ≒ 1400×1）。〈Scroll Tempo〉で CPI 1000 に合わせ等速から 1.5 倍へ（カーソルは良好だがスクロールだけもたつくため。整数で拡大するので小さな動きは切り捨てられない）。〈Native Feel Tuning〉で半速（`1 2`）を試したが、スケーラーは余りを持ち越さず整数除算のため小さな動きが 0 に切り捨てられ反応が悪化、等速へ戻した（速さは CPI 側で下げる）。慣性 `zip_scroll_inertia` は定義のみで L5 の処理列に入っておらず現状は未使用（値は据え置き） |

### ROTARY SIGIL ── EC11 ロータリーエンコーダー（Dark_Repulser / Cardinal.dtsi）

*漆黒の反逆者の柄に宿る回転の印。一刻みが一拍と同調してこそ、術式は正しく廻る。*

| 設定 | 値 | 効果 |
|---|---|---|
| EC11 steps | 12 | 1 回転あたりの quadrature パルス数。素体 Cygnus `a6429bb` 準拠で一度 48 へ再調律した（`848fb57`）が、`dca3d40` で 12 へ意図的に据え置き。実機で無線動作を確認できている唯一の基準点 #227 との差を「エンコーダ設定のみ」に絞るための保留（`423a992`/`3e3fd32` の SYSTEM LOG 参照）であり、事故的な戻しではない |
| triggers-per-rotation | 10 | 1 回転あたりのキーマップトリガー数。同時に 24 へ再調律したが同じ理由で 10 へ据え置き。旧 12/10 は 1 トリガー = 1.2 パルスの端数比だが、上流ピン留め検証が完了し次第 48/24 への再昇華を再検討する |

### THREAD STACK ── スレッドスタック（クラッシュ対策）

*システムの安定を支える根幹。スタックが尽きればフラクトライトは瞬く間に崩壊する。*

| 設定 | 値 | 対象 | 備考 |
|---|---|---|---|
| EC11スレッド | 4096 bytes | Dark_Repulser | |

══════════════════════════════════════════════

## ◆ INITIALIZATION PROTOCOL ── ビルド

*STL 起動。カーディナルシステムが世界を再生成する。*

> **[ CARDINAL ]** GitHub Actions により自動ビルド（`.github/workflows/build.yml`）。
> Push を契機に自動実行される。Artifacts から `.uf2` ファイルをダウンロードし、デバイスへ書き込むことで起動が完了する。

### ◆ 号機別識別 ── Fleet Designation

*同じ〈Cardinal〉の器を三つ、同じMacに侍らせるための銘。左手（Dark Repulser・peripheral）はホストと直接ペアリングしないためMacのBluetooth一覧には単独で現れず、全号機で共通のまま据え置いている。右手（central・ホストと直接ペアリングする側）のみ号機ごとに真名を変え、ペアリング画面での識別を可能にした。*

| 号機 | 右手（central・Mac表示名） | 左手（peripheral） | artifact-name |
|---|---|---|---|
| 1号機（原初） | Elucidator | Dark Repulser | `Elucidator`（既定） |
| 2号機 | Night Sky Sword | Dark Repulser（1号機と共通） | `Elucidator_NightSkySword` |
| 3号機 | Excalibur | Dark Repulser（1号機と共通） | `Elucidator_Excalibur` |

> **[ SYSTEM ]** `build.yaml` の `cmake-args` で `CONFIG_ZMK_KEYBOARD_NAME` を号機ごとに上書きしているのみで、キーマップ・挙動は全号機共通。左手側の `.uf2` は3号機とも同一のため、1回のビルド成果物を3台の左手側すべてに書き込んでよい。右手側のみ号機に対応する artifact を選んで書き込むこと。50キー版〈Administrator〉の右手側は本表と重複しない名を別途採番している（現行 `Red Rose Sword` 想定、当該リポジトリ側で管理）。
>
> **[ CARDINAL ]** `CONFIG_ZMK_KEYBOARD_NAME` には **16文字**の上限がある（`zmk/app/src/ble.c` の `BUILD_ASSERT` で強制、超過するとビルド時に `BLE device name is too long` で失敗する）。号機名を追加する際は必ず16文字以内に収めること（`Holy Sword Excalibur` は20文字で超過したため `Excalibur` に短縮した経緯あり）。

══════════════════════════════════════════════

## ◆ SYSTEM LOG ── 更新履歴

*カーディナルシステムの変更軌跡。刻まれた決定と解放された力の記録。*

| DATE | ENTRY |
|---|---|
| 2026-12-20 | 〈Freeze Wards〉（実機で通常動作を確認。固まりへの効果は様子見）— 右手のカーソルとボタンが固まる件の対策候補。① 〈HOG Sentinel〉：BLE 送信キュー（hog_work_q）が 10 秒進まなければ記録して再起動 ② 〈Sensor Heartbeat〉：トラックボールのセンサーを 5 秒ごとに確認し、失われていたら初期化し直す。原因は未特定 |
| 2026-12-15 | 〈Signal Amplification 撤回〉— 同日の再有効化（#11）を取り消し、右手の `CONFIG_BT_CTLR_TX_PWR_PLUS_8` を再びコメントアウト。書き込み後、約40分で右手が固まり無線が切れた（直前の残量表示は 73→67→62→73%、観測は 1 回）。変更前の版に書き戻すと無線は復帰。原因は未確定（送信ピーク電流による電圧沈み込みと、右手の電源スイッチの接触不良が候補）。再挑戦はスイッチの修理後に行う。 |
| 2026-12-15 | 〈Signal Amplification〉— 右手（Elucidator、1〜3号機共通）の `CONFIG_BT_CTLR_TX_PWR_PLUS_8=y` を再有効化。無線時のカーソルが悪いとの報告を受け、macOS でカーソル更新間隔を各 40 秒前後・1 回ずつ計測した（25ms 以上の途切れ: 有効化前の無線 16.7% → 有効化後 4.3%、USB 接続では 1.7%）。**未検証**: 〈Peak Current Ward〉で疑った「右手だけの切断」が再発しないか、電池の減りがどれだけ早まるかは、長時間の使用でまだ確かめていない。再発したら当該行をコメントアウトして切り分ける。 |
| 2026-12-13 | 〈Axis Lock Release / Phantom Remainder Sealing〉— ① L5 SCROLL の軸固定 `zip_scroll_snap` を外した（回し始めの 1 段が次の段まで保留され、ごく低速では出ない作りだった。コード読解による。外すと縦回し中の横流れは出やすくなる）。② `CONFIG_ZMK_POINTING_SMOOTH_SCROLLING` を `y`→`n`（ZMK の余り加算の不具合で、macOS では回すほど速くなる。mona2 の実測で確認）。HID の形が変わるため、書き込み後は Mac の Bluetooth 登録を解除して再ペアリングが必要な場合がある。Cardinal 実機は未検証。 |
| 2026-11-23 | 〈Held Sigil · FUNCTION〉— キーマップ図（`keymap.svg`）の FUNCTION レイヤーだけ、他のレイヤーにある「押し続けるキー」の光る印（held）が無かった。FUNCTION への入口が `td_enter`（タップダンス、長押し=レイヤー1）で、keymap-drawer が入口キーと判定できないため。`keymap_drawer.yaml` で ① `&td_enter` を「ENTER／長押し FUNCTION」と表記、② 位置41（右親指の ENTER）に対応する FUNCTION 側のキーへ held と同じ装飾を CSS で当てた。キーの動作は変えていない（図のみ）。手元の一時環境で描画し、FUNCTION の該当キーが青く光ることを確認。GitHub 上の Draw は main への push 後に動く。キー配置を変えたら CSS の位置番号（41）も見直すこと。 |
| 2026-11-23 | 〈Freeze Sentinel〉— 右手だけが固まり、リセットボタンを押すまで戻らない症状（満充電でも発生、右手のリセットで左も復帰）を受け、moNa2 v2 が採用する `cormoran/zmk-feature-watchdog`（固定コミット `84ad14c`）を左右へ導入。処理スレッドが5秒止まる固まりとハードフォルトを検知し、フラッシュへ記録して自動再起動する。**限界の申告**: 記録の閲覧には改造ZMK（カスタム Studio RPC）が要るため使わず、検知と自動再起動のみ。うちの固定 ZMK で通るかはビルド結果で確認する。無線コントローラだけが止まる型は拾えない可能性がある。実機未検証。効果がなければ両 `.conf` の `CONFIG_ZMK_WATCHDOG=y` と `west.yml` の1項目を外せば戻る。 |
| 2026-10-28 | 〈Firmware Accel〉— 〈Native Feel Tuning〉で加速を切って macOS に任せた結果、ゆっくり動かしたとき・動かし始めにカーソルがぎこちなくなった。macOS の「ポインタの加速」をオフにするとぎこちなさが消えると実機で確認（macOS の低速域の絞りと低 CPI の相互作用と推定）。一方で加速はあるほうが動かしやすいとの要望のため、加速をファーム側に一本化: `max-factor` 1000 → 1800、`curve-type` 0 → 1（緩い曲線）。低速は等倍のまま、素早い動きだけ最大 1.8 倍。スクロールは別経路で影響なし。運用は「macOS の加速オフ＋ファーム加速」。効きすぎるなら `max-factor` を下げる。実機未確認。 |
| 2026-10-28 | 〈Cursor Pace〉— 〈Native Feel Tuning〉(PR #4) で 1000 に下げた通常カーソルの `cpi` を、もう少し速くしたいとの要望で 1000 → 1400 へ（200 刻み）。スクロールは〈Scroll Tempo〉〈Scroll Instant Response〉(PR #5) で実機 OK のため据え置き。L4 の `cpi-layers`(1600) も据え置き。スクロールはカーソルと同じ CPI を使うため、実効速度を保つよう L5 のスケーラーを `3 2` → `1 1` へ（1000×1.5 ≒ 1400×1）。数値は推定の初期値で実機で再調整する前提（戻すときは 1000）。 |
| 2026-10-28 | 〈Scroll Instant Response〉— ボールを回してもスクロールがすぐ反応しないとの報告。`zip_scroll_snap` の既定 `require-n-samples=10` が、動き出し（無操作 200ms 後ごと）から 10 イベント溜まるまでスクロールを全て破棄して軸判定を待つ実装（`input_processor_scroll_snap.c` で確認）で、CPI を下げたことで 10 イベントに達するまでの時間が伸び、初動の遅れとして表面化したと推定。`&zip_scroll_snap` を overlay で上書きし `require-n-samples` を 10 → 3 に短縮。副作用として回し始めの軸判定が粗くなり水平混入が増える可能性がある（出たら 5〜6 へ）。実機未確認。 |
| 2026-10-28 | 〈Scroll Tempo〉— 〈Native Feel Tuning〉(PR #4) 適用後、カーソルは良好だがスクロールだけもたつくとの報告。スクロールはカーソルより CPI 低下の影響を受けやすいと推定し、L5 のスケーラーを `1 1` → `3 2`（1.5 倍）へ。`1 2` は小さな動きが 0 に切り捨てられ反応が悪化済みのため、拡大側（整数倍）で調整。数値は推定の初期値で実機で再調整する前提（戻すときは `1 1`）。 |
| 2026-10-28 | 〈Native Feel Tuning · Mac Native Tempo〉— 移動もスクロールも速すぎるとの報告を受け、Mac 純正（トラックパッド）の使い心地へ寄せる調整。①`PRESET_HIGH_SENS_TRACKBALL` は DT 値を上書きし、`&pointer_accel` の記述が一切効いていなかった（実効 sensitivity 1400・緩い二次カーブ）ため `PRESET_CUSTOM` へ変更し、sensitivity 1000 / max-factor 1000 / curve-type 0 / sensor-dpi 800 の等倍・線形に固定（加速は macOS 側に任せ二重加速を避ける）。②`cpi` 2200 → 1000（センサーは 200 刻み）、L4 の `cpi-layers` 3200 → 1600。③L5 スクロールのスケーラーは `1 2` を試したが反応悪化のため `1 1` のまま（余り非保持の整数除算で小さな動きが 0 になる）、慣性 `zip_scroll_inertia` は処理列に入っておらず未使用のため変更なし。数値は推定の初期値で、実機の感覚で再調整する前提（戻すときは各行を元の値へ）。 |
| 2026-09-23 | 〈Sigil Glyph Restoration〉— ユーザーから SIGN レイヤー（記号レイヤー）の `%` 等が `keymap.svg` の記憶図に映っていないとの指摘を受け調査。原因は `keymap_drawer.yaml` の `raw_binding_map` 全項目に `&` プレフィックスが欠落しており、`keymap-drawer`（v0.21.0、ソース直接確認済み）のマッチング条件（`binding in raw_binding_map` または `binding_parts[0] in raw_binding_map`、いずれも `&` 込みの生文字列と比較）に一度も合致せず**全項目が発動不能のまま放置されていた**と判明（〈Phantom Sigil Pruning II〉2026-05-26 で dead alias を剪定した際も見逃されていた同根の不具合）。実害は二種——① SIGN レイヤーの `&kp LS(NUMBER_5)` 等が既定の `Sft+5` 表記のまま描画され記号そのものが見えない、② `&smart_num` `&mkp MB1` `&mmv` 等のカスタムbehaviorが `&smart_num`/`16` のような生の2段表記に落ちていた。対処として全項目に `&` を付与、かつ SIGN レイヤーで使われる `&kp LS(NUMBER_X)` 系（`%` `!` `#` `$` `&` `{` `}` `~` `"` `?` `(` `)` `|` `+` `*` `<` `>` `_` `:` の19種）を実グリフへの直接マッピングとして新規追加。一方 `gesture_mo_kp`（`&`無しの汎用キー）は削除——これは `zmk,behavior-hold-tap` として既に自動認識されタップ文字＋階層名で正しく描画されており、`&`を付けて「復活」させると全キーが `Mo/Kp` の汎用ラベルに退行するため（`mouse_gesture_kp`/`mouse_gesture_mkp`/`rotate`/`swapper`/`swapper_rev` も同様の理由で、既存の未使用状態のまま温存し変更なし）。修正はローカルに `keymap-drawer` を導入し実際に `keymap parse`/`draw` を実行して検証済み（`keymap.yaml`/`keymap.svg` は本コミットで同梱の最新版に同期、通常は `draw-keymap.yml` が main push 時に自動再生成する経路と同一処理）。 |
| 2026-09-19 | 〈Conduit Blackout Resealing〉— ユーザー報告「ライブ機能が使えなくなった」を受けて調査。原因は2つ複合していた。①`https://cardinal-sys.github.io/Release_Recollection_Cardinal/` 配下（`live.html` 含む）が **404** で応答不能——GitHub Actions API で確認したところ `deploy-editor.yml` の実行履歴が `total_count: 0`（一度も実行されていない）、かつ全ワークフローの `created_at` が同一時刻に揃っており、直近のリポジトリ再構築で GitHub Pages の初期状態（Settings → Pages → Source）が引き継がれていなかったと判明。`workflow_dispatch` で手動実行したところ `actions/configure-pages@v5` が `Create Pages site failed: Resource not accessible by integration` で失敗——Pages サイト自体が未作成で、`GITHUB_TOKEN` には新規作成権限がないため。Settings → Pages → Source を "GitHub Actions" に手動設定後、再実行で `success` となり `live.html` の 404 も解消（実機確認済み）。②Cardinal Editor 本体の〈Sealing〉（Seal & Commit）が `POST /repos/.../git/blobs` で 404 失敗——`GET` 系（ファイル読込）は成功するのに書き込み系のみ失敗する典型パターンで、保存済み PAT の対象リポジトリへの書き込み権限（Contents: Read and write）が失効/不整合と判断。**🔑 Change PAT** から PAT を再発行し解消（ユーザー確認済み、以後 Live Sync Conduit 経由のキーマップ同期・コミットとも正常動作）。 |
| 2026-09-18 | 〈True Name Succession〉— 〈Self-Governance Oath〉で用意した新本体リポジトリ `cardinal-sys/Cardinal-v2` への移行が完了し、GitHub上でリポジトリ名を `Cardinal-v2` → `Release_Recollection_Cardinal` へ改名。従来`origin`だった旧本体（保険として温存していた個体）は名称衝突回避のため `cardinal-sys/Release_Recollection_Cardinal_V2` へ改名し役目を退いた。42キー版の通常使用リポジトリは、改名後の `cardinal-sys/Release_Recollection_Cardinal`（本リポジトリ）に一本化。GitHubのリポジトリ改名はURLリダイレクトが効くため、既存クローンの`origin`設定に変更は不要。 |
| 2026-09-18 | 〈Artifact True Name〉— `build.yaml` の成果物ファイル名（`artifact-name`）を剣の真名だけに統一。1号機central/peripheralに未設定だった`artifact-name`を明示追加（`Elucidator`/`Dark_Repulser`）、2号機・3号機の`Elucidator_NightSkySword`/`Elucidator_Excalibur`から冗長な`Elucidator_`接頭辞を除去し`NightSkySword`/`Excalibur`に短縮。シールド定義・Kconfig・`CONFIG_ZMK_KEYBOARD_NAME`（BLE表示名）は変更なし——成果物ファイル名の見た目のみの調整。`Release_Recollection_Cardinal`側と同一の変更（コミット `c67f3d9`）をこちらにも反映。 |
| 2026-09-18 | 〈Self-Governance Oath〉— `origin`（`cardinal-sys/Release_Recollection_Cardinal`）は保険として一切手を加えず、`feature/self-managed-deps-migration` ブランチ上で外部依存8モジュール（`zmk-listeners` `zmk-scroll-snap` `zmk-rgbled-widget` `zmk-pointing-acceleration-alpha` `zmk-behavior-insomnia` `zmk-helpers` `zmk-tri-state` `zmk-auto-layer`）を `cardinal-sys` 配下へ全履歴付きで自前管理フォーク。`config/west.yml` の該当 `remote` を上流（ssbb/kot149/caksoylar/nuovotaka/badjeff/urob）から `cardinal-sys` へ書き換え、未使用となった上流remote定義は削除。`revision` は変更なし（各モジュールとも既存の動作確認済みコミットへ固定のまま）。新本体リポジトリ `cardinal-sys/Cardinal-v2` を作成し `new-origin` として追加、プッシュ準備段階。 |
| 2026-09-16 | 〈Silent Vigil Recall〉— ユーザー報告「BLE再接続直後、トラックボールだけ無反応になり、ランダムなきっかけで復帰する（キー入力は正常）」を受けて調査。PMW3610ドライバ（`cardinal-sys/zmk-pmw3610-driver` 固定コミット `47db819`）の割り込み再有効化経路（`pmw3610_gpio_callback` → `pmw3610_work_callback` → 終了時に必ず `pmw3610_set_interrupt(dev, true)`）を確認したが、Zephyr本家 `subsys/input/input.c`（固定コミット `58a5874a`）側で「systemワークキュー上からの `input_report()` はタイムアウトが強制的に `K_NO_WAIT` に差し替えられブロックしない」仕様と判明し、割り込みが無限に再有効化されないまま固まる筋は否定できた。続けてZMK本体 `app/src/hog.c` のBLE HID通知経路（キーボード/コンシューマ/マウスの3系統）も確認したが、いずれも同一構造（通知失敗時もメッセージキューから必ず取り出して破棄、リトライなし）で、トラックボールだけを狙い撃ちする非対称な処理は見当たらなかった。**限界の申告**: ユーザーが実機シリアルログ採取（症状再現タイミングを掴むこと）を行える状況になく、上記の範囲では原因を確定できていない。原因不明のまま、直近の関連変更である〈Wakeful Vigil Suspension〉（2026-09-13、force-awake無効化）を試験的に差し戻す一変数の実験としてユーザーが選択、`Elucidator.overlay` の `force-awake;` を再有効化した。再接続直後のREST状態からの復帰待ちが要因である場合はこれで解消する可能性があるが、確証はない。効果がなければ本設定を再度コメントアウトして戻すこと。実機検証待ち。 |
| 2026-09-16 | 〈Idle Tax Removal · Bilateral Sync〉— ユーザー報告「トラックボール操作時、PC負荷が高いとMacとの接続が一旦止まって再接続する」を受けて調査。まず`DATA_LENGTH_MAX`（前日撤去済み）を疑ったが、原型`Cygnus-S-Lkeymouse`もこの設定自体を持たず既定27バイトのまま運用実績があるため、この仮説は撤回。改めて`Elucidator.conf`/`Dark_Repulser.conf`を突き合わせたところ、`CONFIG_BT_PERIPHERAL_PREF_LATENCY=0`が**Dark_Repulser側にだけ残置**されていると判明。2026-09-12〈Idle Tax Removal〉のSYSTEM LOGは「両側で撤去済み」と記録していたが、実際のコードはL側のみ取りこぼされていた（記録と実態の乖離）。**限界の申告**: この設定はホスト（Mac）接続ではなくL-R間のsplit linkに対するものであり、症状（Mac接続時のトラックボール停止）を直接説明できる確証はない。ただし「右側と完全一致させる」という本ファイル自身の方針に反する非対称であり、Elucidator側は既に同じ変更を実機検証済み・副作用なしで運用しているため、症状との因果は不確定なまま是正を実施。撤去してもBLEペアリング関連（`BT_MAX_CONN`/`PAIRED`・`CONN_PARAM_UPDATE_TIMEOUT`等）とは独立した設定のため、ペアリング機能への影響はない。実機検証待ち。 |
| 2026-09-14 | 〈Third Profile Interference · Operational Ward〉— 実機検証で判明した新事象。BLEペアリング関連の一連の修正（本SYSTEM LOG同日の他エントリ参照）後、1・2台目（Mac・iPad mini）のペアリングは解消したが、**3台目（別のiPad）のペアリングが失敗**（一覧に表示され押下できるが「ペアリングできません」ダイアログ）。使用したBT_SEL 2は空きスロットと確認済みで、ZMK公式Issue #837のような「使用中プロファイルへの誤ペアリング」ではないことを確定。ZMK公式ドキュメント「複数ホスト同時接続はbackgroundで維持される仕様通りの挙動」（1・2台目分の接続がsplit linkと合わせ同時に生きている）を踏まえ、Zephyr本家に複数報告のある「BLEマルチロール（central+peripheral同時稼働）下での新規接続処理の既知の問題群」（Issue #29223/#34837/#43647等）と類似の資源競合が疑われるが、本症状にピンポイントで一致する外部の確定事例は発見できず、仮説の域を出ない。**実機での回避策を確認**: 新規デバイスのペアリング前にキーボードの電源を再投入すると成功する（再現性あり）。根本原因の特定にはペアリング失敗の瞬間の実機シリアルログ採取（`CONFIG_ZMK_USB_LOGGING=y`）が必要だが、運用回避で実害は解消しているためユーザー判断により**今回は運用回避（新規ペアリング前に電源再投入）でクローズ**。コード変更なし。将来3台以上を頻繁に使う場面で再発したら本項を参照し、ログ採取から再開すること。 |
| 2026-09-14 | 〈Deep Sleep Sigil Removal · Studio Compatibility〉— ユーザー依頼「その他も全体を調査して」を受けたBLE以外の全体監査で、`CONFIG_ZMK_STUDIO=y`と`CONFIG_ZMK_SLEEP=y`の同時有効化がZMK本家Issue #3195「Central side does not wake from sleep when ZMK Studio is enabled (Zephyr 4.1)」の既知バグ条件と一致していると判明。本リポジトリが固定するZephyrコミット(`58a5874a`)の`VERSION`ファイルを実際に確認し、ちょうど`4.1.0`であることを確認済み——該当Issueが指す「Zephyr 4.1アップグレード後」の条件に合致する。症状はcentral側（Elucidator）が長時間放置でDeep Sleepへ入った後、キー入力で復帰しなくなるというもの（PM API変更が原因と推測、修正はv0.4.0マイルストーン待ちで完了未確認）。ユーザーはStudioを今後も使い続けたい意向のため、対処は「Studioを切る」ではなく「Deep Sleep自体を撤去する」を選択。原型`Cygnus-S-Lkeymouse`も`CONFIG_ZMK_SLEEP`自体を設定しておらず既定（Deep Sleep無効）のままだったため、この選択は原型の既定挙動にも合致する。`CONFIG_ZMK_SLEEP`/`CONFIG_ZMK_IDLE_SLEEP_TIMEOUT`をR・L両側でコメントアウトし撤去、`CONFIG_ZMK_IDLE_TIMEOUT`（5分、軽量IDLE）は維持。CHARACTER PARAMETERS（NERVE LINK STABILITY）に行を新設。長時間放置時の追加省電力（Deep Sleep分）を失うトレードオフあり、実機検証待ち。 |
| 2026-09-14 | 〈Redundant Sigil Cleanup〉— ユーザー依頼で `CONFIG_BT_CTLR_PHY_2M`/`CONFIG_BT_AUTO_PHY_UPDATE` を追加調査。原型 `Dist16384/Cygnus-S-Lkeymouse` が使う古いZephyr `v3.5.0+zmk-fixes`（ZMK `v0.3`経由）のコントローラKconfigを実際に取得し確認したところ、`BT_CTLR_PHY_2M`の既定値は当時から既に`y`と判明。現行Zephyr（本リポジトリ固定コミット`58a5874a`）でも`BT_AUTO_PHY_UPDATE`の既定は`y if !BT_USER_PHY_UPDATE`。すなわち両者とも**原型・現行を問わずZephyr既定で最初から有効**であり、本構成の明示`=y`は「原型との差分」ではなく実効果ゼロの冗長記述だったと確定（前回SYSTEM LOGで「未確定」としていた点への回答）。容量・挙動に一切影響しないため2台目以降ペアリング不調の容疑からは除外。誤解を招く記述のため可読性目的でコメントアウトのみ実施（`Elucidator.conf`/`Dark_Repulser.conf`）。CHARACTER PARAMETERS（NERVE LINK STABILITY）に行を新設・Experimental Conn行の記述も実態へ整合。 |
| 2026-09-14 | 〈Pairing Sigil Purification · Spec Compliance Retrial〉— ユーザー報告「2台目以降をペアリングするとき、うまくいかないことが多い」を発端に調査。**発見1（確定・前回既知）**: Bluetoothレイヤー下段の `bt_disc_0..4`（`&bt BT_SEL N` 直後に他4プロファイルへ `&bt BT_DISC` を連射）は、本リポジトリ自身が過去2回（2026-05-26/2026-05-28 SYSTEM LOG）実機で確認・修正済みの「新規ペアリング中のBT_DISCが host securing flow とレースし bond 確立を破壊する」不具合の再発生形。`e77d38f`（2026-05-29、50キー版Administratorからの同期）で純粋`BT_SEL`化の修正が意図せず上書きされ復活していた。ユーザーは既に上段の純粋`&bt BT_SEL N`を使用しており本件は回避済みと確認、コード自体は未修正のまま残置（別途対応要）。**発見2（本コミットで対応）**: 原型 `Dist16384/Cygnus-S-Lkeymouse`（Mac複数プロファイルペアリング正常動作の報告あり）の `Cygnus_R/L.conf` と現行 `Elucidator/Dark_Repulser.conf` をBLE関連Kconfigで突き合わせたところ、原型には存在しない追加チューニング群を発見。うち `CONFIG_BT_CONN_PARAM_UPDATE_TIMEOUT=1000` は、Zephyr本家Kconfig（`subsys/bluetooth/host/Kconfig`）の既定値5000msが Bluetooth Core仕様 Core 4.2 Vol 3, Part C, 9.3.12.2「Peripheralは接続確立後5秒間は接続パラメータ更新手続きを行うべきではない」に準拠した値であるのに対し、明確な仕様違反値だったと判明。出典を辿ると ZMK本家Issue #3381（sub-7.5ms低遅延スプリットリンク向け実験的レシピ）に同一値の組み合わせ（`BT_GAP_AUTO_UPDATE_CONN_PARAMS=y` + `BT_CONN_PARAM_UPDATE_TIMEOUT=1000`）があり、投稿者自身が「Bluetoothスペック非準拠、Zephyrデバイス間のみで機能する」と明記 ―― 本来は左右スプリットリンク専用（本リポジトリには別枠の`CONFIG_ZMK_SPLIT_BLE_PREF_*`が既に存在）のレシピが、ホスト（Mac等）向け接続にも誤って適用されていた疑い。新規ペアリング中のSMPボンディングと接続1秒後の自動パラメータ更新要求が競合し失敗を招いていた可能性がある（bt_discと同型のレース機序）。加えて `CONFIG_BT_CTLR_DATA_LENGTH_MAX=251`（+`BT_BUF_ACL_RX/TX_SIZE=251`）も、Zephyr本家Issue #38782「`DATA_LENGTH_MAX=250`がWindows/タブレット/非SnapdragonスマホでBT_HCI_ERR_CONN_TIMEOUTを伴うペアリング失敗を招く既知の互換性問題」とほぼ同一値と判明。いずれも原型には存在せずZephyr既定に委ねられている。**未確定（今回のスコープ外）**: `CONFIG_BT_CTLR_PHY_2M`/`CONFIG_BT_AUTO_PHY_UPDATE`は同型の懸念があるものの外部一次情報での確証が取れず、Apple HID Interval Compat(`MIN_INT=6`/`MAX_INT=12`)やBT_MAX_CONN/PAIRED=6（5プロファイル運用に必須）は実機検証済みの意図的差分のため据え置き。**対応**: `CONFIG_BT_CONN_PARAM_UPDATE_TIMEOUT`・`CONFIG_BT_CTLR_DATA_LENGTH_MAX`・`CONFIG_BT_BUF_ACL_RX_SIZE`・`CONFIG_BT_BUF_ACL_TX_SIZE`（+冗長だった明示`CONFIG_BT_GAP_AUTO_UPDATE_CONN_PARAMS=y`、既定と同値のため撤去しても無変化）をR・L両側でコメントアウトしZephyr既定へ委ねる。CHARACTER PARAMETERS（NERVE LINK STABILITY）の該当行を実態へ更新。実機検証待ち。 |
| 2026-09-13 | 〈Wakeful Vigil Suspension · Dual Variable Experiment〉— Mac側バッテリー%の「実際より低い／高い」不一致、および利用中に「下がって、また戻る」変動があるという報告を受けて追加調査。前回（〈Peripheral Echo Silencing〉）で ZMK 本体のバッテリー計算・電圧測定ロジックが原型 Cygnus-S-Lkeymouse と完全一致することを確認済みだったため、今回は「電圧をどう測るか」ではなく「いつ測るか／測定時に何が電流を食っているか」の観点で調査。**発見1**: `Elucidator.overlay` の `force-awake;`（PMW3610をスリープさせず常時高消費電流のRUNモードに固定）は、原型 `Cygnus_R.conf` には存在せず既定の `CONFIG_PMW3610_FORCE_AWAKE=n`（無効）のまま。ユーザーからは「Cygnus使用時も起動遅延は気にならなかった」との追加報告があり、実機比較で必要性を検証しないまま予防的に追加された疑いがある（過去の過剰BLEチューニング群と同じ構図）。**発見2**: `CONFIG_ZMK_INSOMNIA_PING_ON_START=y`（3秒毎にダミーのバッテリーゲージセンサーイベントを発行し続けるBLE切断対策、原型には該当モジュール自体が存在しない）の実装を追跡したところ、このイベント自体は電流を消費しないが、ZMKの活動状態管理（`activity.c`）を常時ACTIVEに固定する副作用があり、`battery.c` のバッテリー再測定タイマー（既定60秒毎、`zmk_battery_start_reporting()`）がIDLE化で止まる既定挙動を無効化 ―― 端末が机上で放置されている間も24時間休みなく60秒毎の再測定が継続する。原型はIdleTimeout（5分、両リポジトリ共通）でこの再測定自体が止まるため、同じ瞬間的な電圧沈み込み（LiPoの内部抵抗によるIRドロップ、単発測定かつ長期平滑化なしの電圧分圧方式の既知の弱点）が発生しても観測頻度に差が出ると推定。**対応**: 両者を「1行コメントアウトで即復帰できる」形で実験的に無効化（`Elucidator.overlay` の `force-awake;`、`Elucidator.conf`/`Dark_Repulser.conf` 両側の `CONFIG_ZMK_INSOMNIA_PING_INTERVAL`/`_PING_ON_START`）。二変数同時実験のため、症状再発時にどちらが主犯かの切り分けは次段階の課題として残る。実機検証待ち・CHARACTER PARAMETERS（MOTION SENSOR CONFIG / NERVE LINK STABILITY）の該当行を実験中の値へ更新。**既知のリグレッションリスク**: force-awake無効化でトラックボール復帰時の初動遅延、Insomnia無効化でBLE切断（iPadOS等）が再発する可能性 ―― 発生時は該当行を戻すこと。 |
| 2026-09-13 | 〈Peripheral Echo Silencing · Battery Sigil Restoration〉— ユーザー報告「バッテリー表示がおかしい、Cygnus-S-Lkeymouse を使っていた時はならなかった」を発端に調査。`Elucidator.conf` の `CONFIG_RGBLED_WIDGET_BATTERY_SHOW_PERIPHERALS=y` を発見 ―― `zmk-rgbled-widget` の `choice RGBLED_WIDGET_BATTERY_SHOW` において既定 `SELF`（自分のみ表示）から外れた非既定枝で、原型 `Dist16384/Cygnus-S-Lkeymouse`（`Cygnus_R.conf`）には存在せず既定のまま。`widget.c` の `indicate_battery()` を追跡した結果、この設定は起動時に「自分の残量→左手（Dark Repulser）の残量」と2回連続点滅させる一方、左手側の残量取得は起動直後 `CONFIG_RGBLED_WIDGET_BATTERY_BLINK_MS + CONFIG_RGBLED_WIDGET_INTERVAL_MS`（2000+250=約2.25秒）しかリトライせず、split BLE の再接続がこの時間内に間に合わないと `battery_level=0`（未確定）のまま `get_battery_color()` が「missing」色（既定マゼンタ）を返す仕様と判明。実残量とは無関係な色が起動のたびに混ざって見える体感不良の主因と推定し、`CONFIG_RGBLED_WIDGET_BATTERY_SHOW_PERIPHERALS=y` を撤去（コメントアウト）、原型と同じ SELF 表示へ戻した。**なお切り分けの過程で ZMK 本体側の可能性も検証**: 原型は `zmk` を `v0.3` タグ、当リポジトリは `ff09f2d0` コミットでピン留めしており異なるが、両バージョンの `app/src/battery.c`／電圧測定ドライバ（`battery_voltage_divider.c`）／`xiao_ble` の `vbatt` ノード定義（`io-channels`／`output-ohms`／`full-ohms`／電源GPIO）を diff し完全一致を確認 ―― バッテリー計算・電圧測定の根本ロジックに差分は無い。ユーザーからは追加で「Macに表示される%が実際の充電状態と不自然に食い違う（低すぎる／高すぎる）」という別症状も報告されており、こちらは上記コード比較だけでは原因を特定できず、実測値（充電直後の表示%等）の追加確認待ちで調査継続中。CHARACTER PARAMETERS に新設した BATTERY SIGIL 表も本変更に合わせて記載。 |
| 2026-09-13 | 〈Fleet Designation Correction · Sixteen Sigil Limit〉— PR #32 のCI (`run #257`/`#258`) が連続して失敗した件の是正、二段階。①`cmake-args` に埋め込んだ `-DCONFIG_ZMK_KEYBOARD_NAME="..."` の二重引用符が、GitHub Actionsのbash非クォート埋め込みでシェル自身のクォート構文として消費され、cmakeへは引用符なしの値（`Night Sky Sword` 等スペース区切りの生文字列）が渡っていた。Zephyr側のKconfigフラグメント生成がこれを不正な文字列リテラルと判定し `Aborting due to Kconfig warnings` でビルド停止（`run #257`）。引用符とスペースの双方を `\"` `\ ` でエスケープし、bashのクォート解釈を経ても `CONFIG_ZMK_KEYBOARD_NAME="..."`（引用符文字を保持した単一引数）がcmakeに届くよう修正、ローカルでbashパース結果をシミュレーションして確認済み。②修正後の再ビルド（`run #258`）で3号機の `Holy Sword Excalibur`（20文字）が `zmk/app/src/ble.c` の `BUILD_ASSERT(...)`（`CONFIG_ZMK_KEYBOARD_NAME` 上限16文字）に抵触し `BLE device name is too long` でコンパイル停止（実機の問題ではなくビルド時静的アサート）。名称を `Excalibur`（9文字）に短縮して収束。2号機 `Night Sky Sword`（15文字）は上限内で無事ビルド成功。今後の号機命名では16文字上限を必ず確認すること（INITIALIZATION PROTOCOLセクションに注記追加）。 |
| 2026-09-13 | 〈Fleet Designation · Triad Awakening〉— 同一42キー筐体を3台所持し、同じMacへペアリングすると`CONFIG_ZMK_KEYBOARD_NAME`が全て`Elucidator`で揃ってしまい判別不能という実運用課題への対処。原因を辿ると、Macのペアリング一覧に現れるのは`ZMK_SPLIT_ROLE_CENTRAL=y`側（右手・Elucidator）のみで、左手（Dark Repulser・peripheral）はcentral経由でしか接続されずホストの一覧には単独で現れない（`Kconfig.defconfig`で確認）。従って**右手側の表示名だけを号機ごとに変えれば十分**と判明し、左手側は3号機とも共通のDark Repulserのまま据え置くことにした（「大変だから」という運用上の割り切りとも一致）。実装は`build.yaml`の各buildエントリに追加された`cmake-args`フィールド（ZMK公式`build-user-config.yml`のワークフロー実装を直接確認して存在を検証済み）を使い、`-DCONFIG_ZMK_KEYBOARD_NAME="..."`でKconfigの`default`値を号機ごとに上書き。リポジトリを3つに複製する案（当初の相談内容）は不採用とし、単一リポジトリのまま`build.yaml`のmatrix拡張のみで対応した——README・west.yml・キーマップの管理箇所を1つに保てるため。命名は「他キャラの得物から新規ペアを」という方針で相談の上、最終的にキリトの剣で統一する方向に着地：2号機＝**Night Sky Sword**（夜空の剣、アリシゼーション編でBlue Rose Swordと共に二刀流した剣）、3号機＝**Holy Sword Excalibur**（ALO編の最強聖剣）。なお夜空の剣は50キー版〈Administrator〉の右手側で使用中だったため、そちらは`Red Rose Sword`（アドミニストレータ戦でキリトが夜空の剣と共に振るった、血で再構成されたBlue Rose Sword）へ改名を別途依頼し、名前の重複を解消した（50キー版側の変更は別リポジトリのため本コミットには含まれない）。 |
| 2026-09-12 | 〈Idle Tax Removal · Host Latency Retrial〉— **実機検証済み。PC負荷時のキー入力・トラックボール遅延、解消を確認。** PCが他の処理（ブラウザ等）で混み合うと、キー入力とトラックボール移動が両方同時に遅延する症状の切り分け。両方同時に遅れることから、片方の処理（IIRフィルタ等）ではなく BLE 接続層／ホスト側 Bluetooth スタックという共有経路の問題と推定。ZMKソース（`app/Kconfig`）を確認したところ、`CONFIG_BT_PERIPHERAL_PREF_LATENCY`（ホストとの接続の Peripheral Latency）の既定値は **30** だが、`Elucidator.conf`/`Dark_Repulser.conf` では **0** に上書きされていた。Latency=0 は「データの有無に関わらず毎接続イベント（7.5〜15ms間隔）必ず応答」を意味し、ホストのBLEスタックをアイドル時も休ませない常時稼働状態にする。これが恒常的にホストのスケジューラへ負荷をかけ続け、他処理でホストが混み合った際にキー入力・トラックボール移動（同一BLE接続を共有）の両方が遅延する機序と推定。原型 `cardinal-sys/Cygnus-S-Lkeymouse` にはこの設定自体が存在せず既定30のまま。`CONFIG_BT_PERIPHERAL_PREF_LATENCY=0` 行を撤去（コメントアウト）し、既定30へ委ねた。**左右分割リンク側の `ZMK_SPLIT_BLE_PREF_LATENCY=0`（2026-05-XX導入、Left側キー入力の遅延パケット許容ゼロ化）はホスト接続とは別物で、今回のPC負荷症状とは無関係のため変更せず**。実機検証でPC負荷時の遅延解消を確認、アイドルからの復帰時の初動遅延等の新たな副作用も無し。`fix/ble-peripheral-latency-default` ブランチで PR化、main マージ済み。 |
| 2026-09-11 | 〈Timeout Sigil Removal · Apple Compliance Retrial〉— **実機検証済み。iPadOSで2個目以降のプロファイルが繋がらない症状、解消を確認。** iPadOS で2個目以降のプロファイルが「一度は繋がるがすぐ切断される」症状の切り分け。`CONFIG_BT_PERIPHERAL_PREF_TIMEOUT=1000`（10秒）は Apple Accessory Design Guidelines の supervision timeout ≤ 6秒に違反しており、2026-08-02〈Supervision Timeout Resealing〉で 600（6秒）への単独差し替えを試みたが実機で切断解消を確認できず、同日〈Resealing Withdrawal〉で 1000 へ差し戻されていた。今回、原型 `cardinal-sys/Cygnus-S-Lkeymouse`（Mac・複数プロファイルペアリングとも正常に動いていたと報告あり）の `KeyballBLE_L/R.conf` を確認したところ、`BT_PERIPHERAL_PREF_TIMEOUT` を含む BLE チューニング一式（`BT_CTLR_PHY_2M`／`BT_CTLR_TX_PWR_PLUS_8`／`BT_CTLR_DATA_LENGTH_MAX`／`BT_BUF_ACL_TX_COUNT`等）が**一切存在しない**（Zephyr既定に委ねている）ことが判明。以前の実験は「600 という値」を試しただけで「設定を撤去してZephyr既定に委ねる」という原型と同じ状態は未検証だったため、`Elucidator.conf`/`Dark_Repulser.conf` の `CONFIG_BT_PERIPHERAL_PREF_TIMEOUT` 行を撤去（コメントアウト）し、原型と同じ既定挙動に戻した。`MIN_INT`/`MAX_INT`（Apple向けカクツキ対策、2026-05-26〈Apple HID Interval Compat〉導入）は変更せず timeout 単独での切り分けだったが、**実機検証で iPadOS 2個目以降のプロファイル接続が安定し、Mac 側の既存接続にも悪影響なし**と確認。`fix/ble-peripheral-timeout-default` ブランチで PR化、main マージ済み。 |
| 2026-09-11 | 〈Rotary Sigil Ledger Correction · Records Realignment〉— CHARACTER PARAMETERS の ROTARY SIGIL 表が `848fb57` 時点の古い値（steps 48 / triggers-per-rotation 24）のまま残り、その後 `dca3d40` が意図的に 12/10 へ差し戻し、`423a992`/`3e3fd32` の SYSTEM LOG がその据え置きを明記していたにもかかわらず、表自体は追随していなかった記録違背を修正。表を実値 **12/10** へ更新し、48/24 への再調律 → `dca3d40` による意図的な差し戻し → #227 再現実験のための据え置き継続、という経緯を注記として刻んだ。コードの変更は無く、記録の巫女が己の記憶を実体と同調させたのみ。 |
| 2026-08-06 | 〈Lens Purification · Judder Resolved〉— **カクツキの真因はレンズの汚損だった。清掃により解消。** ファームウェアの変更は一切不要だった。**記録として残す価値のある誤診の系譜**: 本件は「新しいビルドを焼いた直後に症状が出た」という時間的近接から始まり、①直近コミット群と上流差分 → ②BLE 転送路 → ③IIR フィルタ → ④レポート周期 62.5Hz の順に容疑をかけ、**四つとも実機検証で棄却された**。決定的な観測は早い段階で揃っていた ―― **ポインタ経路のコードと設定は 2 ヶ月間 1 行も動いていない**（driver pin `35f2c40` は 2026-05-21 以降不動、`Elucidator.overlay` は 2026-05-25 以降無変更、直近の west ピン留めは上流差分ごと無罪と実証）にもかかわらず症状は新しく、かつ**有線接続でも同一**だった。「変化していない系から新しい症状は出ない」以上、変わったのはキーボードの外 ―― この推論は初回の調査時点で提示していたが、ホスト OS 更新という別の「外側の変化」が判明したことで容疑がそちらへ引きずられ、物理検証が後回しになった。**教訓**: 転送路非依存（有線でも再現）かつコード不変の症状に対しては、ソフトウェア側の仮説を積む前に物理経路（レンズ・ボール・軸受の表面品質）を潰すべきだった。PMW3610 は表面品質が落ちるとモーション検出を取りこぼし、欠落したポーリングでカーソルが停止して次のサンプルで追いつく ―― これはカクツキそのものであり、レポート周期にも転送路にも依存しない。**なお本調査で発見した二件の実在バグ**（〈Filter Bypass〉= IIR の整数切り捨て損失と状態残留、〈Accumulation Gate〉= 250Hz 前提の 2 サンプル蓄積が `POLLING_RATE_125` の上に残置され誰も意図しない 62.5Hz を生んでいた二重半減）は**症状とは無関係に実在する**ため、対症療法としてではなく設計意図との乖離の是正として別途処理する。 |
| 2026-08-06 | 〈Accumulation Gate · Report Rate Restoration〉— **結論を先に記す: 本変更はカクツキを解消しなかった。** 実機検証で症状は不変であり、下記の「62.5Hz うなり」仮説は**棄却された**。それでも本変更を温存するのは、**症状とは独立に「意図されていない二重半減」という実在の欠陥を正すため**である（症状の対症療法としてではなく、設計意図との乖離の是正として残す）。当初は**ホスト OS 更新が引き金と判明**したため（ファーム側のポインタ経路は 2 ヶ月不動・症状は新しい・有線でも同一 ―― 三点全てが「変わったのはキーボードの外」を指す）、これまでホスト側の平滑が覆い隠していた **62.5Hz レポートの構造的うなり**が表面化したと判断。**機序**: レポート周期 16ms と 60Hz ディスプレイ 16.67ms のうなりにより周期 ≈400ms（毎秒 2.5 回）で 1 フレーム分カーソルが凍る。62.5Hz の出所は**半減の二重掛け** ―― `CONFIG_PMW3610_ALT_POLLING_RATE_125`（センサー PERFORMANCE レジスタ 0x00、8ms/sample）に加え、`pmw3610.c` の 2 サンプル蓄積が更に半減させる。後者は `3dec0223` が **250Hz** ポーリング前提で書いた処理で、無条件実行・Kconfig も DT ゲートも無いまま 125Hz の上に残置されていた。**採らなかった道**: `POLLING_RATE_250` への引き上げはセンサー電流と SPI 転送を倍にするため無線機では選べない（ドライバ Kconfig help 自身が 125Hz を電力・BLE 安定性の推奨としており、README 既存行「PMW3610 4ms モード無効」とも整合）。**採った道**: ドライバに `no-sample-accumulation`（boolean、未指定時は従来通り蓄積 = 後方互換）を新設し、**センサー側を据え置いたままレポート周期のみ 16ms → 8ms へ戻す**。増えるのは HID 通知頻度だけで、15ms の接続イベントあたり通知 1 → 2 は DLE 251 / 2M PHY / `BT_BUF_ACL_TX_COUNT=10` に十分収まる。**重要な結合**: 1 レポートあたりの delta が半減するため `iir-filter-alpha` 既定 614 の整数切り捨て損失が相対的に増大し、delta=1 が出力 0 の恒久デッドゾーンに落ちる ―― **本変更は〈Filter Bypass〉(`iir-filter-alpha = <1024>`) と必ず併用すること**。両者は独立した実験にできない。`config/west.yml` の driver revision は `35f2c40` → **`47db819`**（`cardinal-sys/zmk-pmw3610-driver` PR #1 のマージコミット）へ更新。検証中に用いていた feature ブランチ先端への暫定ピン `23dfac5` は張り替え済みで、〈Known-Good Anchor〉〈Zephyr Anchor〉の「浮動参照を残さない」方針は維持されている。**実機検証の結果と残る容疑**: 本変更（レポート 16ms → 8ms）でも症状は不変。併せて〈Filter Bypass〉単独でも不変。これにより「直近コミット群 / 上流」「BLE 転送路（有線でも同一）」「IIR フィルタ」「レポート周期 62.5Hz」「加速術式の乖離」の 5 経路が全て棄却され、**キーボード側の容疑はほぼ尽きた**。残るのは①物理（ボール・レンズ・軸受の汚損による表面品質低下 → モーション検出の取りこぼし）と②ホスト側（OS 更新後のポインタ処理変更）の二つで、いずれも本リポジトリの外にある。切り分けは「同一ホストに別のポインティングデバイスを繋ぐ」（それもカクつけばホスト側で確定）が最短。`feat/report-rate-restoration` ブランチで PR 化。 |
| 2026-08-06 | 〈Filter Bypass · Judder Triage〉— **結論を先に記す: 本変更はカクツキを解消しなかった**（実機検証で症状は不変）。温存するのは、以下に記す IIR の切り捨て損失と状態残留が**症状とは独立に実在するバグ**であり、かつ〈Accumulation Gate〉の前提条件（レポートあたり delta が半減するため切り捨て損失が相対的に増大する）だからである。以下は当時の追跡記録。ポインタのカクツキ追跡。`Elucidator.overlay` の `trackball` ノードに **`iir-filter-alpha = <1024>`** を 1 行追加し、IIR フィルタを恒等写像に落とす**単一変数実験**。**切り分けの経緯**: ①直近コミット群（〈Known-Good Anchor〉〈Zephyr Anchor〉）は無罪と実証 ―― zmk `ff09f2d`→`main` の 40 コミットは docs/dependabot と keymap null 参照修正・studio 保存修正のみ、zephyr `58a5874a`→`9df4b12b` は 2 件（`pm/device.h` の revert、ls0xx SPI 修正）で、いずれもポインタ経路に触れていない。ドライバ pin `35f2c40` は 2026-05-21 以降不動、`Elucidator.overlay` も 2026-05-25 以降無変更で、**ポインタ経路は 2 ヶ月間 1 行も動いていない**。②当初は「HID レポート 16ms (62.5Hz) と BLE 接続イベント 15ms のうなり」を疑ったが、**有線接続でも症状が不変**との実機報告により転送路説は棄却。残る機序は「レポート生成 16ms と 60Hz ディスプレイ 16.67ms のうなり（周期 ≈400ms、毎秒 2.5 回 1 フレーム分カーソルが凍る）」であり、これは転送路に依存しない。③62.5Hz の出所は**半減の二重掛け** ―― `CONFIG_PMW3610_ALT_POLLING_RATE_125`（センサ PERFORMANCE レジスタ 0x00、8ms/sample）に加え、`pmw3610.c:1212-1225` の 2 サンプル蓄積（無条件実行、Kconfig も DT ゲートも無し）が更に半減させる。後者は `3dec0223` で **250Hz** ポーリング前提に書かれた装置が 125Hz の上に残置されたもの。**`POLLING_RATE_250` への引き上げは無線機では選べない**ため却下（ドライバ Kconfig help 自身が「125 Hz reduces power consumption and can improve BLE connection stability」と明記、README 既存行「PMW3610 4ms モード無効」とも整合）。**本コミットの標的**: 上記うなりを消すには至らないが、それを「ぬるっとした揺らぎ」に化けさせている IIR を外す。既定 `alpha=614` (α≈0.6) は `new = (x*α + prev*(1-α))/1024` の整数除算で余りをキャリーしないため、レポートあたり delta=2 で出力 1（50% 喪失）、delta=1 で出力 0（恒久デッドゾーン）と低速域を系統的に削る。加えて `filtered_x/y` は `pmw3610.c:1370` の init でしか 0 に戻らず、停止後の再始動に古い残響が 40% 混入する ―― **本 SYSTEM LOG 〈Apple HID Interval Compat〉(2026-05-26) が「根本原因は別所（IIR フィルタの状態累積 or Apple 側の独自挙動）の可能性が残る」と書き残した容疑を、コードで裏取りした形**。電力・BLE 帯域のコストはゼロ、副作用が出れば 1 行削除で原状復帰。**併せて発見（本コミットでは未修正）**: `accel_device_init.c:96-102` は `CONFIG_INPUT_PROCESSOR_ACCEL_PRESET_CUSTOM` 以外の preset 選択時に DT 値を preset で**上書き**する。本構成は `PRESET_HIGH_SENS_TRACKBALL=y` のため `Elucidator.overlay` の `&pointer_accel` ブロック（sensitivity 1000 / max-factor 16000 / exponent 3 / sensor-dpi 2200）は**一切効いておらず**、実際は preset 値（sensitivity 1400 / max-factor 2600 / curve Mild / y_boost 1200 / **sensor-dpi 800**）が走っている。更に `LEVEL_SIMPLE=y` により Level 1 が選ばれ、`speed-threshold` / `speed-max` / `min-factor` / `acceleration-exponent` は構造体に存在しない。実効挙動は「ほぼ一定 1.4 倍 + 極めて緩い二次カーブ」でカクツキの主犯ではないが、宣言 DPI 800 と実センサ 2200 の乖離は latent。**別コミットで処理する**。`fix/iir-state-bypass` ブランチで PR 化、GHA build 通過後に実機検証を経て main マージ判断。 |
| 2026-08-03 | 〈Zephyr Anchor · Import Override〉— 〈Known-Good Anchor〉で取り逃していた最後の浮動参照、zephyr を #227 と同じ **`58a5874a446ace2893a196848282d271a551e512`** へ固定。**構造**: zmk の `app/west.yml` は zephyr を `revision: v4.1.0+zmk-fixes` という**ブランチ**で指しているため、zmk を SHA 固定しても zephyr だけは毎ビルド先端へ流れていた（#227=`58a5874a` に対し 2026-08-02 の実測は `9df4b12b`、差分は ls0xx ディスプレイドライバ修正と `Revert "pm: only define slots if CONFIG_PM is enabled"` の 2 件）。**対処**: west は「取り込む側の manifest 定義が取り込まれる側に優先する」ため、`config/west.yml` に同名 project `zephyr` を再定義して上書きした。`import.name-blocklist`（17 項目）は zmk 側 `ff09f2d` の内容を機械的に照合して完全一致を確認済み ―― ここが食い違うとモジュール構成が変わるため。`clone-depth: 1` は意図的に複製していない（古い SHA の浅い取得を避けるため。CI 側が `--fetch-opt=--filter=tree:0` を付けるので転送量は抑えられる）。これにより `west.yml` の浮動参照は全て消え、**同一コミットからは常に同一のファームが焼き上がる**。#227 との残差はエンコーダ `12/10`（意図的な調律のため据え置き）のみとなり、次のビルドは変数 1 つの実験として成立する。 |
| 2026-08-02 | 〈Known-Good Anchor · Upstream Pinning〉— 実機で無線動作を確認できている唯一の基準点、Build **#227**（run `27451380456` / `848fb57`）の**上流環境だけ**を再現する。**変更は 1 点のみ**: `config/west.yml` の浮動参照 3 件を #227 時点の実コミットへピン留め ―― zmk `main` → **`ff09f2d0…`**、zmk-listeners `v1` → **`c240cea`**、zmk-scroll-snap `v1` → **`1f8fc86`**（`v1` はタグではなく**ブランチ**であり、scroll-snap は #227→#228 で `1f8fc86 → dd21a0f` に黙って動いていた。差分は docs 1 件のみで犯人ではないが、再現性を壊す構造的欠陥だった）。なお当初「zephyr は zmk の `app/west.yml` 経由で決まるため zmk のピン留めで自動的に揃う」と見込んだが、**これは誤りだった** ―― 実ビルド（run `30791380741`）で zmk=`ff09f2d` / listeners=`c240cea` / scroll-snap=`1f8fc86` は狙い通り固定された一方、zephyr は `9df4b12b` のままだった。zmk 側が zephyr を `revision: v4.1.0+zmk-fixes`（**ブランチ**）で指しているため。対処は後続の〈Zephyr Anchor〉を参照。**全モジュール 3 ビルド比較の結果、#227→#228 で動いたのは zmk / zephyr / zmk-scroll-snap の 3 つとエンコーダ設定のみで、残る約 60 モジュールは完全一致**だった。**②が本質的に重要**: 浮動参照のままではリポジトリが同一コミットでもビルドの度に上流が入れ替わり、#227 の再現が原理的に不可能だった（#227=`ff09f2d` / #228=`904c9ae` / 2026-08-02 の 2 本=`aed236f5`）。**エンコーダは 12/10 のまま据え置く**（`dca3d40` の意図的な調律を尊重）。これにより本ビルドと #227 の差は「エンコーダ設定」だけになり、**変数 1 つの実験**として成立する ―― 動けば犯人は上流で確定、動かなければエンコーダ側に容疑が移る。**調査で判明した限界も記録する**: #227 と #228 のリポジトリ差分はエンコーダ数値 2 つのみで、ZMK 実装を追った限り `steps`/`triggers-per-rotation` は角度換算（`val1 = pulses * 360 / steps`、`trigger_degrees = 360 / triggers_per_rotation`）にしか使われず、初期化失敗・ゼロ除算・BLE への経路はいずれも存在しない。上流差分も docs/dependabot が大半、ビルドサイズ差は Elucidator で FLASH +136B / RAM +128B、コンパイラ警告は 3 ビルドで完全一致だった。**それでも実機では #227 のみ動作する** ―― 機序は特定できていない。以後は本アンカーを基準に、変更を 1 つずつ載せて実機検証する方針とする。 |
| 2026-08-02 | 〈Resealing Withdrawal · Cardinal Echo〉— 同日の〈Supervision Timeout Resealing〉を差し戻し、`CONFIG_BT_PERIPHERAL_PREF_TIMEOUT` を **600 → 1000** へ復帰（R・L 両側）。**理由: 実機で効果を確認できなかったため。** 600 化を焼いた後も Mac との接続は回復せず、さらに「電源スイッチを入れても LED が点灯しない」という別症状が発生した（後者は `settings_reset.uf2`（118KB、`rgbled_adapter` シールド無しのため LED ウィジェットもキーボード機能も非搭載）が基板に残置されたまま本体 uf2 が書き込まれていなかったことが原因と推定、切り分け継続中）。切り分けの変数を減らすため設定を #228 (`dca3d40`) 相当へ戻す。**なお調査で得た知見は無効化しない**: ①`BT_PERIPHERAL_PREF_TIMEOUT` の単位は 10ms（Zephyr `subsys/bluetooth/host/Kconfig.gatt`、既定 42）であり 1000 は 10 秒。Apple Accessory Design Guidelines の supervision timeout ≤ 6 秒に違反しており、`MIN_INT=6`(7.5ms) も Apple 要求の ≥ 15ms を、`MAX_INT−MIN_INT=7.5ms` も ≥ 15ms を満たさない ―― 計 3 項目の違反は事実として残る。②ZMK 標準比では `PREF_TIMEOUT` が約 24 倍、間隔が 1/4、バッファが 9 倍、TX が +8dBm と全逸脱が「速度と引き換えに余裕を削る」方向へ揃っている。③`Dark_Repulser.conf` の `CONFIG_ZMK_SPLIT_BLE_PREF_LATENCY` / `_TIMEOUT` は `if ZMK_SPLIT_ROLE_CENTRAL` の内側にしか存在せずビルド時に破棄されている（ビルドログに `was assigned the value ... but got the value ''` の警告あり）。同様に peripheral 側の `BT_MAX_CONN=6` / `BT_MAX_PAIRED=6` も ZMK 既定 (central のみ 6/6) に対し過剰。これらは無線問題が片付いた後に別件として処理する。 |
| 2026-08-02 | 〈Supervision Timeout Resealing · Apple Compliance〉— Mac とペアリング成立後に切断される事象への第一段対処。`CONFIG_BT_PERIPHERAL_PREF_TIMEOUT` を **1000 → 600** へ差し戻し（R・L 両側）。**単位の誤読が禍root**: Zephyr の定義は `"Peripheral preferred supervision timeout in 10ms units"`（`subsys/bluetooth/host/Kconfig.gatt`, 既定 42）であり、1000 は README が長らく記していた「1000ms」ではなく **10 秒**。Apple Accessory Design Guidelines は BLE アクセサリに supervision timeout **≤ 6 秒**を課すため、`CONFIG_BT_GAP_AUTO_UPDATE_CONN_PARAMS=y` により接続直後へ飛ぶ更新要求が macOS に拒否され、切断を招いていた疑いが濃い。600 = 6 秒は Apple 上限ちょうどであり、かつ本 SYSTEM LOG 〈BLE Tuning Revert〉(2026-05-01)「延長により無線接続が不安定になった問題に対応」で一度実証された既知良好値。同日の〈Timeout Re-extend〉が理由の記載なく 1000 へ戻し、〈Bilateral Sync Restoration II〉(2026-05-22) が左手側へも伝播させて封印が解けていた。**切り分け前提の単一変数修正**であり、なお不安定なら第二段として `MIN_INT 6 → 12` / `MAX_INT 12 → 24`（Apple 要求: Interval Min ≥ 15ms かつ Max ≥ Min + 15ms。現行 7.5〜15ms は二重に違反）、第三段として `CONFIG_BT_CTLR_PHY_2M=y → n` を順に検証する。**併せて判明した事実**: ファーム #227 (`848fb57`) と #228 (`dca3d40`) の差は Elucidator で FLASH +136B / RAM +128B に過ぎず、上流 zmk 10 コミット（docs / dependabot / reviung34 layout / keymap null 参照修正）・zephyr 2 コミット（ls0xx / PM ヘッダ revert）にも BLE 関連の変更は皆無で、「新ビルドで無線が壊れた」という当初の見立ては成立しない。また `3393edf`〈EXPERIMENTAL_CONN Dissolution〉は実質 no-op だった（同 Kconfig の唯一の効果は 2M PHY の**既定**無効化であり、本構成の明示 `CONFIG_BT_CTLR_PHY_2M=y` が既定に優先するため、撤去前後でビルド結果は不変）。CHARACTER PARAMETERS の該当 2 行も実態へ整合。 |
| 2026-06-13 | 〈Cygnus Resonance · Rotary Sigil Recalibration · Cardinal Echo〉— 50キー版〈Administrator〉が素体 Cygnus（[Dist16384/Cygnus-M-Lkeymouse](https://github.com/Dist16384/Cygnus-M-Lkeymouse)）の `a6429bb` を取り込んだエンコーダー再調律を、42キー版〈Cardinal〉へ双子同期。`Cardinal.dtsi` の EC11 を `steps 12 → 48` / `triggers-per-rotation 10 → 24` へ再調律。旧 12/10 は素体コピー由来で 1 トリガー = 1.2 パルスという端数比のため 1 デテントで過剰・不規則トリガーが発生し得た（配線 `xiao_d 5`/`0` は Administrator と完全一致＝同一エンコーダー部品）。48/24（2 steps/trigger）で 1 クリック = 1 トリガーに正規化され、Dark_Repulser のエンコーダーが正しい拍で廻る。なお素体の他 3 件は Cardinal でも不採用/対応不要: **BLE 6/6 固定**は Apple(iPad) 系で ≈30ms 転落リスクのため `6/12` 堅持（双子同期済の `3393edf`〈EXPERIMENTAL_CONN Dissolution · Cardinal Echo〉で iPad ペアリングは既に手当て済）、**physical layout rx 修正**は独自配列で非該当、**A/S layer-tap 撤去**は独自 gesture_mo_kp 憑依済のため対象外。これにより 42キー〈Cardinal〉と 50キー〈Administrator〉双剣のエンコーダー解像度が再び対称同調する。 |
| 2026-05-31 | 〈EXPERIMENTAL_CONN Dissolution · Cardinal Echo〉— 50キー版〈Administrator〉で iPad ペアリング不可（ボタンを押すとデバイス名ごと消える）の原因と判明した `CONFIG_ZMK_BLE_EXPERIMENTAL_CONN=y` を `Elucidator.conf` からも撤去。iPadOS の厳格な BLE スタックとの互換性問題。MacBook への影響なし（50キー版で検証済み）。 |
| 2026-05-31 | 〈Live Sync Conduit Truename Hardening · Cardinal Echo〉— 50キー版〈Administrator〉(`7db53d1`) の Live Sync シリアライザ根治を 42キー Cardinal へ予防同期。Cardinal の `config/keymap/layers/*.dtsi` は現状クリーン（mojibake・`&bt_disc_N 0`・mod-tmask 化け・生hex 化いずれも無し）だが、`editor/live.js` の `_bindingToZmk()` は Administrator と同一の潜在バグを保持しており、**次に Live Sync すると同種破損が発生する**ため先回りで封印。`editor/live.js` を 6 点修正: **(1)** `CUSTOM_BEHAVIOR_PARAMS` / `LABEL_TO_NODE` に `bt_disc_0..4`（paramCount=0）登録（ゼロセルマクロへの余分な `0` 付与防止＝ビルドエラー予防）。 **(2)** Mod-Tap 修飾を `_modMaskToZmk(p1)`（HID modifier usage `0x000700E0..E7` を modmask ビット列と誤読し `&mt LEFT_SHIFT Q` を `&mt RG(RA(RS(LEFT_CONTROL))) Q` に化けさせる）から `_p2ToKc(p1)`（`KBD_MAP[225]=LEFT_SHIFT`）へ切替。 **(3)** `_p2ToKc` に implicit modifier 保持を追加（`LG(LBKT)`→`LEFT_BRACKET` 脱落防止）。 **(4)** `KBD_MAP` に keypad（`0x53..0x63`）追加（`&kp 0x0059` 生hex化防止）。 **(5)** 既存ファイル読込の `atob()` 単体を書込側と対称な `decodeURIComponent(escape(atob()))` へ（em-dash・日本語コメントの多段文字化け防止）。 検証: Node で `_bindingToZmk`/`_p2ToKc` を mock 駆動し Mod-Tap 修飾・implicit mod・bt_disc ゼロセル・keypad・UTF-8 ラウンドトリップ 7 ケース全合格。Cardinal の dtsi は無傷のため本コミットは `live.js` + README のみ（キーマップ不変）。 |
| 2026-05-29 | 〈BT Disc Sigils Awakening · Cardinal Echo〉— 50キー版の bt_disc 再編を 42キー版に同期。`bt_disc_0..4` 新設・`bt_solo_0..4` / `bt_pair_0..4` 廃止・上段を `&bt BT_SEL 0..4` 直書きへ昇華。 |
| 2026-05-29 | 〈Full Behavior Arsenal · Twin Sync〉— Layer Editor の behavior ドロップダウンを ZMK Studio 全 behavior に拡張（50キー版と双子同期）。`&sk` / `&kt` / `&key_repeat` / `&tog` / `&to` / `&sl` / `&gresc` / `&bt` / `&out` / `&ext_power` / `&bootloader` / `&sys_reset` / `&studio_unlock` を追加。 |
| 2026-05-29 | 〈Layer Binding Rewrite · Twin Sync〉— Cardinal Editor（`editor/index.html` / `app.js`）に `layers/*.dtsi` の**選択式ビジュアルエディター**を建立（50キー版〈Administrator〉と双子同期）。`[ Layer Editor ]` ビューで物理レイアウト上のキーをクリック → behavior ドロップダウン → カテゴリ別セレクターで選択 → Apply → dtsi 書き戻し → Seal & Commit でビルド反映。合わせて **🔑 Change PAT ボタン**を追設し、PAT 期限切れ時のフォーム再表示を簡略化。 |
| 2026-05-28 | 〈BT Solo Sigils · Pure Switch · Cardinal Echo〉— Administrator 側 (`5dbc91b`) の bt_solo 簡約を 42キー Cardinal へ同期。 `bt_solo_0..4` マクロから `&bt BT_DISC` 連射を撤去し純粋な `&bt BT_SEL N`（プロファイル切替のみ）へ変更。 旧版〈Phantom Connection Banishment〉では各 `bt_solo_N` が `BT_SEL N` 直後に他 4 profile へ `BT_DISC` を連射し非アクティブ profile を強制切断していたが、**(1)** 切替のたびに他の接続中ホストまで切断する副作用、**(2)** ペアリング進行中に押すと新規 bond 確立を破壊し「2台目以降ペア不可」を招く副作用、が大きく「無線が変になった」原因となっていた。 `config/keymap/20_macros.dtsi` の `bt_solo_0..4` の `bindings` を `<&bt BT_SEL N>` 単発へ簡約（Administrator commit `5dbc91b` の差分を `git apply` でクリーン適用、BT_DISC コード全除去を確認）。 これにより `bt_solo_N` と `bt_pair_N` は等価（共に純 BT_SEL）。 双子の BT sigil が再び対称に収束。 |
| 2026-05-28 | 〈Modifier Sigil Truename Awakening · Cardinal Echo〉— Administrator 側 (`df471e2`) の Mod-Tap 修飾キー修正を 42キー Cardinal へ同期。 Cardinal Editor `live.html` の MEMORY REWRITE LIVE で「Mod-Tap binding を開くと修飾キー (ホールド時) slot の checkbox が意図と無関係な 4 modifier (例: LCtl/RSft/RAlt/RGui) に勝手にチェックが付く」症状を浄化。 原因: ZMK Studio は Mod-Tap の `param1` を **HID page-7 keyboard modifier usage** (`KBD(224..231)`) で encode するのに、`editor/live.js` の `BEHAVIOR_PARAM_SPEC['Mod-Tap'].p1.type='modmask'` + `buildModMaskSelector` が誤って modmask bitmask として解釈し `current & mask` で checkbox 状態を決めていたため、LSft (`458977=0x000700E1`) の下位バイト `0xE1` が `LCtl|RSft|RAlt|RGui` と偶発一致していた。 修正: 新型 `'hid-modifier'` を導入し Mod-Tap `p1.type` を `'modmask'`→`'hid-modifier'` へ転生、`buildHidModifierSelector` で 8 modifier を単一選択 dropdown 描画し HID usage を書き込む。 `adaptParamsForNewBehavior` は `'hid-modifier'` を `'hid'` と非互換扱いとし誤転生を封印。 dead code (`MOD_MASKS`/`buildModMaskSelector`/`case 'modmask'`) は浄化。 Administrator commit `df471e2` の live.js 差分を `git apply` でクリーン適用、`node --check` 通過。 双子の binding editor が再び対称となり、〈Memory Rewrite Live〉が Mod-Tap を真名で受理する。 |
| 2026-05-28 | 〈Bond Overwrite Sanction Revert · Cardinal Echo〉— 〈Bond Overwrite Sanction · Cardinal Echo〉(`916ec8d`) で `Elucidator.conf` へ追加した `CONFIG_ZMK_BLE_EXPERIMENTAL_SEC=y` を **revert**。 Administrator 側で SEC 有効化が **BT Secure Connection のパスキー入力**を有効にし、ペアリング時にホストへ 6 桁のパスキー番号が表示・入力を要求される挙動に変わったため（利用者の望まない方式）撤回。 Cardinal も対称に SEC フラグを撤回し従来のパスキー不要ペアリングへ復帰。 `CONFIG_ZMK_BLE_EXPERIMENTAL_CONN=y`（接続安定性）は維持。 Admin 側 revert (`afe4c1a`) と対称。 |
| 2026-05-28 | 〈Serializer Truename Hardening · Cardinal Echo〉— 50キー Administrator 側で発生した「Live Sync〈Memory Inscription〉(キーマップ→GitHub 書き戻し) が生成する dtsi が build を破壊する」根本原因を、双子の Cardinal 側へ予防同期する儀式。 Administrator では Memory Inscription が `&mouse_move`/`&bluetooth` 等のノード名・ゼロセルマクロへの余分 `0`・不正な `&bt` エンコードを全レイヤーに刻み、firmware build を停止させた (Admin `a268d73` でレイヤーをロールバック復旧)。 Cardinal の実機では今のところ Memory Inscription 未実行のためレイヤー破損は無く build は green だが、**同型 `editor/live.js` シリアライザ (`_bindingToZmk`) を共有しており、Cardinal 実機で Memory Inscription を実行すれば同じ破損が確実に発生する**ため、Administrator の恒久修正 (commit `904ed78`〈Serializer Truename Hardening〉) を予防的に echo。 修正は Administrator と**完全同一**: **(1)** `BUILTIN_NODE_TO_ZMK` マップで正規化ノード名 (`mouse_move`/`mouse_scroll`/`bluetooth`) → ラベル alias (`&mmv`/`&msc`/`&bt`) へ変換、**(2)** `app/include/dt-bindings/zmk/bt.h` の enum (`BT_CLR=0`/`BT_NXT=1`/`BT_PRV=2`/`BT_SEL=3`/`BT_CLR_ALL=4`/`BT_DISC=5`) を `BT_CMD`+`_btToZmk(p1,p2)` で実装 (`BT_SEL`/`BT_DISC` のみ profile 引数付与)、**(3)** `CUSTOM_BEHAVIOR_PARAMS` に `bt_solo_0..4`/`bt_pair_0..4`/`drag_on`/`drag_off`/`safari_reload_once` を paramCount=0 登録し余分な `0` 付与を封印 (`arrows_alt`=1 も明示)。 追加行は Administrator commit `904ed78` と byte 単位で一致、`node --check` 通過。 デバッグ用 `_bindingToZmk` の `window.__cardinal_live` bridge 露出も同期。 双子 (Cardinal / Administrator) のシリアライザが再び対称となり、どちらの神器で Memory Inscription しても build 可能な dtsi を出力する体制へ収束した。 |
| 2026-05-28 | 〈Param Reincarnation · Live Editor · Cardinal Echo〉— 50キー Administrator 側で先行投入された〈Param Reincarnation · Live Editor〉(Admin commit `ba25a6b`) を 42キー Cardinal 側へ同期する儀式。 双子の Administrator 側で報告された「ホールドタップから通常キーに変更できない」症状は同型 `editor/live.js` を共有する Cardinal 側でも確実に再現するため echo。 原因: `editor/live.js` の binding editor が behavior 切替時に旧 param をそのまま新 spec に流し込んでいたため、Mod-Tap (param1=modmask, param2=hid) → Key Press (param1=hid, param2=none) 遷移で **(a) Slot 2 が `.hidden` にされるだけで `bind-param2` 隠し input に旧タップキー HID が残留**し、Apply 時に `SetLayerBinding(behaviorId=63, param1=Q, param2=Q)` という不整合 binding を発行してファームウェアに弾かれる、**(b) Slot 1 にも旧 modmask が引き継がれて LSHIFT 等が事前選択される**という二段の停滞を引き起こしていた。 修正: `renderSlot` の `type==='none'` 分岐で `bind-param1/2` を 0 に浄化する〈Slot Purge〉と、新設関数 `adaptParamsForNewBehavior(oldName, newName, oldP1, oldP2)` で旧 behavior の各 param を `type` 鍵で照合し新 behavior の同型 slot へ再配置する〈Type-Matched Inheritance〉を導入。 これにより Mod-Tap(LShift, Q) → Key Press 遷移で **タップ側 Q が新 param1=hid へ転生**し、Slot 2=none は自動的に 0 へ封じられる。 `openBindingEditor` で `state._editorPrevBehaviorId` に開始時 behavior を anchor し、change ハンドラはこれを参照して旧 spec を逆引きする。 検証 (preview 内 mock 駆動): Mod-Tap→Key Press / Key Press→Mod-Tap / Mod-Tap→Layer-Tap / Mod-Tap→Transparent / Mod-Tap→Mod-Tap(自己同一) の 5 系列で `bind-param1/2` が期待通りに転生・浄化されることを確認。 副次変更として `.claude/launch.json` の cardinal-editor 設定で http.server の `--directory` を absolute path から relative `editor` へ移行し、マシン依存を解消 (Administrator 側と対称)。 双子 (Cardinal / Administrator) の Cardinal Editor `live.html` が再び同一挙動へ収束し、〈Memory Rewrite Live〉が真に直接書換 (`SetLayerBinding + SaveChanges`) を達成、利用者は behavior を式変換するだけでファームウェアが受理可能な binding を再構築できる体制が双剣で同期した。 残存する別系統の bug (Mod-Tap modmask checkbox が誤 check される件 — Studio 側 param1 が HID page-7 modifier usage 形式で渡るのに editor は bitmask 解釈している) は別タスクとして切り出し済み。 |
| 2026-05-28 | 〈Pure Pairing Sigils Awakening · Cardinal Echo〉— 50キー Administrator 側で先行投入された〈Pure Pairing Sigils Awakening〉(Admin commit `d0c5ec6`) を 42キー Cardinal 側へ同期する儀式。〈Phantom Connection Banishment〉(2026-05-26 / PR #22) で投入された `bt_solo_0..4` マクロが新規ペアリング進行中に Pairing/Bonding シーケンスを破壊し「1台目は pair できるが 2台目以降不可」の症状を双子の Administrator 側で実機表面化、Cardinal 側にも同型の bt_solo 実装があるため同症状の発生が確実視されたため echo。 ZMK 公式 `&bt BT_DISC N` は `if it's currently connected and inactive` の条件で active connection を切断する仕様だが、`BT_SEL N` 直後の `BT_DISC` 連射が host 側 securing flow (特に Apple 系の Pairing/Bonding) と race し、advertising 状態下での incoming pair request を取りこぼす挙動を Administrator 側で確認。第一手として `bt_solo` 撤回は見送り、純粋 `&bt BT_SEL N` 単発マクロ `bt_pair_0..4` を新設して〈Pure Pairing Sigils〉として共存運用へ。 `config/keymap/20_macros.dtsi` に `bt_pair_0..4` 5 マクロ追加 (disc 連射なし、`BT_SEL N` のみ発火)。 `config/keymap/layers/06_bluetooth.dtsi` の Row 1 右側 `&trans` 枠 (positions 7–11 / H-MINUS 相当) に `&bt_pair_0..4` を配置。 Cardinal 42キーは Row 1 に左右余分キーがないため bt_solo (Row 0 positions 5–9) の真下に**完全縦並び**で建立 (Administrator は 1 キーシフト)。 運用規約: 新規 host ペア時 → 下段 `bt_pair_N` を使用 / bond 確立完了後の日常切替 → 上段 `bt_solo_N` を使用。 双子 (Cardinal / Administrator) のペアリング層が再び対称構成へ収束し、〈原初の Cardinal System〉と〈最高司祭 Administrator〉の双剣が同一の sigil 体系で無線輪を統べる。 |
| 2026-05-27 | 〈Twin Symmetry Restoration〉— 〈Fifth Profile Awakening〉(PR #23) マージ後に 50キー Administrator との双子同期監査 (Twin Symmetry Audit) を実施し、検出された 2 件の細かな drift を浄化。 (1) `config/keymap/20_macros.dtsi:69` の〈Phantom Connection Banishment〉(PR #22) で書かれた `BT_MAX_CONN=5 (プロファイル数+スプリット相方 1) は維持。` コメントが PR #23 で 6 へ昇華した後も古いまま残留していたため `BT_MAX_CONN=6 (プロファイル数 5 + スプリット相方 1) を前提。` に追従。 (2) LICENSE 非対称 — Administrator 側〈Administrator Awakening〉(2026-05-23) 起源時に同梱されていた MIT License (Copyright 2026 cardinal-sys) が Cardinal 側には存在しなかったため、同一内容を本リポにも追加し双子対称を回復。 (3) 同時に Administrator 側でも `config/keymap/00_prelude.dtsi:4` の「Release_Recollection.keymap から最初にインクルードされる。」を「Administrator.keymap から最初にインクルードされる。」へ修正 (〈Cardinal System Reawakening · Administrator Echo〉のリネーム儀式で取り残されていた残響処理)。 監査で発覚した HIGH 級 drift (Tauri 残骸) は〈Native Embodiment Dissolution · Administrator Sync〉Admin [PR #2](https://github.com/cardinal-sys/Release_Recollection_Administrator/pull/2) で別途浄化済み。 これにより双子 (Cardinal / Administrator) の機能・ドキュメント・法務 (LICENSE) ツリーが対称構成に収束した。 |
| 2026-05-27 | 〈Fifth Profile Awakening〉— BT 4・5 (内部 profile index 3・4 / キーマップ `bt_solo_3`・`bt_solo_4`) が繋がらない症状の根本治癒。ZMK central は `app/include/zmk/ble.h` の `ZMK_BLE_PROFILE_COUNT = CONFIG_BT_MAX_PAIRED - CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS` で利用可能 profile 数を静的に決定する仕様。〈Phantom Diagnosis Banishment〉(2026-05-26) で復元した `BT_MAX_PAIRED=5` は `5 - 1(split) = 4` を意味し、profile 0/1/2/3 の 4 枠しか実体化されず profile 4 は `bt_solo_4` の `&bt BT_SEL 4` が `index >= PROFILE_COUNT` の `-ERANGE` 判定で沈黙、続く `&bt BT_DISC 0..3` がアクティブ host を巻き添えに切断する「全切断キー」と化していた (副作用)。診断ミスの根: 旧 README 注記「4プロファイル + 1スプリット接続（プロファイル数+1が正しい設定）」は `BT_MAX_PAIRED=5` の制約を正しく述べていたが、〈Phantom Connection Banishment〉で 5 マクロ `bt_solo_0..4` を投入した際に Kconfig 側の整合を取らず profile 4 をオーファン化させた。ZMK 公式の split central 既定値 `app/src/split/bluetooth/Kconfig.defaults` (`BT_MAX_CONN=6` / `BT_MAX_PAIRED=6`) に追従して `Elucidator.conf` / `Dark_Repulser.conf` の両側を 5 → 6 へ昇華、左右同期方針 (〈Bilateral Sync Restoration II〉) も維持。これにより `ZMK_BLE_PROFILE_COUNT = 6 - 1 = 5` となり profile 0..4 全 5 枠が蘇生、`bt_solo_4` も正規動作。〈Phantom Connection Purge〉(2026-05-26 撤回) は「減らす」方向の介入で BLE 接続不能を引き起こしたが、本術式は「ZMK upstream 既定への追従 (増やす)」方向のため構造的に安全。`feature/fifth-profile-awakening` ブランチで PR 化、GHA build 通過確認後に実機検証 (5 host 全 paired → bt_solo_4 で切替確認) を経て main マージ予定。 |
| 2026-05-26 | 〈Phantom Connection Banishment〉— Mac↔Mac (M3Pro↔M4) 等の複数 BLE ホスト接続環境で時間経過と共に悪化するトラックボールカーソル遅延を、キーマップ behavior 層で封印。原因は ZMK 公式 docs (`keymaps/behaviors/bluetooth`) が明記する「A ZMK device may show as 'connected' on multiple hosts at the same time. ... only the host associated with the active profile will receive keystrokes」仕様 — 非アクティブ profile への BLE 接続が維持されたまま帯域を共有するため、HID 報告レートの高いトラックボール経路で帯域奪い合いが顕在化する (キータイピングでは目立たない非対称な症状)。修正: `config/keymap/20_macros.dtsi` に `bt_solo_0` 〜 `bt_solo_4` の 5 マクロを追加し、各々 `&bt BT_SEL N` 直後に他 4 profile への `&bt BT_DISC` を連射する構造とした (1 マクロあたり 5 binding、既定 wait-ms=40 で総処理時間 ≈ 200ms)。`config/keymap/layers/06_bluetooth.dtsi` の `&bt BT_SEL 0..4` を `&bt_solo_0..4` へ置換。これにより profile 切替時に他ホストへの能動的切断が走り、BLE 帯域の競合が解消される。各ホスト側は paired 状態が残るため後で対応する `&bt_solo_N` を押せば自動再接続。`CONFIG_BT_MAX_CONN=5` (プロファイル数+スプリット相方 1) は維持しており、〈Phantom Diagnosis Banishment〉(2026-05-26) で実証された「BT_MAX_CONN 削減 → BLE 接続不能」失敗の再来は構造的に回避。〈Phantom Connection Purge〉(同日初版・撤回) と同じ標的を Kconfig レベル (静的) ではなくキーマップ behavior レベル (動的) で討つ正規の対症療法であり、リポジトリの diagnostic 系譜「Purge 失敗 → Diagnosis Banishment ロールバック → Apple HID Interval Compat 単独投入 → Connection Banishment 本命」の到達点。`feature/phantom-connection-banishment` ブランチで PR 化、GHA build 通過確認後に実機検証 (Mac M3Pro ↔ Mac M4 往復) を経て main マージ予定。 |
| 2026-05-26 | 〈Apple HID Interval Compat〉— Mac/iPad でカーソルがカクつく問題への対応として、Apple 系 BLE (macOS/iPadOS/iOS) が `MIN_INT=MAX_INT=6` (7.5ms 固定要求) を範囲が狭すぎとして拒否しデフォルト ≈ 30ms に転落する仕様を回避。`BT_PERIPHERAL_PREF_MAX_INT` を 6 → 12 (15ms 上限) に緩和して 7.5〜15ms の範囲指定とし、Apple から最低 15ms を引き出す。Win/Android は引き続き 7.5ms 最速で交渉。〈Bilateral Sync Restoration II〉(2026-05-22) の方針通り左右両側を完全同期。**初版で同時投入を試みた `CONFIG_BT_MAX_CONN=5 → 2/1` 削減 (旧称〈Phantom Connection Purge〉) は実機で BLE 接続不能となり緊急ロールバック**: 5 スロット構成はプロファイル切替時の余裕枠として ZMK が必要としており、`BT_MAX_PAIRED=5` と対になる「プロファイル数 + スプリット相方 1」の正しい配分だった (README 旧記述「4プロファイル + 1スプリット接続（プロファイル数+1が正しい設定）」を見落とした診断ミス、commit `e4a8f18` → revert)。Mac↔iPad 往復で蓄積するカクツキの根本原因は別所 (IIR フィルタの状態累積 or Apple 側の独自挙動) の可能性が残るが、本コミットは間隔交渉の単一修正に絞って影響範囲を最小化。`feature/phantom-connection-purge` ブランチで PR 化、GHA build 通過と実機 BT 接続確認後に main マージ予定。 |
| 2026-05-26 | 〈Native Embodiment Dissolution〉— 実運用に至らなかった Tauri デスクトップ版〈Native Embodiment〉(Phase A〜D, 2026-05-10 初期化) を完全解体した儀式の記録。`src-tauri/` 全体（Cargo / Rust crate / Tauri 2.x config / icons / capabilities / gen / target 計 2.5GB）と `.github/workflows/tauri-build.yml`（macOS Universal / Windows / Linux 向け .dmg / .msi / .deb / .AppImage 自動ビルド CI）、`package.json` / `package-lock.json` / `node_modules/`（Tauri CLI 専用、editor 本体は esm.sh で CDN ロードのため依存ゼロ）を消去。`editor/live.js` から〈Tauri Native Bridge〉(`isTauri` / `tauriInvoke` / `tauriListen` / `showDevicePicker` / `connectBleTauri` 計 112 行)、`handleConnectBle` の Tauri 分岐 (L378-391)、init 内 runtime バッジ更新 (L1416-1428) を剪定。`editor/app.js` の `isTauri()` / `tauri-badge` 表示ロジック、`editor/index.html` の `[ Native Embodiment Active ]` バッジ span、`editor/live.html` の `runtime-badge` (web/tauri 二系統)・BLE Device Picker Modal、`editor/style.css` の `.tauri-badge` 全消去。`.gitignore` の Tauri / Node セクションも追従削除。Live Sync は **Web Bluetooth (Chrome/Edge) + Web Serial (USB-CDC ACM)** の二経路へ再収束。macOS で HID 接続中の Cardinal を Web Bluetooth で再選択できない既知制約は表面化するが、①OS Bluetooth 設定で一時切断 → Web Bluetooth、②USB ケーブル + Web Serial、のいずれでも編纂可能。Tauri 識別子 `com.cardinal-sys.cardinal-editor` および launchd PLIST_NAME は今回の解体に無関係（launchd は editor/ サーバ常駐用で独立）。〈Native Embodiment〉に関する歴史記録（2026-05-05 PoC / 2026-05-10 Phase A / 2026-05-14 Conduit Re-Forging / Eternal Wait Sealing）は本 SYSTEM LOG にそのまま温存し、術式の遍歴を証跡として残す。 |
| 2026-05-26 | 〈Noise Cancellation Re-Awakening〉— PMW3610 ドライバ pin を `60a0782` (cpi-layers のみ) → `35f2c40` (〈Noise Cancellation & Adaptive Precision〉実装 + device tree bindings) へ前進させ、IIR フィルタ (alpha=614 ≈ 0.6, *1024) を driver default 値で自動有効化し、トラックボール出力のジッターを除去する濾波器を蘇らせる。〈Adaptive Precision〉(speed-based-cpi) は driver default false により **意図的に無効** とし、過去 Run #25889602860 で BT 接続崩壊の主犯候補だった SPI レジスタ書換連発を回避。`60a0782..e2ef34c` の diff (`src/pmw3610.c` +52 / `src/pixart.h` +18 行) を読了し、IIR 部分は乗算 2 + 加算 2 + 除算 2 ≈ 6 命令の純粋な数学的後処理で BLE HID report のタイミングに影響しないと判定。`9491028` (2026-05-21) で投入し 34 分後に `f16c25f` の Zephyr 4.1 ボード検証エラー切り分け debug で消失したまま復元されていなかった〈Noise Cancellation〉のみを、副犯候補 speed-based-cpi を抜きにした安全構成で蘇らせる。`feature/iir-restoration` ブランチで PR 化、GHA build 通過確認後に実機 BT 安定検証を経て main マージ予定。50キー Administrator 側は本ブランチ動作確認後に同期申請（双子は同一ドライバ pin を共有するため非対称運用は禁忌）。 |
| 2026-05-26 | 〈Phantom Sigil Pruning II〉— 〈Phantom Sigil Pruning〉(2026-05-25) で README 表からは剪定したものの取り残されていた `keymap_drawer.yaml` の `raw_binding_map` から、`lt_to_layer_0` / `lt_mkp` / `mod_mkp` / `dragkey` / `g_shft` / `lm` の 6 エイリアスを剪定。これら dead code は `keymap.yaml` (draw-keymap.yml で自動再生成) で 0 回参照のため描画への実害はゼロ、純粋な残骸ラベルの除去。双子リポ（42キー Cardinal・50キー Administrator）で同時剪定。dead code 本体 (`config/keymap/30_enhance_armament_base.dtsi` の behavior 定義) は依代として温存。〈Phantom Sigil Pruning〉と合わせ、ドキュメント・描画ラベル両系統から幻影印璽が消滅した。 |
| 2026-05-25 | 〈Phantom Sigil Pruning〉— Hold-Tap Behavior Matrix から実装で完全に 0 usage となっていた `lt_mkp` / `mod_mkp` / `dragkey` の 3 行を剪定し、現役 `gesture_mo_kp` の 1 行に絞った。〈Handling Refine〉(2026-05-01) で導入された hold-tap チューニングが〈Handling Stabilize〉(2026-05-01) の home-row mod (`hm_l`/`hm_r`) 廃止後も「保持」のまま README 表に残留し、双子リポ（42キー Cardinal・50キー Administrator）共通の幻影印璽として漂っていた。dead code 本体 (`config/keymap/30_enhance_armament_base.dtsi` の behavior 定義) は将来再昇華に備えた依代として温存。剣士が手にする現役神器のみが矩形（マトリクス）に映る世界像へ復帰した。 |
| 2026-05-25 | 〈Pathname Sovereignty〉— 〈Sigil Vault Partition〉適用後も「Administrator Editor で `config/Administrator.json` が 404」という症状が継続したため、ブラウザの form autofill（再訪時に input value を復元する Chrome の挙動）が古い `Release_Recollection_Cardinal` を復元し続けている疑いを断つべく、URL pathname から repo を**直接導出**する〈Pathname Sovereignty〉を追加。`editor/app.js` に `deriveRepoFromUrl()` / `expectedRepo()` / `isRepoSovereign()` を新設し、`window.location.hostname.endsWith('.github.io')` の場合は `cardinal-sys/Release_Recollection_<エディタ名>` を URL から強制導出。state 初期値 / loadCredentials / handleAuth の全経路で sovereign repo を優先採用し、repo input は readonly 化＋title tooltip で固定理由を明示。localStorage に汚染された repo 値が残っていれば自動掃除。ローカル開発（localhost / file://）では従来通り input を尊重するため Tauri デスクトップ版や `python3 -m http.server` でも互換性維持。これにより GitHub Pages デプロイ版は **どんな漏れ込みでも URL が支配する**鉄則を獲得した。 |
| 2026-05-25 | 〈Sigil Vault Partition〉— Cardinal Editor (42キー版) と Administrator Editor (50キー版) が共通の `localStorage` キー (`cardinal_editor_repo` 等) を使っていたため、片方の `repo` 値がもう片方のセッションに漏出して GitHub API への fetch が 404 を返す混線を封印。`editor/app.js` の `STORAGE_KEYS` をエディタ識別子 (`__cardinal_42` / `__administrator_50`) で suffix 化し、PAT / repo / branch / remember 設定すべての記憶領域を分割。既存ユーザの利便のため `migrateLegacyCredentials()` を追加し、旧キーから PAT と Remember 設定だけは新キーへ昇華 (`repo`/`branch` は引き継がず混線源を断つ)。両エディタの `editor/app.js` に対称的な変更を施し、SAO 風には〈Sigil 保管庫〉を Cardinal Cardina と Administrator Quinella の名で隔壁分離した儀式に相当する。報告された症状は「Administrator Editor で `config/Administrator.keymap` 等が 404 になり編集できない」で、原因は localStorage に残っていた `cardinal-sys/Release_Recollection_Cardinal` を Administrator Editor が誤って参照していたこと。今後はエディタ切替時にも localStorage が干渉しない。 |
| 2026-05-25 | 〈Cardinal Sigil Crystallization〉— shield/keymap 識別子を `Release_Recollection` → `Cardinal` へ昇華、50キー側 `Administrator` と完全対称化した儀式の記録。Repo 名 `Release_Recollection_Cardinal` (総称＋固有名) はそのまま、内部 shield identifier だけを固有名 `Cardinal` に置換することで「Release Recollection 神器ファミリの Cardinal 型」という二層構造を顕現させた。手順は (a) `git mv` で 11 ファイル（`Release_Recollection.code-workspace` / `config/Release_Recollection.{json,keymap}` / `config/boards/shields/Release_Recollection/` ディレクトリ配下の 8 ファイル）を `Cardinal` 系列へ rename → (b) perl one-liner で 12 ファイルの内部参照（`Release_Recollection_Cardinal` repo 名と `/home/user/Release_Recollection` ローカル path を pattern で除外）を `Cardinal` へ統一。対象は `keymap.yaml` (zmk_keyboard) / `zephyr/module.yml` (name) / `config/Cardinal.zmk.yml` (id, name) / `Elucidator.overlay` & `Dark_Repulser.overlay` (#include) / `config/keymap/00_prelude.dtsi` (コメント) / `.github/workflows/draw-keymap.yml` (パス × 3) / `scripts/keymap_preview_server.py` (パス × 4) / `editor/app.js` (EDITABLE_PATHS + runtime refs 計 15 箇所) / `editor/live.html` (URL-encoded パス × 2) / `CLAUDE.md` (主要ファイル表 + 作業フロー) / `README.md` (主要ファイル表 3 行)。ZMK build matrix (`build.yaml`) は per-side shield (`Elucidator` / `Dark_Repulser`) を直接参照しているため build は影響なし、BLE 名 `CONFIG_ZMK_KEYBOARD_NAME="Elucidator"` も無関係で再ペアリング不要。Kconfig.defconfig / Kconfig.shield も Elucidator/Dark_Repulser symbol を使うため変更不要。`feature/cardinal-sigil-crystallization` ブランチで PR 化、GHA build 通過確認後に main へマージ。〈Sacred Name Ascension〉(2026-05-02) で〈Recollection〉→〈Release Recollection〉へ昇華した shield 名が、今回さらに固有 sigil〈Cardinal〉として結晶化。Cardinal が Administrator と並ぶ固有名として shield 層でも顕現した。 |
| 2026-05-25 | 〈Cardinal System Reawakening〉— `administ-rator`（最高司祭 Quinella の称号「Administrator」を hyphen sigil で封印した真名）を退け、Underworld 原典管理 AI〈Cardinal System〉の略号 `cardinal-sys` に GitHub username を再封名した儀式の記録。50キー版〈Administrator〉と並走する 42キー版 Cardinal を統括する account 名が Administrator 色を帯びていた「気持ち悪さ」を解消し、「Cardinal が原典・Administrator がその系列下の簒奪派閥」という Alicization 編本来の上下構造を account 階層にも反映。手順は (a) 〈Eincode Resurrection〉時の代替 account として温存されていた抜け殻 `cardinal-sys`（User ID 281190648、0 repos）を別名へ退避して name 枠を解放 → (b) `administ-rator` → `cardinal-sys` rename → (c) GitHub 自動 redirect (`administ-rator → cardinal-sys`) で旧 URL を保全。`config/west.yml`（remote 名と 2 project の remote）/ `Release_Recollection.zmk.yml`（URL）/ `Elucidator.conf`（コメント）/ `CLAUDE.md`（ドライバ repo パス + proxy URL 例 + ビルド確認コマンド 計 5 箇所）/ `.claude/settings.json`（Stop hook）/ `editor/index.html` `editor/app.js`（default repo input）/ `src-tauri/tauri.conf.json` `src-tauri/Cargo.toml`（identifier と authors）/ `scripts/install_launchd.sh` `uninstall_launchd.sh`（PLIST_NAME）/ `Colab_へようこそ.ipynb`（Colab badge URL）/ README `EQUIPPED MODULES` 表・GitHub Pages URL を新名へ追従、git remote URL も `cardinal-sys/Release_Recollection_Cardinal` に更新。Tauri identifier (`com.administ-rator.cardinal-editor` → `com.cardinal-sys.cardinal-editor`) と launchd PLIST_NAME も同期更新したため、既存インストール済みアプリは新 identifier 扱いとなり旧 launchd service は孤児化する点に留意（必要なら旧 service の手動 unload 推奨）。`.claude/settings.local.json` の jq gsub 履歴 allowlist は過去操作の承認記録として温存。account 名遍歴は eincode0 → cardinal-sys → eincode0 → administ-rator → **cardinal-sys (再)** で 5代目に到達、Quinella を打ち倒した Cardinal Cardina の再覚醒に擬えて〈Cardinal〉が真の管理者として帰還した。 |
| 2026-05-24 | 〈Cardinal Renaming〉— 50キー版〈Administrator〉新リポ建立に向けた前奏として、原典42キー版を `administ-rator/Release_Recollection` → `administ-rator/Release_Recollection_Cardinal` へ改名。自己参照 6 ファイル 10 行（CLAUDE.md / README.md / `.claude/settings.json` / `editor/app.js` / `editor/index.html` / `Release_Recollection.zmk.yml`）を新名へ追従。GitHub 自動リダイレクト・GHA build・GitHub Pages の整合確認済み。ZMK モジュール名・シールド名・本体名は内部識別子として保持。〈Administrator〉と〈Cardinal〉の名で 42キー版（原典）と 50キー版（進化形・簒奪者）の物語的対比構造を成立させる第一歩。 |
| 2026-05-23 | 〈Eincode Resurrection → Administrator Awakening〉— 凍結されていた旧アカウント `eincode0` が本日帰還し、即日 `administ-rator`（SAO 最高司祭 Quinella の称号「Administrator」をハイフン sigil で封印した真名）へ改名した二段儀式の記録。代替として運用していた `cardinal-sys` 配下 3 リポジトリ（`Release_Recollection` / `zmk-pmw3610-driver` / `zmk-mouse-gesture`）を GitHub Repository Transfer により eincode0 へ帰還させ、続いて GitHub username rename で `eincode0 → administ-rator` に改名。受け側 eincode0 の旧版 3 リポジトリは `*_legacy` に rename して ★/Issue/Fork を完全保全（rename 追従により現在は `administ-rator/*_legacy`）。redirect は `cardinal-sys → eincode0 → administ-rator` の二段重ねを GitHub が自動処理。`config/west.yml`（remote 名と 2 project の remote）/ `Release_Recollection.zmk.yml`（URL）/ `Elucidator.conf`（コメント）/ `CLAUDE.md`（4 箇所）/ `.claude/settings.json`（Stop hook）/ `editor/index.html` `editor/app.js`（default repo input）/ `src-tauri/tauri.conf.json` `src-tauri/Cargo.toml`（identifier と authors）/ `scripts/install_launchd.sh` `uninstall_launchd.sh`（PLIST_NAME）/ `Colab_へようこそ.ipynb`（Colab badge URL）の参照は `cardinal-sys → eincode0 → administ-rator` の二段書換を経て最終 `administ-rator` に統一。Tauri identifier (`com.cardinal-sys.cardinal-editor` → `com.administ-rator.cardinal-editor`) と launchd PLIST_NAME も同期更新したため、既存インストール済みアプリは新 identifier 扱いとなり旧 launchd service は孤児化する点に留意（必要なら旧 service の手動 unload 推奨）。過去 SYSTEM LOG 〈Eincode Residue Purge〉〈Sigil Realignment〉は当時の判断を記録した歴史としてそのまま温存。 |
| 2026-05-22 | 〈Sealing Breath〉— Cardinal Editor の SEALING パネル内で commit-message input（violet border）と SEAL & COMMIT button（violet gradient）が同系色＋ 8px の狭ギャップで密着して見える「被ってる」状態を封印。`editor/style.css` に `.seal-panel .form-row { margin-bottom: 14px; }` を surgical 追加し、SEALING パネル限定で呼吸を 8px → 14px へ拡張。他フォーム（auth-bar / key-edit-form 等）の `.form-row` には影響なし。1600×1000 viewport で `inputBottomToButtonTop: 14` を実機検証済み。 |
| 2026-05-22 | 〈Cardinal Sight Restoration〉— Cardinal Editor のタブバーで、アクティブタブが画面右の SEALING パネル境界に潜り込んで「被ってる」状態（タブ名 `00_default.dtsi` が `00_de…` で切れ、`×` 閉じボタン不可視）を封印。`editor/app.js::renderTabBar()` 末尾でアクティブタブ要素を保持し、`requestAnimationFrame` 内で `scrollIntoView({ block: 'nearest', inline: 'nearest' })` を発火、`overflow-x: auto` の tab-bar が必ずアクティブを可視範囲に巻き戻すよう整流。1400×900 viewport で `tabFullyContained: true` / `noOverlapWithRightbar: true` を実機検証済み。 |
| 2026-05-22 | 〈Phantom Synthesis Sealing〉— 孤児レイヤー `config/keymap/layers/17_snipe_scroll.dtsi`（〔Synthesis 17〕SNIPE_SCROLL）を完全撤去。`5b725cf`（2026-04-26）で「L17 を include すると BT 不接続が 5 回連続再現」を理由に意図的に neutralize されていた残骸で、`c0099ab` 以降は `&ht_arrows_alt 15 K` 経路により L17 不要の安定構成が確立されていた。今回の〈Cardinal System Audit II〉で `editor/app.js` の EDITABLE_PATHS にだけ残っていた参照も同時駆除。ドライバ側のスクロール emit 経路（コード 2000-2003）はそのまま温存され、将来別レイヤー番号で再挑戦する余地は引き続き保持。復活が必要なら `git show 5b725cf^:config/keymap/layers/17_snipe_scroll.dtsi` から取り出せる。 |
| 2026-05-22 | 〈Eincode Residue Purge〉— 〈Cardinal System Audit II〉で発掘した eincode0 残響の完全駆除。`.claude/settings.json` の Stop hook（Claude 終了時に最新ビルド status を表示する仕掛け）が `--repo eincode0/Release_Recollection` を叩いており、移管後は常に空応答だった実害バグを修正。CLAUDE.md 内部 3 箇所（ドライバリポジトリ表記、proxy URL 例示、ドライバ改修フロー）も cardinal-sys へ統一。 |
| 2026-05-22 | 〈Sigil Realignment〉— origin 移管（eincode0 → cardinal-sys）の残響を一掃。`Release_Recollection.zmk.yml` の URL、`Elucidator.conf` の "eincode0 alt driver" コメント、README `EQUIPPED MODULES` の `zmk-pmw3610-driver` / `zmk-mouse-gesture` モジュール名を cardinal-sys へ更新。Live Sync Conduit ステータス表の Step 3 を「未着手」→ ✅ に整合（SYSTEM LOG 既存記録と同期）。L5 SCROLL スケーラー表記 `1/2（半速）` → `1/1（1x = 等速）` に実態反映し、半速化したい場合の改修指針を併記。CLAUDE.md 末尾の重複 `## [ SYSTEM LOG ]` エントリ 1 件を整理、ビルド確認コマンドの origin も `eincode0` → `cardinal-sys` へ修正。 |
| 2026-05-22 | 〈Bilateral Sync Restoration II〉— `Dark_Repulser.conf` の `CONFIG_BT_PERIPHERAL_PREF_TIMEOUT` を 600 → 1000ms に同期。Elucidator (1000) と完全一致させ、左右非対称による再接続不安定を再封印。`CHARACTER PARAMETERS` テーブルも 600 → 1000 へ更新。〈Cardinal System Audit〉により Run #25889602860 ロールバック後の残存不整合として検出された案件への対応。 |
| 2026-05-14 | 〈Step 3 Full Parity〉— Cardinal Editor Live Sync Conduit を ZMK Studio 公式パリティへ昇華。`zmk-studio-messages` の proto を直接走査して未実装 RPC を 6 件特定し、`keymap.addLayer` / `removeLayer` / `moveLayer` / `restoreLayer` / `core.resetSettings` / `keymap.discardChanges` を全実装。Notification 購読 (`core.lockStateChanged` / `keymap.unsavedChangesStatusChanged`) を読み取り、🔒 LOCKED / ✱ UNSAVED バッジを UI に常時反映。各レイヤー summary に `↑ ↓ ↺ ×` ボタン (移動・初期化・削除) を追加、MEMORY MATRIX 上部に `+ Add Layer / 💾 Save / ↻ Discard / ⚠ Factory Reset` ツールバーを設置。`core.unlock` RPC は ZMK Studio プロトコルに存在しないため、Locked 時は専用バナーで `&studio_unlock` バインドキー押下を促す。disconnect 時に notification reader を `cancel()` し reader 浮遊リーク (中度監査項目 #6) も同時に封印。 |
| 2026-05-14 | 〈Keymap Yaml Restoration〉— `keymap.yaml` を 779 行版（commit `229120b^`）に復元。Colab 経由の編纂で 778 行 → 5 行に縮退していたものを、神器の全 16 階層分の物理キー定義を取り戻して再封印。Visual Editor が「キー 1 個しか表示しない」状態の根本原因。 |
| 2026-05-14 | 〈Seven Sigil Sealing〉— Cardinal Editor Web 版の致命バグ 7 件を一括封印 ([PR #14](https://github.com/cardinal-sys/Release_Recollection/pull/14))。`parseDtsBlocks` をブレースバランス walker + コメント剥がし + 文字列リテラル対応に書き換え、ネストや `/* { */` で内容が静かに欠落する問題を解消。`parseCombosFile` を親ノード `combos { ... };` 対応に。GitHub PAT の保管を既定 sessionStorage 化（`[ Persist PAT across sessions ]` opt-in checkbox）、認証失敗時に自動消去。422 (non-fast-forward) 衝突時に明示エラー + 再同期案内。diff DP 上限を 100k → 1M cell、`Int16Array` でメモリ削減、fallback 経路には警告バナー。`connect-ble-all-btn` の inline `display:none` を撤去し `.hidden` 一本化。実 `10_combos.dtsi`（14 件）/ `20_macros.dtsi` / `30_enhance_armament_base.dtsi` / `40_sharp_nail.dtsi` で round-trip identical 検証済み。 |
| 2026-05-14 | 〈Eternal Wait Sealing〉— Tauri 版 BLE の `wait_available()` が macOS 上で Bluetooth 権限未許可時に永久 hang する問題に timeout 5 秒を設定。`connected_devices_with_services` にも 3 秒 timeout、`scan` 失敗時は graceful degradation。〈Web版に専念〉決定により Tauri 版は当面凍結（コードは main に残置）。 |
| 2026-05-14 | 〈Conduit Re-Forging〉— Tauri 版 BLE 実装を btleplug → bluest 0.6 に移行 ([PR #13](https://github.com/cardinal-sys/Release_Recollection/pull/13))。btleplug 0.11 が macOS で `retrieveConnectedPeripherals(withServices:)` を呼ばないため HID 接続中の Release Recollection を検出できなかった構造的制約を回避。bluest は `connected_devices_with_services` を正式サポート。v0.1.6 として 3 プラットフォーム build success。release.yml に `permissions: contents: write` を追加し ZMK firmware release upload の常時失敗も修正。 |
| 2026-05-05 | 〈Live Sync Conduit PoC〉— Cardinal Editor に Phase 2 Step 2 として `editor/live.html` を追加。`@zmkfirmware/zmk-studio-ts-client@0.0.18` を esm.sh 経由でビルド不要に組み込み、公式 ZMK Studio と同じ GATT Service UUID（`00000000-0196-6107-c967-c5cfb1c2482a`）で Web Bluetooth 接続する。Connect / Disconnect / Probe ボタン、接続状態インジケータ（pulse 演出）、デバイス情報表示、System Log を実装。実 RPC リクエスト発行は Step 3 で実装予定。Cardinal Editor 本体（`index.html`）の右上に⚡Live Sync ナビゲーションリンクも追加。 |
| 2026-05-10 | 〈Native Embodiment〉— Cardinal Editor の Tauri デスクトップ版を初期化（Phase A）。`src-tauri/` ディレクトリに Tauri 2.x の設定ファイル一式（`Cargo.toml` / `tauri.conf.json` / `src/main.rs` / `src/lib.rs` / `capabilities/default.json`）と placeholder アイコンを配置。`package.json` に `tauri:dev` / `tauri:build` スクリプトを追加。OS ネイティブ Bluetooth API への切替を Phase B 以降で実装予定。これにより Web Bluetooth の HID 接続中見えない制約を突破可能になる。 |
| 2026-05-07 | 〈Cardinal Conduit Anchor〉— Cardinal Editor + Live Sync Conduit の常時利用化を実現。`.github/workflows/deploy-editor.yml` で `editor/` を GitHub Pages へ自動デプロイし、HTTPS の固定 URL（`https://cardinal-sys.github.io/Release_Recollection/live.html`）で実機接続が可能に。さらに `scripts/install_launchd.sh` で macOS launchd によるローカルサーバー常駐化（`http://localhost:3001`）にも対応。preview server を都度起動せずとも、ブックマーク 1 クリックで開ける運用に。 |
| 2026-05-05 | 〈Live Sync Conduit Activation〉— Elucidator.conf で `CONFIG_ZMK_STUDIO=y` を有効化、`CONFIG_ZMK_STUDIO_LOCKING=n` でパスワード解除。これにより公式 zmk.studio から Web Bluetooth/USB 経由でキーマップをライブ書換可能となる（再ビルド不要）。central 側（Elucidator）にのみ設定追加、peripheral（Dark_Repulser）は変更なし。Phase 2 として Cardinal Editor へのライブ接続統合を予定。 |
| 2026-05-05 | 〈Modifier Stratification〉— Memory Rewrite フォームに修飾キー独立トグルを追加。`Sft` / `Ctl` / `Alt` / `Gui` をチップ式チェックボックスで個別選択でき、トグル状態は対象フィールド（Tap / Hold）の値に `Sft+Ctl+TAB` 形式で自動結合される。既存値の修飾キープレフィックス（`Sft+TAB` `Gui+A` 等）も `splitModifiers()` でパースして UI に反映する双方向同期。ターゲット切替時はそのフィールドの修飾キー状態に同期。 |
| 2026-05-05 | 〈Sword Skill Selector〉— Cardinal Editor の Memory Rewrite フォームに Quick Pick 機構を追加。レイヤー / 修飾キー / 文字 / 数字 / F1-F24 / 矢印 / 特殊キー / 記号 / ZMK behavior / **剣技 (Sword Skills)** / 使用中の値 の 11 カテゴリから値を選択可能とした。剣技カテゴリには 8 神器 × 4 方向 = 32 種の `&gE_up` 〜 `&gW_right` 全 mod-morph behavior を網羅。`<datalist>` によるオートコンプリートも併設。さらに `<Auto-Sealing>` として、起動時に localStorage に PAT があれば自動認証する挙動を追加。 |
| 2026-05-05 | 〈Physical Layout Manifestation〉— Cardinal Editor の Visual Editor を `keymap.svg` 同等の左右分割物理レイアウト表示に進化。`config/Release_Recollection.json` の座標（x/y/w/h/r/rx/ry）を読み取り、各キーを `position: absolute` + `transform: rotate()` で正確に配置。親指列の回転（`r:9` `r:20` `r:-10` `r:-20`）も忠実に再現。flat grid からの fallback も維持。 |
| 2026-05-05 | 〈Cardinal Editor Resurrection〉— Web 記憶書換術式を `editor/` に復活。GitHub PAT 認証 + Tree API による複数ファイル一括コミット（〈Sealing〉）対応。CodeMirror 5 で DTS / YAML / JSON / overlay / conf を構文ハイライト編纂、`keymap.yaml` には Visual Editor（レイヤー切替タブ + キーグリッド クリック編纂）を併設。編纂対象は `config/keymap/` 全域・コンボ・マクロ・ジェスチャー・shield 設定・west.yml まで包括する完全制御権を解放。`scripts/cardinal_editor_server.py` で `python3 -m http.server 3001 --directory editor` 相当のローカル展開を簡略化。 |
| 2026-05-05 | 〈Sign Expansion〉— [ Synthesis 02 ] SIGN レイヤーの空きスロット（Row 0-2 の `&trans`）を全充填。ESC ホールドタップ時の左手アクセス可動域を優先し、Row 0 Col 0 に `%`、Row 1 中央 Col 5-6 に `/` `=`、Row 2 中央 Col 5-6 に `+` `*`、Row 2 左 Col 1/3/4 に `¥` `.` `,` を配置。新規8記号（`%` `/` `=` `+` `*` `¥` `.` `,`）で空き完全閉殻。`¥` は `&kp LA(Y)` で Mac US配列の Option+Y 入力に対応。`^` は使用頻度低により今回除外。Row 3 親指列はデフォルト修飾キー透過のため `&trans` 維持。 |
| 2026-05-02 | 〈Sacred Name Ascension〉— shield・keymap・behavior モジュール群を 〈Recollection〉 → 〈Release Recollection〉 へ昇華。`config/Recollection.keymap` → `config/Release_Recollection.keymap`、shield ディレクトリ `Recollection/` → `Release_Recollection/`、内部 dtsi/zmk.yml/module.yml の id/name も同名で統一。武装制御系 behavior を 〈Enhance Armament〉 名義で再編し、`30_behaviors_base.dtsi` → `30_enhance_armament_base.dtsi`、`31_behaviors_layers.dtsi` → `31_enhance_armament_layers.dtsi`。新規 `35_enhance_armament.dtsi` を拡張術式の依代として確保。神器の真名（Release Recollection）と武装完全支配術（Enhance Armament）が階位通り整合した。 |
| 2026-05-02 | 〈Sign Rename〉— [ Synthesis 02 ] のレイヤー名を `ARROW_SIGN` → `SIGN` へ改名。〈Sign Reforge〉で記号入力専用に再構築済みのため、旧名「ARROW」の名残を払拭しシンプルな名称へ統一。レイヤー番号・バインドは据え置き、定義ファイルも `02_arrow_sign.dtsi` → `02_sign.dtsi` に同時リネーム。 |
| 2026-05-01 | 〈Timeout Re-extend〉— `CONFIG_BT_PERIPHERAL_PREF_TIMEOUT` を 600 → 1000 に再延長。〈BLE Tuning Revert〉で 600ms に戻していたが再度 1000ms へ。 |
| 2026-05-01 | 〈Inertia Smooth〉— L5 SCROLL の慣性更新頻度を倍増。`scroll-inertia-tick-ms` を `<8>` → `<4>` に変更（125Hz → 250Hz）。慣性スクロール時のフレーム更新が滑らかになり、ゆっくり減衰する局面の段付き感が軽減される。CPU/BLE 負荷は約2倍に増えるが軽微。違和感が出れば `<6>` 〜 `<8>` に戻して再調整する想定。 |
| 2026-05-01 | 〈Edit Conjure〉— [ Synthesis 03 ] NUM の左手を編集ショートカット用に再配置。⌘A/X/C/V（選択・カット・コピー・ペースト）、⌘Z/Y（Undo/Redo）、^⌥V、⌘↑3、⌘↑4（スクリーンショット）、END を配置。右手のテンキーは現状維持。 |
| 2026-05-01 | 〈Sign Reforge〉— [ Synthesis 02 ] ARROW_SIGN を記号入力レイヤーへ再構築。矢印・選択系バインドを削除し、左手に `! # $ &` `" ' ` ?` `\|`、右手に `[ ] { } ~` `( ) - @ ;` `< > _ \\ :` を配置。左手 2 行目 1 列目に `&mt LSHIFT TAB`、3 行目 1 列目に `&kp LSHIFT` を配置。 |
| 2026-05-01 | 〈Handling Stabilize〉— home-row mod（hm_l/hm_r）を削除。hold-tap behavior チューニング（lt_mkp/mod_mkp の balanced + require-prior-idle）は保持。BLE接続タイムアウト = 600ms。 |
| 2026-05-01 | 〈BLE Tuning Revert〉— ホスト向け接続タイムアウトを 1000ms → 600ms に復帰。〈Handling Refine〉での延長により無線接続が不安定になった問題に対応。 |
| 2026-05-01 | 〈Scroll Refine〉— トラックボール L5 SCROLL レイヤーのゆっくり回転反応改善。scroll-accel-threshold を <30> → <0> に変更し、速度による足切りを廃止。ゆっくりしたスクロール入力でも確実に反応するよう調整。 |
| 2026-05-01 | 〈Handling Refine〉— hold-tap behavior チューニング：lt_mkp/mod_mkp に balanced + require-prior-idle を追加。home-row mod（hm_l/hm_r）実装、デフォルトレイヤーの &mt を置き換え。BLE接続タイムアウト延長（600 → 1000ms）。 |
| 2026-05-01 | コンボ再構築：scrl_up/scrl_down → window_close/window_min、新規 app_quit（P+マイナス）追加 |


Edited by Google Colab AI