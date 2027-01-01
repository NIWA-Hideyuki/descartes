#!/usr/bin/env python3
"""Integration test for the <httpd> predicate (run from test.d)."""
import base64
import hashlib
import os
import shutil
import signal
import socket
import ssl
import struct
import subprocess
import sys
import tempfile
import threading
import time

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
        print("httpd_test NG: %s %r" % (name, detail))


def free_port():
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    p = s.getsockname()[1]
    s.close()
    return p


def wait_port(port, timeout=10, host="127.0.0.1"):
    family = socket.AF_INET6 if ":" in host else socket.AF_INET
    t0 = time.time()
    while time.time() - t0 < timeout:
        try:
            s = socket.socket(family, socket.SOCK_STREAM)
            s.settimeout(0.5)
            s.connect((host, port))
            s.close()
            return True
        except OSError:
            time.sleep(0.05)
    return False


def start(prog):
    return subprocess.Popen([DESCARTES, prog], cwd=HERE, stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE)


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


def with_close(data):
    if b"Connection:" in data or b"connection:" in data:
        return data
    first = data.split(b"\r\n", 1)[0]
    if b" HTTP/1.1" not in first:
        return data
    idx = data.find(b"\r\n\r\n")
    if idx < 0:
        return data
    return data[:idx] + b"\r\nConnection: close" + data[idx:]


def raw(port, data, timeout=5, close_header=True):
    s = socket.create_connection(("127.0.0.1", port), timeout=timeout)
    try:
        s.sendall(with_close(data) if close_header else data)
        out = b""
        while True:
            b = s.recv(65536)
            if not b:
                break
            out += b
        return out
    finally:
        s.close()


def read_response(s, head=False, timeout=5):
    s.settimeout(timeout)
    buf = b""
    while b"\r\n\r\n" not in buf:
        b = s.recv(65536)
        if not b:
            return b"", {}, b""
        buf += b
    hd, rest = buf.split(b"\r\n\r\n", 1)
    lines = hd.split(b"\r\n")
    status = lines[0]
    hdrs = {}
    for ln in lines[1:]:
        if b":" in ln:
            k, v = ln.split(b":", 1)
            hdrs[k.strip().lower().decode()] = v.strip().decode()
    cl = int(hdrs.get("content-length", "0")) if not head else 0
    while len(rest) < cl:
        b = s.recv(65536)
        if not b:
            break
        rest += b
    return status, hdrs, rest[:cl]


def port_closed(port):
    try:
        s = socket.create_connection(("127.0.0.1", port), timeout=0.5)
        s.close()
        return False
    except OSError:
        return True


