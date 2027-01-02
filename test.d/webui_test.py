#!/usr/bin/env python3
"""Integration test for the webui library (run from test.d).

The webui library is built into descartes (no <load>); this test starts
programs that use it and drives them over HTTP like a browser: cookies,
form POSTs, redirects.
"""
import os
import re
import signal
import socket
import subprocess
import sys
import tempfile
import time
import urllib.parse

HERE = os.path.dirname(os.path.abspath(__file__))
_default_descartes = os.path.join(HERE, "..", "descartes")
if os.name == "nt" and os.path.exists(_default_descartes + ".exe"):
    _default_descartes += ".exe"
DESCARTES = os.environ.get("DESCARTES_BIN", _default_descartes)

failures = 0
checks = 0


def check(name, cond, detail=""):
    global failures, checks
    checks += 1
    if not cond:
        failures += 1
        print("webui_test NG: %s %r" % (name, detail))


def free_port():
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    p = s.getsockname()[1]
    s.close()
    return p


def wait_port(port, timeout=10):
    t0 = time.time()
    while time.time() - t0 < timeout:
        try:
            s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            s.settimeout(0.5)
            s.connect(("127.0.0.1", port))
            s.close()
            return True
        except OSError:
            time.sleep(0.05)
    return False


def start(prog):
    kwargs = {}
    if os.name == "nt":
        kwargs["creationflags"] = subprocess.CREATE_NEW_PROCESS_GROUP
    return subprocess.Popen([DESCARTES, prog], cwd=HERE,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                            **kwargs)


def stop(p):
    if p.poll() is None:
        if os.name == "nt":
            p.terminate()
        else:
            p.send_signal(signal.SIGINT)
        try:
            p.wait(timeout=5)
        except subprocess.TimeoutExpired:
            p.kill()
            p.wait()
    p.stdout.close()
    p.stderr.close()


def http(port, method, path, cookie=None, body=None, timeout=5):
    """Raw HTTP/1.1 request; returns (status, headers, text)."""
    s = socket.create_connection(("127.0.0.1", port), timeout=timeout)
    s.settimeout(timeout)
    hdr = "%s %s HTTP/1.1\r\nHost: 127.0.0.1:%d\r\n" % (method, path, port)
    if cookie:
        hdr += "Cookie: wx_sid=%s\r\n" % cookie
    data = b"" if body is None else body.encode("utf-8")
    if body is not None:
        hdr += "Content-Length: %d\r\n" % len(data)
        hdr += "Content-Type: application/x-www-form-urlencoded\r\n"
    hdr += "Connection: close\r\n\r\n"
    s.sendall(hdr.encode("ascii") + data)
    out = b""
    while True:
        try:
            c = s.recv(4096)
        except socket.timeout:
            break
        if not c:
            break
        out += c
    s.close()
    head, _, bodyb = out.partition(b"\r\n\r\n")
    lines = head.decode("latin-1").split("\r\n")
    status = 0
    if lines and lines[0].startswith("HTTP/"):
        status = int(lines[0].split()[1])
    headers = {}
    for ln in lines[1:]:
        k, _, v = ln.partition(":")
        headers.setdefault(k.strip().lower(), []).append(v.strip())
    return status, headers, bodyb.decode("utf-8", "replace")


class Client:
    """Tiny browser emulation: remembers the wx_sid cookie."""

    def __init__(self, port):
        self.port = port
        self.sid = None

    def req(self, method, path, body=None):
        st, hdrs, text = http(self.port, method, path,
                              cookie=self.sid, body=body)
        for sc in hdrs.get("set-cookie", []):
            m = re.search(r"wx_sid=([^;]+)", sc)
            if m:
                self.sid = m.group(1)
        return st, hdrs, text

    def get(self, path="/"):
        return self.req("GET", path)

    def post(self, data):
        return self.req("POST", "/event", data)


