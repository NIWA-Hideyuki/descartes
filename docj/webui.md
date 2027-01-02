# webui ライブラリ

Streamlit のような「操作するたびに画面全体を再実行して描き直す」Web UI を
デカルト言語で書くための小さいライブラリです。HTTP サーバは `::sys <httpd>`
をそのまま使い、ウィジェット、セッション状態、フォーム処理を述語で提供します。
webui は descartes 本体に組み込まれています。`webui_*` 述語は最初に使われた
ときにメインのプログラムモジュールへ自動ロードされます（`<load>` は不要）。

## 使い方

```
<webui_app>
    <webui_title "カウンタ">
    <webui_button "inc" "+1" #clicked>
    <webui_session_get "count" 0 #count>
    ( <is #clicked 1>
      <#next = #count + 1>
      <webui_session_set "count" #next>
      <is #shown #next>
    | <is #shown #count> )
    <webui_text ("count = " #shown)>
    ;

? <webui_serve 8080>;
```

実行例:

```
$ ./descartes example/webui-demo
```

ブラウザで `http://127.0.0.1:8080/` を開きます。Ctrl-C で終了します。

注意:

- `<webui_app>` は `<webui_serve>` の問い合わせより前に定義してください。
  ライブラリのハンドラが同じモジュールの `<webui_app>` を呼び出します。
- `webui_` で始まる述語名はライブラリ用に予約されています。

## 動作

- `GET /` ごとに `<webui_app>` を呼びます（再実行モデル）。ウィジェット述語は
  HTML をその場で出力バッファに追記し、現在値を返します。
- すべてのウィジェットは 1 つの `<form method="post" action="/event">` に入り、
  ボタン（`_webui_btn`）または入力欄の変更で `POST /event` します。
  サーバはフォーム値でセッション変数を更新し、303 で `/` に戻します
  （POST-Redirect-GET）。これにより再読み込みで再送信されません。
  ボタンのクリックは 1 回だけ有効で、次の GET の描画後に消費されます。
- セッションは Cookie `wx_sid`（HttpOnly, SameSite=Lax）で識別し、状態は
  descartes のデータベース（assert/retract）に保持します。サーバのワーカー
  プロセス単位なので、`workers` を 2 以上にするとワーカー間で状態は共有
  されません（既定は workers=1）。
- 画面は `/webui.css` と `/webui.js` を内蔵で配信します。JS は入力欄の
  変更時の自動送信（350ms 後に submit）だけを行う小さなものです。JS が
  なくてもフォーム送信と「Enter」（隠しの既定ボタン）で動作します。
- 出力はすべて `<htmlescape>` されます。生の HTML を出したいときだけ
  `<webui_html>` を使ってください。
- 既定の待受けは `127.0.0.1` です。

## ウィジェット述語

| 述語 | 説明 |
|------|------|
| `<webui_title #text>` | 見出し(h1)。ブラウザのページタイトルにもなる（複数回呼ぶと最後が有効） |
| `<webui_heading #text>` | 見出し(h2) |
| `<webui_subheading #text>` | 見出し(h3) |
| `<webui_text #content>` | 段落。`#content` は文字列または `<concat>` 用のリスト |
| `<webui_html #html>` | 生 HTML（エスケープしない。信頼できる内容のみ） |
| `<webui_separator>` | 水平線 |
| `<webui_link #href #label>` | リンク |
| `<webui_code #text>` | 等幅コード表示 |
| `<webui_input #key #label #default #val>` | テキスト入力。`#val` は現在値（文字列） |
| `<webui_textarea #key #label #default #val>` | 複数行入力 |
| `<webui_number #key #label #default #val>` | 整数入力。`#val` は整数（不正値・空・19 桁以上は `#default`） |
| `<webui_checkbox #key #label #default #val>` | チェックボックス。`#val` は 1/0 |
| `<webui_select #key #label #options #default #val>` | 選択。`#options` は値のリスト、または `(値 表示名)` のリスト。選択肢にない送信値は `#default` に戻す |
| `<webui_slider #key #label #min #max #default #val>` | スライダー。`#val` は min〜max に丸めた整数 |
| `<webui_button #key #label #clicked>` | 送信ボタン。そのボタンで起きた再実行のとき `#clicked` が 1、それ以外 0 |
| `<webui_table #header #rows>` | 表。`#header` は見出しのリスト（`()` でなし）、`#rows` は行のリスト |