def ws_connect(port, path="/ws"):
    key = base64.b64encode(os.urandom(16)).decode()
    s = socket.create_connection(("127.0.0.1", port), timeout=5)
    s.sendall(("GET %s HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\n"
               "Connection: Upgrade\r\nSec-WebSocket-Key: %s\r\n"
               "Sec-WebSocket-Version: 13\r\n\r\n" % (path, key)).encode())
    buf = b""
    while b"\r\n\r\n" not in buf:
        b = s.recv(4096)
        if not b:
            break
        buf += b
    head, _, rest = buf.partition(b"\r\n\r\n")
    exp = base64.b64encode(hashlib.sha1(
        (key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11").encode()).digest()).decode()
    return s, head, rest, exp


def ws_send_frame(s, opcode, payload):
    mask = os.urandom(4)
    hdr = bytes([0x80 | opcode])
    n = len(payload)
    if n < 126:
        hdr += bytes([0x80 | n])
    elif n <= 65535:
        hdr += bytes([0x80 | 126]) + struct.pack(">H", n)
    else:
        hdr += bytes([0x80 | 127]) + struct.pack(">Q", n)
    data = bytes(b ^ mask[i % 4] for i, b in enumerate(payload))
    s.sendall(hdr + mask + data)


def ws_recv_exact(s, n, buf):
    while len(buf) < n:
        b = s.recv(4096)
        if not b:
            break
        buf += b
    return buf[:n], buf[n:]


def ws_recv_frame(s, buf=b""):
    h, buf = ws_recv_exact(s, 2, buf)
    if len(h) < 2:
        return None, b"", buf
    b0, b1 = h[0], h[1]
    n = b1 & 0x7f
    if n == 126:
        ex, buf = ws_recv_exact(s, 2, buf)
        n = struct.unpack(">H", ex)[0]
    elif n == 127:
        ex, buf = ws_recv_exact(s, 8, buf)
        n = struct.unpack(">Q", ex)[0]
    data, buf = ws_recv_exact(s, n, buf)
    return b0 & 0x0f, data, buf


HANDLER = '''<handle #req #res>
    ::sys <jsonpath #method #req ("method")>
    ::sys <jsonpath #path #req ("path")>
    ::sys <jsonpath #query #req ("query")>
    ::sys <jsonpath #body #req ("body")>
    (
      <is #path "/hello">
      <is #res (200 ("Content-Type: text/plain; charset=utf-8" "X-Test: yes") "hello")>
    |
      <is #path "/echo">
      ::sys <concat #text (#method " " #path "?" #query " " #body)>
      <is #res (201 ("Content-Type: text/plain") #text)>
    |
      <is #path "/sse">
      ::sys <httpstream 200 ("Content-Type: text/event-stream")>
      ::sys <httpstreamsend "data: one

">
      ::sys <httpstreamsend "data: two

">
      ::sys <httpstreamend>
      <is #res streamed>
    |
      <is #path "/ws">
      ::sys <wsaccept>
      ::sys <wsrecv #msg>
      ::sys <concat #reply ("echo: " #msg)>
      ::sys <wssend #reply>
      <is #res streamed>
    |
      <is #path "/boom">
      ::sys <jsonpath #x #req foo>
      <is #res (200 () "never")>
    |
      <is #res (404 ("Content-Type: text/plain") "not found")>
    );

? ::sys <httpd %d 0 handle>;
'''


def main():
    with tempfile.TemporaryDirectory() as tmp:
        port = free_port()
        prog = os.path.join(tmp, "server.car")
        with open(prog, "w", newline="\n") as f:
            f.write(HANDLER % port)

        srv = start(prog)
        try:
            check("server starts", wait_port(port))
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: localhost\r\n\r\n")
            check("GET /hello", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"hello"), out[:100])
            check("response headers", b"X-Test: yes" in out and b"Content-Length: 5" in out, out[:200])

            out = raw(port, b"POST /echo?x=1 HTTP/1.1\r\nHost: x\r\nContent-Length: 3\r\n\r\nabc")
            check("POST /echo", out.startswith(b"HTTP/1.1 201 ") and out.endswith(b"POST /echo?x=1 abc"), out[:120])

            out = raw(port, b"GET /missing HTTP/1.1\r\nHost: x\r\n\r\n")
            check("404", out.startswith(b"HTTP/1.1 404 ") and out.endswith(b"not found"), out[:100])

            out = raw(port, b"HEAD /hello HTTP/1.1\r\nHost: x\r\n\r\n")
            check("HEAD", out.startswith(b"HTTP/1.1 200 ") and b"Content-Length: 5" in out
                  and out.endswith(b"\r\n\r\n"), out[:200])

            bad_hosts = [b"Host: a\r\nHost: b\r\n", b"Host: bad host\r\n", b"Host: a/b\r\n",
                         b"Host: u@h\r\n", b"Host: h:0\r\n", b"Host: h:\r\n", b"Host:\r\n"]
            for h in bad_hosts:
                out = raw(port, b"GET /hello HTTP/1.1\r\n" + h + b"\r\n")
                check("bad Host %r -> 400" % h, out.startswith(b"HTTP/1.1 400 "), out[:80])
            for h in [b"Host: localhost:%d\r\n" % port, b"Host: 127.0.0.1\r\n", b"Host: [::1]:80\r\n"]:
                out = raw(port, b"GET /hello HTTP/1.1\r\n" + h + b"\r\n")
                check("valid Host %r -> 200" % h, out.startswith(b"HTTP/1.1 200 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.1\r\nUser-Agent: x\r\n\r\n")
            check("missing Host 1.1 -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.0\r\n\r\n")
            check("HTTP/1.0 without Host -> 200", out.startswith(b"HTTP/1.1 200 "), out[:80])
            check("HTTP/1.0 default close", b"Connection: close" in out, out[:200])
            out = raw(port, b"GET /hello HTTP/1.0\r\nHost: a\r\nHost: b\r\n\r\n")
            check("duplicate Host 1.0 -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])

            out = raw(port, b"BADLINE\r\n\r\n")
            check("bad request line -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 1\r\nContent-Length: 2\r\n\r\nab")
            check("conflicting CL -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: gzip\r\n\r\n")
            check("unsupported TE -> 501", out.startswith(b"HTTP/1.1 501 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 3\r\nTransfer-Encoding: chunked\r\n\r\n0\r\n\r\n")
            check("CL and TE -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n6;ext=1\r\n world\r\n0\r\nX-T: 1\r\n\r\n")
            check("chunked body", out.startswith(b"HTTP/1.1 201 ") and out.endswith(b"hello world"), out[:200])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\nzz\r\n")
            check("invalid chunk size -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n3\r\nabcX\r\n0\r\n\r\n")
            check("bad chunk terminator -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])

            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 2000000\r\n\r\n")
            check("body too large -> 413", out.startswith(b"HTTP/1.1 413 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: x\r\nX-Big: " + b"a" * 20000 + b"\r\n\r\n")
            check("headers too large -> 431", out.startswith(b"HTTP/1.1 431 "), out[:80])

            out = raw(port, b"GET /boom HTTP/1.1\r\nHost: x\r\n\r\n")
            check("syserr in handler -> 500", out.startswith(b"HTTP/1.1 500 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: x\r\n\r\n")
            check("server alive after syserr", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"hello"), out[:80])

            # keep-alive: two requests on one connection
            s = socket.create_connection(("127.0.0.1", port), timeout=5)
            try:
                s.sendall(b"GET /hello HTTP/1.1\r\nHost: x\r\n\r\n")
                st, hd, body = read_response(s)
                check("keep-alive first", st.startswith(b"HTTP/1.1 200 ") and body == b"hello"
                      and hd.get("connection") == "keep-alive", (st, hd, body))
                s.sendall(b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 2\r\n\r\nhi")
                st, hd, body = read_response(s)
                check("keep-alive second", st.startswith(b"HTTP/1.1 201 ") and body.endswith(b"hi")
                      and hd.get("connection") == "keep-alive", (st, hd, body))
                s.sendall(b"GET /hello HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n")
                st, hd, body = read_response(s)
                check("keep-alive close", st.startswith(b"HTTP/1.1 200 ")
                      and hd.get("connection") == "close", (st, hd))
                s.settimeout(3)
                check("server closes after close", s.recv(100) == b"")
            finally:
                s.close()

            # pipelined requests on one connection
            s = socket.create_connection(("127.0.0.1", port), timeout=5)
            try:
                s.sendall(b"GET /hello HTTP/1.1\r\nHost: x\r\n\r\n"
                          b"GET /hello HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n")
                st1, hd1, b1 = read_response(s)
                st2, hd2, b2 = read_response(s)
                check("pipelined two responses", st1.startswith(b"HTTP/1.1 200 ")
                      and st2.startswith(b"HTTP/1.1 200 ") and b1 == b"hello"
                      and b2 == b"hello" and hd2.get("connection") == "close",
                      (st1, st2, b1, b2))
            finally:
                s.close()

            # HTTP/1.0 keep-alive works when requested
            s = socket.create_connection(("127.0.0.1", port), timeout=5)
            try:
                s.sendall(b"GET /hello HTTP/1.0\r\nConnection: keep-alive\r\n\r\n")
                st, hd, body = read_response(s)
                check("HTTP/1.0 keep-alive", st.startswith(b"HTTP/1.1 200 ")
                      and hd.get("connection") == "keep-alive", (st, hd))
                s.sendall(b"GET /hello HTTP/1.0\r\n\r\n")
                st, hd, body = read_response(s)
                check("HTTP/1.0 next request", st.startswith(b"HTTP/1.1 200 ")
                      and hd.get("connection") == "close", (st, hd))
            finally:
                s.close()
            # SSE streaming (chunked response with explicit end)
            out = raw(port, b"GET /sse HTTP/1.1\r\nHost: x\r\n\r\n")
            check("SSE status", out.startswith(b"HTTP/1.1 200 "), out[:100])
            check("SSE chunked", b"Transfer-Encoding: chunked" in out
                  and b"Content-Type: text/event-stream" in out, out[:200])
            check("SSE events", b"data: one\n\n" in out and b"data: two\n\n" in out
                  and out.endswith(b"0\r\n\r\n"), out[-120:])

            # WebSocket handshake, ping/pong and echo
            s, whead, wrest, wexp = ws_connect(port)
            try:
                check("ws 101", whead.startswith(b"HTTP/1.1 101 ") and wexp.encode() in whead,
                      whead[:200])
                ws_send_frame(s, 9, b"hi")
                op, data, wrest = ws_recv_frame(s, wrest)
                check("ws pong", op == 10 and data == b"hi", (op, data))
                ws_send_frame(s, 1, b"hello")
                op, data, wrest = ws_recv_frame(s, wrest)
                check("ws echo", op == 1 and data == b"echo: hello", (op, data))
                s.settimeout(3)
                check("ws closes", s.recv(100) == b"")
            finally:
                s.close()
        finally:
            stop(srv)
        if os.name != "nt":
            check("SIGINT exit 0", srv.returncode == 0, srv.returncode)

        # MAX-REQUESTS=1 (empty connection does not count)
        port2 = free_port()
        prog2 = os.path.join(tmp, "one.car")
        with open(prog2, "w", newline="\n") as f:
            f.write("<one #req #res> <is #res (200 () \"one\")>;\n? ::sys <httpd %d 1 one>;\n" % port2)
        srv2 = start(prog2)
        try:
            check("one-shot server starts", wait_port(port2))
            s = socket.create_connection(("127.0.0.1", port2), timeout=5)
            s.close()
            time.sleep(0.2)
            out = raw(port2, b"GET / HTTP/1.1\r\nHost: x\r\n\r\n")
            check("one-shot request", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"one"), out[:80])
            srv2.wait(timeout=5)
            check("max-requests=1 exits 0", srv2.returncode == 0, srv2.returncode)
            check("port closed after exit", port_closed(port2))
        finally:
            stop(srv2)

        # options: bind, max-body, max-headers, max-header-bytes, timeout
        port3 = free_port()
        prog3 = os.path.join(tmp, "opts.car")
        with open(prog3, "w", newline="\n") as f:
            f.write('''<h #req #res> <is #res (200 () "ok")>;
? ::sys <httpd %d 0 h (("bind" "127.0.0.1") ("backlog" 8) ("max-body" 8) ("max-headers" 3) ("max-header-bytes" 1024) ("timeout" 1))>;
''' % port3)
        srv3 = start(prog3)
        try:
            check("options server starts", wait_port(port3))
            out = raw(port3, b"GET / HTTP/1.1\r\nHost: x\r\n\r\n")
            check("options valid request", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"ok"), out[:80])
            out = raw(port3, b"POST / HTTP/1.1\r\nHost: x\r\nContent-Length: 8\r\n\r\n12345678")
            check("options max-body allows 8", out.startswith(b"HTTP/1.1 200 "), out[:80])
            out = raw(port3, b"POST / HTTP/1.1\r\nHost: x\r\nContent-Length: 9\r\n\r\n123456789")
            check("options max-body rejects 9", out.startswith(b"HTTP/1.1 413 "), out[:80])
            out = raw(port3, b"GET / HTTP/1.1\r\nHost: x\r\nA: 1\r\nB: 2\r\n\r\n")
            check("options max-headers", out.startswith(b"HTTP/1.1 431 "), out[:80])
            out = raw(port3, b"GET / HTTP/1.1\r\nHost: x\r\nX: " + b"a" * 1500 + b"\r\n\r\n")
            check("options max-header-bytes", out.startswith(b"HTTP/1.1 431 "), out[:80])

            # idle keep-alive is closed silently after timeout
            s = socket.create_connection(("127.0.0.1", port3), timeout=5)
            try:
                s.sendall(b"GET / HTTP/1.1\r\nHost: x\r\n\r\n")
                st, hd, body = read_response(s)
                t0 = time.time()
                s.settimeout(4)
                r = s.recv(100)
                dt = time.time() - t0
                check("idle keep-alive closed silently", r == b"" and 0.5 < dt < 3.0, (r, round(dt, 2)))
            finally:
                s.close()

            # partial request times out with 408
            s = socket.create_connection(("127.0.0.1", port3), timeout=5)
            try:
                s.sendall(b"GET / HTTP/1.1\r\nHost: x\r\n")
                t0 = time.time()
                st, hd, body = read_response(s, timeout=4)
                dt = time.time() - t0
                check("read timeout -> 408", st.startswith(b"HTTP/1.1 408 ") and dt < 3.0, (st, round(dt, 2)))
            finally:
                s.close()
        finally:
            stop(srv3)
        if os.name != "nt":
            check("options server SIGINT 0", srv3.returncode == 0, srv3.returncode)

        # IPv6 bind (skipped if ::1 is unavailable)
        port4 = free_port()
        prog4 = os.path.join(tmp, "v6.car")
        with open(prog4, "w", newline="\n") as f:
            f.write('''<h #req #res> <is #res (200 () "v6")>;
? ::sys <httpd %d 0 h (("bind" "::1"))>;
''' % port4)
        srv4 = start(prog4)
        try:
            time.sleep(0.5)
            try:
                s = socket.socket(socket.AF_INET6, socket.SOCK_STREAM)
                s.settimeout(2)
                s.connect(("::1", port4))
                s.sendall(b"GET / HTTP/1.1\r\nHost: [::1]\r\nConnection: close\r\n\r\n")
                out = b""
                while True:
                    b = s.recv(4096)
                    if not b:
                        break
                    out += b
                s.close()
                check("IPv6 bind", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"v6"), out[:80])
            except OSError as e:
                print("httpd_test: IPv6 ::1 unavailable, skipping (%s)" % e)
        finally:
            stop(srv4)

        if os.name != "nt":
            # workers + access-log + SIGTERM graceful shutdown
            port6 = free_port()
            logpath = os.path.join(tmp, "access.log")
            prog6 = os.path.join(tmp, "workers.car")
            with open(prog6, "w", newline="\n") as f:
                f.write('<slow #req #res> ::sys <sleep 1> <is #res (200 () "done")>;\n'
                        '? ::sys <httpd %d 0 slow (("bind" "127.0.0.1") ("workers" 2) '
                        '("access-log" "%s"))>;\n' % (port6, logpath))
            srv6 = start(prog6)
            try:
                check("workers server starts", wait_port(port6))
                results = []

                def do_slow():
                    t = time.time()
                    out = raw(port6, b"GET /slow HTTP/1.1\r\nHost: x\r\n\r\n")
                    results.append((time.time() - t, out.startswith(b"HTTP/1.1 200 ")))

                t0 = time.time()
                ths = [threading.Thread(target=do_slow) for _ in range(2)]
                for th in ths:
                    th.start()
                for th in ths:
                    th.join()
                elapsed = time.time() - t0
                check("workers parallel", elapsed < 1.8 and len(results) == 2
                      and all(ok for _, ok in results), (round(elapsed, 2), results))
                srv6.send_signal(signal.SIGTERM)
                srv6.wait(timeout=5)
                check("SIGTERM graceful", srv6.returncode == 0 and port_closed(port6), srv6.returncode)
                lines = open(logpath).read().splitlines() if os.path.exists(logpath) else []
                check("access log lines", len(lines) == 2
                      and all('"GET /slow HTTP/1.1" 200 4 ' in ln for ln in lines), lines)
            finally:
                stop(srv6)

        # staticfile predicate
        webroot = os.path.join(tmp, "webroot")
        os.makedirs(os.path.join(webroot, "sub"))
        with open(os.path.join(webroot, "index.html"), "w", newline="\n") as f:
            f.write("<h1>hi</h1>")
        with open(os.path.join(webroot, "sub", "style.css"), "w", newline="\n") as f:
            f.write("body{}")
        with open(os.path.join(webroot, "bin.dat"), "wb") as f:
            f.write(b"ab\x00cd")
        outside = os.path.join(tmp, "outside.txt")
        with open(outside, "w", newline="\n") as f:
            f.write("secret")
        try:
            os.symlink(outside, os.path.join(webroot, "link.txt"))
        except OSError:
            pass
        port7 = free_port()
        prog7 = os.path.join(tmp, "static.car")
        with open(prog7, "w", newline="\n") as f:
            f.write('<sf #req #res>\n'
                    '    ::sys <jsonpath #path #req ("path")>\n'
                    '    ::sys <staticfile #res "%s" #path>;\n'
                    '? ::sys <httpd %d 0 sf (("bind" "127.0.0.1"))>;\n' % (webroot, port7))
        srv7 = start(prog7)
        try:
            check("static server starts", wait_port(port7))
            out = raw(port7, b"GET / HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static index", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"<h1>hi</h1>")
                  and b"Content-Type: text/html; charset=utf-8" in out
                  and b"X-Content-Type-Options: nosniff" in out, out[:200])
            out = raw(port7, b"GET /sub/style.css HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static css", out.startswith(b"HTTP/1.1 200 ") and b"text/css" in out
                  and out.endswith(b"body{}"), out[:160])
            out = raw(port7, b"GET /missing HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static missing", out.startswith(b"HTTP/1.1 404 "), out[:80])
            out = raw(port7, b"GET /../outside.txt HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static traversal", out.startswith(b"HTTP/1.1 403 "), out[:80])
            out = raw(port7, b"GET /%2e%2e/outside.txt HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static encoded traversal", out.startswith(b"HTTP/1.1 403 "), out[:80])
            if os.path.islink(os.path.join(webroot, "link.txt")):
                out = raw(port7, b"GET /link.txt HTTP/1.1\r\nHost: x\r\n\r\n")
                check("static symlink escape", out.startswith(b"HTTP/1.1 403 "), out[:80])
            out = raw(port7, b"GET /bin.dat HTTP/1.1\r\nHost: x\r\n\r\n")
            check("static binary rejected", out.startswith(b"HTTP/1.1 415 "), out[:80])
        finally:
            stop(srv7)

        # TLS server (skipped when openssl CLI is unavailable)
        if shutil.which("openssl"):
            cert = os.path.join(tmp, "cert.pem")
            key = os.path.join(tmp, "key.pem")
            r = subprocess.run(["openssl", "req", "-x509", "-newkey", "rsa:2048",
                                "-nodes", "-keyout", key, "-out", cert, "-days", "1",
                                "-subj", "/CN=localhost", "-addext",
                                "subjectAltName=DNS:localhost"],
                               capture_output=True, timeout=60)
            if r.returncode == 0:
                port8 = free_port()
                prog8 = os.path.join(tmp, "tls.car")
                with open(prog8, "w", newline="\n") as f:
                    f.write('<h #req #res>\n'
                            '    ::sys <jsonpath #path #req ("path")>\n'
                            '    <is #res (200 ("Content-Type: text/plain") "tls-hello")>;\n'
                            '? ::sys <httpd %d 0 h (("bind" "127.0.0.1") ("tls-cert" "%s") '
                            '("tls-key" "%s"))>;\n' % (port8, cert, key))
                srv8 = start(prog8)
                try:
                    time.sleep(0.5)
                    if srv8.poll() is not None:
                        err = srv8.stderr.read().decode("latin1", "replace")
                        print("httpd_test: TLS unavailable, skipping (%s)" % err.strip()[:80])
                    else:
                        ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
                        ctx.check_hostname = False
                        ctx.verify_mode = ssl.CERT_NONE
                        try:
                            rs = socket.create_connection(("127.0.0.1", port8), timeout=5)
                            ss = ctx.wrap_socket(rs, server_hostname="localhost")
                            ss.sendall(b"GET /hello HTTP/1.1\r\nHost: localhost\r\n"
                                       b"Connection: close\r\n\r\n")
                            out = b""
                            while True:
                                b = ss.recv(4096)
                                if not b:
                                    break
                                out += b
                            ss.close()
                            check("TLS request", out.startswith(b"HTTP/1.1 200 ")
                                  and out.endswith(b"tls-hello"), out[:100])
                        except OSError as e:
                            print("httpd_test: TLS skipped (%s)" % e)
                finally:
                    stop(srv8)
        else:
            print("httpd_test: openssl not found, skipping TLS test")

        # invalid option is rejected
        prog5 = os.path.join(tmp, "badopt.car")
        with open(prog5, "w", newline="\n") as f:
            f.write('<h #r #s> <is #s (200 () "ok")>;\n? ::sys <httpd %d 0 h (("bogus" 1))>;\n' % free_port())
        r = subprocess.run([DESCARTES, prog5], cwd=HERE, capture_output=True,
                           text=True, timeout=10)
        check("invalid option rejected", "unknown option 'bogus'" in r.stderr, r.stderr[:200])

    if failures:
        print("httpd_test: %d checks, %d FAILED" % (checks, failures))
        return 1
    print("httpd_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