APP = """<webui_app>
    <webui_title "Test App">
    <webui_button "inc" "Inc" #inc>
    <webui_button "reset" "Reset" #reset>
    <webui_session_get "count" 0 #count>
    (
      <is #inc 1>
      <#shown = #count + 1>
      <webui_session_set "count" #shown>
    |
      <is #reset 1>
      <is #shown 0>
      <webui_session_set "count" 0>
    |
      <is #shown #count>
    )
    <webui_input "name" "Name" "anon" #name>
    <webui_number "num" "Num" 5 #num>
    <webui_checkbox "flag" "Flag" 0 #flag>
    <webui_select "color" "Color" ("red" "green" ("blue" "Blue")) "green" #color>
    <webui_slider "size" "Size" 10 40 20 #size>
    <webui_textarea "note" "Note" "" #note>
    <webui_text ("count=" #shown " num=" #num " flag=" #flag " color=" #color " size=" #size " name=" #name " end")>
    <webui_text ("NOTE[" #note "]")>
    <webui_table ("col1" "col2") ((#name #note) (1 2))>
    ;
? <webui_serve %d>;
"""

NOAPP = """? <webui_serve %d>;
"""

OPTS = """<webui_app>
    <webui_title "Opts">
    <webui_text "ok">
    ;
? <webui_serve %d (("bind" "127.0.0.1") ("max-body" 4096))>;
"""


def show_count(client):
    st, hdrs, text = client.get()
    m = re.search(r"count=(\d+) ", text)
    return st, (int(m.group(1)) if m else None), text