入力系ウィジェットは `#key` と同じ名前のセッション変数を読み書きします。
`#key` は `_webui_btn` 以外の単純な名前（英数字など）にしてください。

## セッション状態

| 述語 | 説明 |
|------|------|
| `<webui_session_get #key #default #val>` | セッション変数を取得。未設定なら `#default` |
| `<webui_session_set #key #val>` | セッション変数を設定 |

ウィジェットの送信値は文字列で保存されます。数値を扱うときは
`webui_number` / `webui_slider` の返り値を使うか、`#val = #str + 0` のように
数値へ変換してください。

## 起動

| 述語 | 説明 |
|------|------|
| `<webui_serve #port>` | `127.0.0.1:#port` で待受け |
| `<webui_serve #port #options>` | `#options` を `::sys <httpd>` にそのまま渡す |

`#options` は `<httpd>` の OPTIONS と同じ形式です（例:
`(("bind" "0.0.0.0") ("workers" 2) ("timeout" 30))`）。

## セキュリティ

- 出力はすべて `<htmlescape>` で属性値・テキストをエスケープします。生 HTML を
  出す `<webui_html>` と、URL をそのまま埋め込む `<webui_link>` だけは
  エスケープしないので、信頼できる値だけを渡してください。
- フォーム送信は `SameSite=Lax` の Cookie を使うため、クロスサイトからの
  POST には Cookie が付きません（CSRF トークンはありません）。`GET /` は
  状態を変更しません。
- レスポンスには `X-Content-Type-Options: nosniff`、HTML ページには
  `X-Frame-Options: SAMEORIGIN` を付けます。CSP は付けません
  （`webui_html` でアプリがインライン要素を書けるようにするため）。
- 数値・選択・スライダーの値はサーバ側で検証します: 整数は 18 桁までの
  数字列のみ、選択肢にない select 値は default、スライダーは min〜max に
  丸めます。
- Cookie の `wx_sid` は 1〜32 桁の数字列だけを受け付けます。それ以外の値は
  無視し、GET では新しいセッションを発行、POST では 400 を返します。
- 不正なフォームフィールド（%00 などの不正なパーセント列、`=` が 64 個を
  超えるフィールド）はスキップし、残りのフィールドは適用します。

## フォーム値のデコード

`application/x-www-form-urlencoded` の `+` を空白に直してから
`<urldecode>` します。通常の値（`+` が先頭・末尾でなく連続もしない）は
正確に復元します。4096 文字を超える値で先頭/末尾/連続の `+` がある場合だけ、
連続する空白を 1 つに畳みます（巨大な値を 1 文字ずつ走査すると
ワーカーを塞ぐため）。`+` を含まない値はそのまま通します。

## フォームの上限

ワーカーを塞ぐ巨大な POST を防ぐため、次の上限があります。

- 本文が 128KB (131072 バイト) を超える POST はフィールドを適用しません。
- フィールド数が 256 を超えるフォームはフィールドを適用しません。
- どちらも 303 で `/` に戻ります（エラーにはしません）。
- 1 フィールドの値に `=` が 64 個を超える場合や、`%00` などの不正な
  パーセント列を含むフィールドはスキップし、残りのフィールドは適用します。

## 制限

- ハンドラは `workers` 個のプロセスで順番に処理されます。同時接続数は
  ワーカー数に比例します。
- セッション変数はワーカープロセス内のメモリにだけ存在し、再起動で消えます。
  古いセッションの掃除もありません。ログインや認証はありません。
  Cookie の `wx_sid` は `<random>` で作る推測可能な値で、`Secure` 属性は
  付きません。公開するときは TLS 終端と認証をリバースプロキシ側に置き、
  待受けは `bind` オプションで絞ってください。
- `<webui_html>` と `<webui_link #href #label>` はエスケープしません。
  ユーザー入力をそのまま渡さないでください。
- 上流 HTTP を呼ぶ `<http>` は応答を最後まで読んでから返るため、LLM の
  トークン逐次配信はできません。逐次表示したい場合は `sleep` で区切って
  `<httpstreamsend>` を使う自前の SSE を併用してください。
- アップロード（multipart/form-data）とバイナリ応答（NUL を含むデータ）は
  扱えません。

## テスト

`test.d/webui_test.py` が統合テストです（72 チェック。`test.d` で `make` すると実行）。
