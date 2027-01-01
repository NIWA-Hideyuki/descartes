#!/usr/bin/env python3
"""Integration test for the <httpd> predicate (run from test.d)."""
import os
import signal
import socket
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
DESCARTES = os.environ.get("DESCARTES_BIN", os.path.join(HERE, "..", "descartes"))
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


def wait_port(port, timeout=10):
    t0 = time.time()
    while time.time() - t0 < timeout:
        try:
            s = socket.create_connection(("127.0.0.1", port), timeout=0.5)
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
        p.send_signal(signal.SIGINT)
        try:
            p.wait(timeout=5)
        except subprocess.TimeoutExpired:
            p.kill()
            p.wait()
    p.stdout.close()
    p.stderr.close()


def raw(port, data):
    s = socket.create_connection(("127.0.0.1", port), timeout=5)
    try:
        s.sendall(data)
        try:
            s.shutdown(socket.SHUT_WR)
        except OSError:
            pass
        out = b""
        while True:
            b = s.recv(65536)
            if not b:
                break
            out += b
        return out
    finally:
        s.close()


def port_closed(port):
    try:
        s = socket.create_connection(("127.0.0.1", port), timeout=0.5)
        s.close()
        return False
    except OSError:
        return True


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
        with open(prog, "w") as f:
            f.write(HANDLER % port)

        srv = start(prog)
        try:
            check("server starts", wait_port(port))
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: localhost\r\n\r\n")
            check("GET /hello", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"hello"), out[:100])
            check("response headers", b"X-Test: yes" in out and b"Content-Length: 5" in out
                  and b"Connection: close" in out, out[:200])

            out = raw(port, b"POST /echo?x=1 HTTP/1.1\r\nHost: x\r\nContent-Length: 3\r\n\r\nabc")
            check("POST /echo", out.startswith(b"HTTP/1.1 201 ") and out.endswith(b"POST /echo?x=1 abc"), out[:120])

            out = raw(port, b"GET /missing HTTP/1.1\r\nHost: x\r\n\r\n")
            check("404", out.startswith(b"HTTP/1.1 404 ") and out.endswith(b"not found"), out[:100])

            out = raw(port, b"HEAD /hello HTTP/1.1\r\nHost: x\r\n\r\n")
            check("HEAD", out.startswith(b"HTTP/1.1 200 ") and b"Content-Length: 5" in out
                  and out.endswith(b"\r\n\r\n"), out[:200])

            bad_hosts = [
                b"Host: a\r\nHost: b\r\n",
                b"Host: bad host\r\n",
                b"Host: a/b\r\n",
                b"Host: u@h\r\n",
                b"Host: h:0\r\n",
                b"Host: h:\r\n",
                b"Host:\r\n",
            ]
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
            out = raw(port, b"GET /hello HTTP/1.0\r\nHost: a\r\nHost: b\r\n\r\n")
            check("duplicate Host 1.0 -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])

            out = raw(port, b"BADLINE\r\n\r\n")
            check("bad request line -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 1\r\nContent-Length: 2\r\n\r\nab")
            check("conflicting CL -> 400", out.startswith(b"HTTP/1.1 400 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n0\r\n\r\n")
            check("Transfer-Encoding -> 501", out.startswith(b"HTTP/1.1 501 "), out[:80])
            out = raw(port, b"POST /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 2000000\r\n\r\n")
            check("body too large -> 413", out.startswith(b"HTTP/1.1 413 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: x\r\nX-Big: " + b"a" * 20000 + b"\r\n\r\n")
            check("headers too large -> 431", out.startswith(b"HTTP/1.1 431 "), out[:80])

            out = raw(port, b"GET /boom HTTP/1.1\r\nHost: x\r\n\r\n")
            check("syserr in handler -> 500", out.startswith(b"HTTP/1.1 500 "), out[:80])
            out = raw(port, b"GET /hello HTTP/1.1\r\nHost: x\r\n\r\n")
            check("server alive after syserr", out.startswith(b"HTTP/1.1 200 ") and out.endswith(b"hello"), out[:80])
        finally:
            stop(srv)
        check("SIGINT exit 0", srv.returncode == 0, srv.returncode)

        # MAX-REQUESTS=1 (empty connection does not count)
        port2 = free_port()
        prog2 = os.path.join(tmp, "one.car")
        with open(prog2, "w") as f:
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

    if failures:
        print("httpd_test: %d checks, %d FAILED" % (checks, failures))
        return 1
    print("httpd_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