def main():
    tmp = tempfile.mkdtemp(prefix="webui_test_")
    try:
        port = free_port()
        prog = os.path.join(tmp, "app.car")
        with open(prog, "w", newline="\n") as f:
            f.write(APP % port)
        srv = start(prog)
        try:
            check("server starts", wait_port(port))
            c = Client(port)

            # --- initial page, cookie, assets
            st, hdrs, text = c.get()
            check("GET / 200", st == 200, st)
            check("GET / sets cookie",
                  "set-cookie" in hdrs and c.sid is not None, hdrs)
            sc = " ".join(hdrs.get("set-cookie", []))
            check("cookie is HttpOnly and SameSite=Lax",
                  "HttpOnly" in sc and "SameSite=Lax" in sc, sc)
            check("page has form action /event",
                  'action="/event"' in text and 'id="webui-form"' in text, text[:200])
            check("initial count 0", "count=0 " in text, text[:200])
            check("initial widget defaults",
                  'value="anon"' in text and 'value="5"' in text
                  and '<option value="green" selected>' in text
                  and 'value="20"' in text, text)
            check("widgets have names",
                  'name="name"' in text and 'name="num"' in text
                  and 'name="flag"' in text and 'name="color"' in text
                  and 'name="size"' in text and 'name="note"' in text, "")
            check("checkbox has hidden 0 fallback",
                  '<input type="hidden" name="flag" value="0">' in text, "")
            check("page title from webui_title",
                  "<title>Test App</title>" in text, text[:200])
            check("table rendered",
                  '<table class="webui-table">' in text
                  and "<th>col1</th>" in text
                  and "<td>anon</td>" in text, "")
            check("default submit button is first in form",
                  text.find('class="webui-default"') < text.find('name="_webui_btn"'), "")

            # second GET reuses the cookie, no new Set-Cookie
            st2, hdrs2, _ = c.get()
            check("cookie reused", "set-cookie" not in hdrs2, hdrs2)

            # --- assets
            st, hdrs, css = c.get("/webui.css")
            check("CSS served", st == 200 and "text/css" in hdrs.get("content-type", [""])[0]
                  and len(css) > 500, (st, len(css)))
            st, hdrs, js = c.get("/webui.js")
            check("JS served", st == 200 and "javascript" in hdrs.get("content-type", [""])[0]
                  and "webui-form" in js, (st, js[:100]))
            st, _, _ = c.get("/no-such-path")
            check("unknown path 404", st == 404, st)

            # favicon is 204
            st, _, _ = c.get("/favicon.ico")
            check("favicon 204", st == 204, st)

            # --- POST without cookie
            st, _, _ = http(port, "POST", "/event", body="a=b")
            check("POST without cookie 400", st == 400, st)

            # --- button click (POST -> 303 -> GET rerun)
            st, hdrs, _ = c.post("name=anon&num=5&flag=0&color=green&size=20&note=&_webui_btn=inc")
            check("POST /event 303", st == 303, st)
            check("POST redirects to /", hdrs.get("location") == ["/"], hdrs)
            st, n, text = show_count(c)
            check("count increments", st == 200 and n == 1, (st, n))
            st, n2, _ = show_count(c)
            check("clicked event is consumed", n2 == 1, n2)

            # two more clicks (each click is POST + redirect + GET)
            c.post("_webui_btn=inc")
            show_count(c)
            c.post("_webui_btn=inc")
            st, n, _ = show_count(c)
            check("count 3", n == 3, n)
            c.post("_webui_btn=reset")
            st, n, _ = show_count(c)
            check("reset button", n == 0, n)

            # --- plain form submit (no button; hidden default button path)
            st, _, _ = c.post("name=Bob&num=5&flag=0&color=green&size=20&note=")
            check("submit without _webui_btn 303", st == 303, st)
            st, n, text = show_count(c)
            check("no click => count unchanged", n == 0, n)
            check("text input persists",
                  'value="Bob"' in text and "name=Bob end" in text, text[:400])

            # --- number widget
            c.post("num=42&name=Bob")
            st, _, text = show_count(c)
            check("number 42", "num=42 " in text and 'value="42"' in text, text[:400])
            c.post("num=abc&name=Bob")
            st, _, text = show_count(c)
            check("invalid number falls back to default",
                  st == 200 and "num=5 " in text, (st, text[:400]))
            c.post("num=&name=Bob")
            st, _, text = show_count(c)
            check("empty number falls back to default", "num=5 " in text, text[:400])
            c.post("num=-7&name=Bob")
            st, _, text = show_count(c)
            check("negative number", "num=-7 " in text, text[:400])

            # --- checkbox (hidden 0 then checkbox 1)
            c.post("flag=0&flag=1&name=Bob")
            st, _, text = show_count(c)
            check("checkbox on", "flag=1 " in text
                  and re.search(r'name="flag" value="1" checked', text) is not None, text[:500])
            c.post("flag=0&name=Bob")
            st, _, text = show_count(c)
            check("checkbox off", "flag=0 " in text
                  and "checked" not in re.search(r'<input type="checkbox"[^>]*>', text).group(0),
                  text[:500])

            # --- select (value/label pair)
            c.post("color=blue&name=Bob")
            st, _, text = show_count(c)
            check("select blue", "color=blue " in text
                  and '<option value="blue" selected>Blue</option>' in text, text[:600])

            # --- slider
            c.post("size=30&name=Bob")
            st, _, text = show_count(c)
            check("slider 30", "size=30 " in text and 'value="30"' in text, text[:500])
            c.post("size=abc&name=Bob")
            st, _, text = show_count(c)
            check("invalid slider falls back to default", "size=20 " in text, text[:500])

            # --- textarea: browser encoding, escaping, '+'
            body = "note=" + "a%2Bb+c%3Cb%3E" + "&name=Bob"
            c.post(body)
            st, _, text = show_count(c)
            check("textarea decodes %2B and + and escapes HTML",
                  "NOTE[a+b c&lt;b&gt;]" in text, text[:600])

            # --- XSS in text input is escaped everywhere
            c.post("name=%3Cscript%3Ealert(1)%3C%2Fscript%3E")
            st, _, text = show_count(c)
            check("XSS escaped in input and text",
                  "<script>alert(1)</script>" not in text
                  and "&lt;script&gt;alert(1)&lt;/script&gt;" in text, text[:600])

            # --- browser-style '+' becomes a space, UTF-8 percent decoding
            c.post("name=descartes+taro")
            st, _, text = show_count(c)
            check("'+' decoded as space", 'value="descartes taro"' in text, text[:500])
            c.post("name=%E3%83%87%E3%82%AB%E3%83%AB%E3%83%88")
            st, _, text = show_count(c)
            check("UTF-8 percent decoding",
                  'value="\u30c7\u30ab\u30eb\u30c8"' in text, text[:500])

            # --- value containing '=' and a field without '='
            c.post("name=a=b=c&justkey")
            st, _, text = show_count(c)
            check("value containing '=' is kept", 'value="a=b=c"' in text, text[:500])

            # --- empty body
            st, _, _ = c.post("")
            check("empty POST body 303", st == 303, st)

            # --- session isolation
            d = Client(port)
            st, n, text = show_count(d)
            check("second session starts at 0", n == 0, n)
            check("second session has its own cookie", d.sid and d.sid != c.sid,
                  (d.sid, c.sid))
            d.post("_webui_btn=inc")
            show_count(d)
            d.post("_webui_btn=inc")
            st, nd, _ = show_count(d)
            st, nc, _ = show_count(c)
            check("sessions do not share state", nd == 2 and nc == 0, (nd, nc))

            # --- security headers
            st, h0, _ = c.get()
            check("page has nosniff and X-Frame-Options",
                  h0.get("x-content-type-options") == ["nosniff"]
                  and h0.get("x-frame-options") == ["SAMEORIGIN"], h0)
            st, hcss, _ = c.get("/webui.css")
            check("assets have nosniff",
                  hcss.get("x-content-type-options") == ["nosniff"], hcss)
            st, h400, _ = http(port, "POST", "/event", body="a=b")
            check("error responses have nosniff",
                  st == 400 and h400.get("x-content-type-options") == ["nosniff"], h400)

            # --- the session id from the cookie is never reflected
            xsid = "".join(["<scri", "pt>alert(3)</scri", "pt>"])
            st, _, t = http(port, "GET", "/", cookie=xsid)
            check("session id is not reflected", st == 200 and "alert(3)" not in t, st)

            # --- attribute / textarea escaping
            c.post("name=" + urllib.parse.quote('x" onmouseover="alert(1)')
                   + "&note=" + urllib.parse.quote("</textarea><script>alert(2)</script>"))
            st, _, text = show_count(c)
            check("quotes in values do not break out of attributes",
                  'onmouseover="alert(1)' not in text
                  and 'value="x&quot; onmouseover=&quot;alert(1)"' in text, text[:600])
            check("textarea close tag is escaped",
                  "</textarea><script>alert(2)" not in text
                  and "&lt;/textarea&gt;&lt;script&gt;alert(2)&lt;/script&gt;" in text,
                  text[:600])

            # --- forged select value and out-of-range slider are normalised
            c.post("color=" + urllib.parse.quote('evil"><script>alert(4)</script>')
                   + "&size=999&name=Bob")
            st, _, text = show_count(c)
            check("forged select value falls back to default",
                  "color=green " in text and "alert(4)" not in text
                  and '<option value="green" selected>' in text, text[:600])
            check("slider clamped to max", "size=40 " in text and 'value="40"' in text,
                  text[:500])
            c.post("size=-5&name=Bob")
            st, _, text = show_count(c)
            check("slider clamped to min", "size=10 " in text and 'value="10"' in text,
                  text[:500])

            # --- number input: long digit strings fall back to the default
            c.post("num=" + "9" * 40)
            st, _, text = show_count(c)
            check("40-digit number falls back to default",
                  st == 200 and "num=5 " in text, text[:400])

            # --- malformed fields are skipped, later fields still apply
            c.post("name=ok")
            st, _, _ = c.post("name=%00&num=11")
            st2, _, text = show_count(c)
            check("malformed %00 field skipped, next field applied",
                  st == 303 and st2 == 200 and "num=11 " in text
                  and "name=ok end" in text, text[:500])
            st, _, _ = c.post("name=" + "a=" * 100 + "tail&num=12")
            st2, _, text = show_count(c)
            check("field with too many '=' skipped, next field applied",
                  st == 303 and st2 == 200 and "num=12 " in text
                  and "name=ok end" in text, text[:500])

            # --- large form values: correct and bounded time (regression for
            #     quadratic decoding / split / concat / foreach)
            bigval = "ab+cd " * 12000          # 72 KB, browser-style spaces
            t0 = time.time()
            st, _, _ = c.post("note=" + bigval)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("72KB value with spaces decodes correctly and quickly",
                  st == 303 and st2 == 200 and "ab cd ab cd" in text
                  and elapsed < 5.0, (st, round(elapsed, 2), len(text)))

            bigplain = "x" * 80000             # no '+'
            t0 = time.time()
            st, _, _ = c.post("note=" + bigplain)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("80KB value without '+' round-trips quickly",
                  st == 303 and st2 == 200 and bigplain in text
                  and elapsed < 5.0, (st, round(elapsed, 2)))

            t0 = time.time()
            st, _, _ = c.post("num=" + "9" * 20000)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("20000-digit number is handled quickly",
                  st == 303 and st2 == 200 and "num=5 " in text
                  and elapsed < 5.0, (st, round(elapsed, 2)))

            # --- form body / field count limits (bound the worker time)
            c.post("name=keep")
            t0 = time.time()
            st, _, _ = c.post("name=changed&pad=" + "z" * 140000)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("POST body over 128KB is ignored quickly",
                  st == 303 and st2 == 200 and "name=keep end" in text
                  and elapsed < 5.0, (st, round(elapsed, 2)))
            many = "name=changed&" + "".join("k%d=1&" % i for i in range(257))
            t0 = time.time()
            st, _, _ = c.post(many)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("form with over 256 fields is ignored quickly",
                  st == 303 and st2 == 200 and "name=keep end" in text
                  and elapsed < 5.0, (st, round(elapsed, 2)))
            ok256 = "".join("k%d=1&" % i for i in range(255)) + "name=ok256"
            st, _, _ = c.post(ok256)
            st2, _, text = show_count(c)
            check("256 fields are applied",
                  st == 303 and st2 == 200 and "name=ok256 end" in text,
                  text[:400])
            bigv = "ab+cd " * 20000          # 120KB with spaces, under limit
            t0 = time.time()
            st, _, _ = c.post("note=" + bigv)
            elapsed = time.time() - t0
            st2, _, text = show_count(c)
            check("120KB value with spaces decodes quickly",
                  st == 303 and st2 == 200 and "ab cd ab cd" in text
                  and elapsed < 5.0, (st, round(elapsed, 2)))

            # --- session id must be a short digit string
            st, _, _ = http(port, "POST", "/event", cookie="notdigits",
                            body="name=x")
            check("non-numeric session cookie rejected on POST", st == 400, st)
            longsid = "9" * 40
            st, hdr, _ = http(port, "GET", "/", cookie=longsid)
            sc = (hdr.get("set-cookie") or [""])[0]
            check("over-long session cookie gets a new session",
                  st == 200 and "wx_sid=" in sc and longsid not in sc, sc[:80])
        finally:
            stop(srv)

        # --- app without <webui_app> returns 500 with a hint
        port2 = free_port()
        prog2 = os.path.join(tmp, "noapp.car")
        with open(prog2, "w", newline="\n") as f:
            f.write(NOAPP % port2)
        srv2 = start(prog2)
        try:
            check("noapp server starts", wait_port(port2))
            st, _, text = http(port2, "GET", "/")
            check("missing webui_app -> 500", st == 500, st)
            check("500 mentions webui_app", "<webui_app>" in text, text[:200])
        finally:
            stop(srv2)

        # --- <webui_serve PORT OPTIONS> passes options to <httpd>
        port3 = free_port()
        prog3 = os.path.join(tmp, "opts.car")
        with open(prog3, "w", newline="\n") as f:
            f.write(OPTS % port3)
        srv3 = start(prog3)
        try:
            check("opts server starts", wait_port(port3))
            c3 = Client(port3)
            st, _, _ = c3.get()
            check("opts app 200", st == 200, st)
            big = "x=" + ("a" * 5000)
            st, _, _ = c3.post(big)
            check("max-body option enforced (413)", st == 413, st)
        finally:
            stop(srv3)

    finally:
        try:
            import shutil
            shutil.rmtree(tmp)
        except OSError:
            pass

    if failures:
        print("webui_test: %d checks, %d FAILED" % (checks, failures))
        return 1
    print("webui_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
