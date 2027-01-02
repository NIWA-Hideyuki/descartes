# webui Library

A small Streamlit-like web UI library for the Descartes language.  On every
interaction the whole app predicate is called again and the page is re-rendered.
The HTTP server is the existing `::sys <httpd>`; the library adds widgets,
session state and form handling as Descartes predicates.  webui is built into
descartes: the `webui_*` predicates are loaded into the main program module
automatically on first use (no `<load>` needed).

## Usage

```
<webui_app>
    <webui_title "Counter">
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

Run:

```
$ ./descartes example/webui-demo
```

Open `http://127.0.0.1:8080/`.  Ctrl-C stops the server.

Notes:

- Define `<webui_app>` before the `<webui_serve>` query: the library handler
  calls `<webui_app>` in the same module.
- Predicate names starting with `webui_` are reserved for the library.

## How it works

- Every `GET /` calls `<webui_app>`.  Widget predicates append HTML to a
  per-request output buffer and return their current value.
- All widgets live in one `<form method="post" action="/event">`.  A button
  click (field `_webui_btn`) or an input change posts the form; the server
  stores the form values in the session, then answers 303 to `/`
  (POST-Redirect-GET).  A button click is valid for one render only and is
  consumed after that render.
- The session is identified by the `wx_sid` cookie (HttpOnly, SameSite=Lax) and
  its state is kept in the Descartes database (assert/retract) inside the worker
  process.  With `workers` > 1 the state is not shared between workers (the
  default is workers=1).
- `/webui.css` and `/webui.js` are served by the library.  The small script
  only auto-submits the form 350 ms after a change; without JavaScript the form
  still works with button clicks and Enter (a hidden default submit button is
  placed first in the form).
- All output is HTML-escaped; use `<webui_html>` only for trusted raw HTML.
- The default listen address is `127.0.0.1`.

## Widget predicates

| Predicate | Meaning |
|-----------|---------|
| `<webui_title #text>` | h1; also sets the browser page title (last call wins) |
| `<webui_heading #text>` | h2 |
| `<webui_subheading #text>` | h3 |
| `<webui_text #content>` | paragraph; `#content` is a string or a list for `<concat>` |
| `<webui_html #html>` | raw HTML, not escaped (trusted content only) |
| `<webui_separator>` | horizontal rule |
| `<webui_link #href #label>` | link |
| `<webui_code #text>` | monospace block |
| `<webui_input #key #label #default #val>` | text input; `#val` is the current string |
| `<webui_textarea #key #label #default #val>` | multi-line input |
| `<webui_number #key #label #default #val>` | integer input; `#val` is an integer (invalid, empty or 19+ digits -> `#default`) |
| `<webui_checkbox #key #label #default #val>` | checkbox; `#val` is 1 or 0 |
| `<webui_select #key #label #options #default #val>` | select; `#options` is a list of values or `(value label)` pairs; a posted value not in the options falls back to `#default` |
| `<webui_slider #key #label #min #max #default #val>` | range input; `#val` is an integer clamped to min..max |
| `<webui_button #key #label #clicked>` | submit button; `#clicked` is 1 only on the rerun caused by clicking it |
| `<webui_table #header #rows>` | table; `#header` is a list of cells or `()`, `#rows` is a list of row lists |

Input widgets read and write the session variable named by `#key`.  Use simple
names (letters/digits) and do not use `_webui_btn`.

## Session state

| Predicate | Meaning |
|-----------|---------|
| `<webui_session_get #key #default #val>` | read a session variable, or `#default` |
| `<webui_session_set #key #val>` | write a session variable |

Submitted widget values are stored as strings.  For arithmetic use the values
returned by `webui_number` / `webui_slider`, or convert with `#val = #str + 0`.

## Server entry point

| Predicate | Meaning |
|-----------|---------|
| `<webui_serve #port>` | listen on `127.0.0.1:#port` |
| `<webui_serve #port #options>` | pass `#options` to `::sys <httpd>` |

`#options` uses the `<httpd>` OPTIONS format, e.g.
`(("bind" "0.0.0.0") ("workers" 2) ("timeout" 30))`.

## Security

- All output is escaped with `<htmlescape>` (text and attribute values).  Only
  `<webui_html>` (raw HTML) and `<webui_link #href #label>` (URL) are not
  escaped; pass only trusted values to them.
- The session cookie is `SameSite=Lax`, so cross-site POSTs do not carry it
  (there is no CSRF token).  `GET /` never changes state.
- Responses send `X-Content-Type-Options: nosniff`; the HTML page also sends
  `X-Frame-Options: SAMEORIGIN`.  No CSP is sent so that apps may use inline
  attributes in `webui_html`.
- Values are validated on the server: integers are 1..18 digit strings, a
  select value not in the options falls back to the default, and a slider
  value is clamped to min..max.
- Malformed form fields (invalid percent escapes such as `%00`, or a field
  with more than 64 `=` parts) are skipped; the remaining fields still apply.
- `wx_sid` must be a 1..32 digit string; any other cookie value is ignored
  (GET starts a new session, POST returns 400).
- To bound the worker time, a POST body over 128KB (131072 bytes) or a form
  with more than 256 fields has all its fields ignored (it still redirects
  to `/`).

## Form value decoding

`+` in `application/x-www-form-urlencoded` is converted to a space before
`<urldecode>`.  Ordinary values (no leading/trailing/repeated `+`) are
restored exactly.  Only a value longer than 4096 characters that has leading,
trailing or consecutive `+` has runs of spaces collapsed to one space (a
per-character scan of a huge value would block the worker).  Values without
`+` are passed through unchanged.

## Limitations

- Connections are handled one at a time per worker process; concurrency is
  limited by `workers`.
- Session state lives in the worker process memory (lost on restart, never
  swept); there is no authentication.  `wx_sid` comes from `<random>`, is
  guessable and has no `Secure` flag.  When exposing the server, terminate TLS
  and authenticate in a reverse proxy and restrict the listen address with the
  `bind` option.
- `<webui_html>` and `<webui_link #href #label>` do not escape; never pass user
  input to them.
- The `<http>` client returns only after the full response is read, so LLM
  token streaming from an upstream API is not possible; emit SSE yourself with
  `<httpstreamsend>` if needed.
- No multipart/form-data uploads and no binary (NUL-containing) responses.

## Tests

`test.d/webui_test.py` is the integration test (72 checks; run by `make` in
`test.d`).
