# sys Module PREDICATION

A sys module is a set of the library module of the standard included in the system. When calling, it describes after ::sys.

---

### `::sys <append VAR LIST1 LIST2>`

LIST1 is connected with LIST2, and it sets it to the variable.

### `::sys <arg VAR COMPLEX>`

angle of a complex number is set as a variable.

### `::sys <args VAR>`

ARG when starting the Descartes language is assigned to VAR.

### `::sys <avg VAR LIST>`

```
::sys <avgf VAR LIST>
```

The average value of LIST element is set as a VAR variable. LIST element is calculated after being evaluated. avg is calculated integrally. avgf is calculated by a floating point number.

### `::sys <basename VAR PATH>`

A file name is extracted from a path and it is set as a variable.

### `::sys <checkObj NAME>`

Whether the name is an object is judged.

### `::sys <chomp VAR STRINGS>`

When CR has adhered after the character STRINGS, it deletes it

### `::sys <chop VAR STRINGS>`

The last character of the character STRINGS is deleted.

### `::sys <clear>`

A screen is cleared.

### `::sys <conj VAR COMPLEX>`

The mark of the imaginary number part of a complex number is reversed, and a conjugate complex number is set as a variable.

### `::sys <dirname VAR PATH>`

A directory name is extracted from a path and it is set as a variable.

### `::sys <DLIBPATH VAR>`

The path DLIBPATH which the Descartes language uses is displayed on VAR.

### `::sys <EqOR COMPARISON_VAL VAL1 VAL2 ...>`

When agreeing even by one (other value 1 and value 2) compared with the comparison value, true is returned. If any doesn't agree, unknown is returned.

### `::sys <findlist VAR KEY LIST>`

The LIST is a form like ((key1 value ...)  (key2 value ...)...). The data that agrees with the specified KEY is extracted from among this LIST. The result is set to the variable VAR.

### `::sys <gsub PATTERN STRINGS CORRESDED-STRINGS AFTER-STRINGS>`

The result of having transposed the portion which corresponded to STRINGS with the application of the regular expression pattern to Substitution STRINGS is set as Output STRINGS. Replacement is performed into all the applicable portions of STRINGS. (It does not operate on Windows.)

### `::sys <image VAR COMPLEX>`

The imaginary part of a complex number is set as a variable.

### `::sys <insertstr VAR STR1 POS STR2>`

The character string 2 is inserted in the position of the character string 1.

### `::sys <isNil ARG>`

```
::sys <isAtom ARG>
::sys <isList ARG>
::sys <isPred ARG>
::sys <isVar ARG>
::sys <isUndefVar ARG>
::sys <isFloat ARG>
::sys <isInteger ARG>
::sys <isInf ARG>
::sys <isNan ARG>
```

true will be returned, if ARG is judged and it corresponds. unknown is returned if it does not correspond.

### `::sys <isObj ARG>`

If the ARG argument is an object, true is returned. Otherwise, unknown is returned.

### `::sys <isTrue PRED>`

```
::sys <isFalse PRED>
::sys <isUnknown PRED>
```

The result of PRED of ARG is judged, and true will be returned if it corresponds. unknown is returned if it does not correspond.

### `::sys <isRegistered VAL LIST>`

If VAL is an element of LIST, true is returned. Otherwise, unknown is returned.

### `::sys <isUnregistered VAL LIST>`

If VAL is not an element of LIST, true is returned. Otherwise, unknown is returned.

### `::sys <leftstr VAR STR LENGTH>`

The character string of length is cut out from the left of a character string, and it is set as a variable.

### `::sys <lefttrim VAR STRINGS>`

The blank before the character string is removed and it sets it to the variable.

### `::sys <max VAR LIST>`

The greatest integer value of the element of a list is set as a variable.

### `::sys <maxf VAR LIST>`

The greatest floating point number value of the element of a list is set as a variable.

### `::sys <min VAR LIST>`

The minimum integer value of the element of a list is set as a variable.

### `::sys <minf VAR LIST>`

The minimum floating point number value of the element of a list is set as a variable.

### `::sys <mkpred ARG>`

ARG is changed into PRED.

### `::sys <nth VAR LIST INDEX>`

The VAL of the INDEX of the LIST is set to the VAR.

### `::sys <setnth VAR LIST INDEX VAL>`

The LIST that puts the VAL in the INDEX of the LIST is set to the VAR.

### `::sys <norm VAR COMPLEX>`

The square of a real part and an imaginary number part sum total is set as a variable.

### `::sys <polar VAR ABSOLUTE-VALUE ANGLE>`

The complex number by a polar coordinate system is set as a variable.

### `::sys <real VAR COMPLEX>`

The real part of a complex number is set as a variable.

### `::sys <regex PATTERN STRINGS BEFORE-STRINGS MATCH-STRINGSAFTER-STRINGS>`

The result of having applied the regular expression pattern to STRINGS is set as Match STRINGS, and STRINGS of order is set as front STRINGS and back STRINGS. (It does not operate on Windows.)

### `::sys <rightstr VAR STR LENGTH>`

The character string of length is cut out from the right of a character string, and it is set as a variable.

### `::sys <righttrim VAR STRINGS>`

The blank behind the character string is removed and it sets it to the variable.

### `::sys <seq VAR INIT LAST>`

The list of the number from an initial value(INIT) to the end value(LAST) is set to the variable. If the INIT is smaller than the LAST, the list of the ascending order is generated. If the INIT is larger than the LAST, the list of the descending order is generated.

### `::sys <sort VAR LIST>`

```
::sys <sortascend VAR LIST>
```

The LIST is sorted in ascending order, and it sets it to the VAR.

### `::sys <sortdescend VAR LIST>`

The LIST is sorted in descending order, and it sets it to the VAR.

### `::sys <split VAR STRINGS [DELIMITER]>`

What divided STRINGS by the DELIMITER and was set to LIST is set as VAR. When the delimiter is not specified, it is divided with a blank and a tab.

### `::sys <strbyte VAR STRINGS>`

The number of byte of character strings is set to the variable.

### `::sys <strdelcntl VAR STRINGS>`

The control character in the character string is deleted, and it sets it to the variable.

### `::sys <strfry VAR STRINGS>`

The order of the character of the character string is changed at random, and it sets it to the variable.

### `::sys <strlen VAR STRINGS>`

The length of the character string is set to the variable.

### `::sys <strrepeat VAR STRINGS NUM>`

The value in which the character string is repeated is set to the variable.

### `::sys <strrotateleft VAR STRINGS [SHIFT-NUMBER]>`

```
::sys <strrotateright VAR STRINGS [SHIFT-NUMBER]>
```

The value in which the character string shifts several and moved is set to the variable. The overflowing character is moved to the other side. When the number of shifts is omitted, it shifts only by one character.

### `::sys <strshiftleft VAR STRINGS [NUM]>`

```
::sys <strshiftright VAR STRINGS [NUM]>
```

The value in which the character string shifts several and moved is set to the variable. When the number of shifts is omitted, it shifts only by one character.

### `::sys <strsort VAR STRINGS>`

```
::sys <strsortreverse VAR STRINGS>
```

The character in the character string is sorted and it sets it to the variable.

### `::sys <sum VAR LIST>`

```
::sys <sumf VAR LIST>
```

The element of a list is totaled and it is set as a variable. A function predicate can also be described to the element of a list. sum is totaled as an integer. sumf is totaled as a floating point number.

### `::sys <sub PATTERN STRINGS CORRESDED-STRINGS AFTER-STRINGS>`

The result of having transposed the portion which corresponded to STRINGS with the application of the regular expression pattern to Substitution STRINGS is set as Output STRINGS. Replacement is performed only once. (It does not operate on Windows.)

### `::sys <suffix VAR PATH SUFFIX>`

The suffix of a path is changed into the SUFFIX of an argument.

### `::sys <substr VAR STR POS LENGTH>`

The character string of length is cut out from the position of a character string, and it is set as a variable.

### `::sys <switch comparison-val VAL1 PRED1 VAL2 PRED2 ...>`

The predicate that pairs when agreeing to the value compared with the comparison value is executed. The execution corpse situation bundles two or more predicates by parentheses ().

### `::sys <toupper VAR STRINGS>`

A character string is made into a capital letter.

### `::sys <tolower VAR STRINGS>`

A character string is made into a small letter.

### `::sys <trim VAR STRINGS>`

The blank before and behind the character string is removed and it sets it to the variable.

### `::sys <writenl LIST>`

After outputting LIST, a new line is started.

### `::sys <write LIST>`

```
::sys <w LIST>
```

Outputting LIST.

### `::sys <length VAR LIST>`

The length of LIST is set as VAR.

### `::sys <random VAR>`

A random number is assigned to VAR.

### `::sys <PI VAR>`

The value of a circular constant PI is set as a variable.

### `::sys <sin VAR RADIAN>`

```
::sys <cos VAR RADIAN>
::sys <tan VAR RADIAN>
```

Trigonometric functions

### `::sys <asin VAR VAL>`

```
::sys <acos VAR VAL>
::sys <atan VAR VAL>
::sys <atan2 VAR VAL1 VAL2>
```

Inverse trigonometric function

### `::sys <sinh VAR RADIAN>`

```
::sys <cosh VAR RADIAN>
::sys <tanh VAR RADIAN>
```

Hyperbolic trigonometric functions

### `::sys <asinh VAR VAL>`

```
::sys <acosh VAR VAL>
::sys <atanh VAR VAL>
```

Hyperbolic inverse trigonometric function

### `::sys <e VAR>`

The bottom e of a natural logarithm e is set as a variable.

### `::sys <log VAR VAL>`

```
::sys <log10 VAR VAL>
::sys <exp VAR VAL>
::sys <exp2 VAR VAL>
::sys <exp10 VAR VAL>
::sys <pow VAR VAL1 VAL2>
```

Logarithmic function

### `::sys <sqrt VAR VAL>`

Square root

### `::sys <abs VAR VAL>`

Absolute value

### `::sys <int VAR VAL>`

Integral value

### `::sys <ceil VAR VAL>`

smallest integral value not less than argument

### `::sys <floor VAR VAL>`

largest integral value not greater than argument

### `::sys <trunc VAR VAL>`

round to interger, towards zero

### `::sys <car VAR LIST>`

```
::sys <cdr VAR LIST>
```

car, cdr of LIST

### `::sys <caar VAR LIST>`

car(car(LIST))

### `::sys <cadr VAR LIST>`

car(cdr(LIST))

### `::sys <cdar VAR LIST>`

cdr(car(LIST))

### `::sys <cddr VAR LIST>`

cdr(cdr(LIST))

### `::sys <caaar VAR LIST>`

car(car(car(LIST)))

### `::sys <caadr VAR LIST>`

car(car(cdr(LIST)))

### `::sys <cadar VAR LIST>`

car(cdr(car(LIST)))

### `::sys <caddr VAR LIST>`

car(cdr(cdr(LIST)))

### `::sys <cdaar VAR LIST>`

cdr(car(car(LIST)))

### `::sys <cdadr VAR LIST>`

cdr(car(cdr(LIST)))

### `::sys <cddar VAR LIST>`

cdr(cdr(car(LIST)))

### `::sys <cdddr VAR LIST>`

cdr(cdr(cdr(LIST)))

### `::sys <caaaar VAR LIST>`

car(car(car(car(LIST))))

### `::sys <caaadr VAR LIST>`

car(car(car(cdr(LIST))))

### `::sys <caadar VAR LIST>`

car(car(cdr(car(LIST))))

### `::sys <caaddr VAR LIST>`

car(car(cdr(cdr(LIST))))

### `::sys <cadaar VAR LIST>`

car(cdr(car(car(LIST))))

### `::sys <cadadr VAR LIST>`

car(cdr(car(cdr(LIST))))

### `::sys <caddar VAR LIST>`

car(cdr(cdr(car(LIST))))

### `::sys <cadddr VAR LIST>`

car(cdr(cdr(cdr(LIST))))

### `::sys <cdaaar VAR LIST>`

cdr(car(car(car(LIST))))

### `::sys <cdaadr VAR LIST>`

cdr(car(car(cdr(LIST))))

### `::sys <cdadar VAR LIST>`

cdr(car(cdr(car(LIST))))

### `::sys <cdaddr VAR LIST>`

cdr(car(cdr(cdr(LIST))))

### `::sys <cddaar VAR LIST>`

cdr(cdr(car(car(LIST))))

### `::sys <cddadr VAR LIST>`

cdr(cdr(car(cdr(LIST))))

### `::sys <cdddar VAR LIST>`

cdr(cdr(cdr(car(LIST))))

### `::sys <cddddr VAR LIST>`

cdr(cdr(cdr(cdr(LIST))))

### `::sys <cons VAR LIST1 LIST2>`

Connection of LIST

### `::sys <code CODE-NAME>`

A setup of a character code. UTF8, EUCJP, and SJIS can be specified.

### `::sys <char VAR STRINGS>`

STRINGS is decomposed for every be character, and it is made LIST, and is set as VAR. A multibyte character like a Japanese character is also right, and it is every character.

### `::sys <byte VAR STRINGS>`

STRINGS is decomposed for every character code, and it is made LIST, and is set as VAR.

### `::sys <asciichar VAR STRINGS>`

```
::sys <utf8char VAR STRINGS>
::sys <eucchar VAR STRINGS>
::sys <sjischar VAR STRINGS>
```

STRINGS is decomposed for every character code, and it is made LIST, and is set as VAR.

### `::sys <concat VAR LIST>`

Strings LIST is made to unite, STRINGS is compounded and it is set as VAR.

### `::sys <concatcode VAR LIST>`

Character code LIST is made to unite, STRINGS is compounded and it is set as VAR.

### `::sys <bitand VAR NUMBER1 NUMBER2>`

```
::sys <bitor VAR NUMBER1 NUMBER2>
::sys <bitxor VAR NUMBER1 NUMBER2>
::sys <bitnot VAR NUMBER1>
```

bit operation

### `::sys <shiftl VAR NUMBER SHIFT>`

```
::sys <shiftr VAR NUMBER SHIFT>
```

The bit shift of an integral value. shiftl is shifted to the left and shifutr is shifted to the right.

### `::sys <eq ARG1 ARG2>`

```
::sys <noteq ARG1 ARG2>
::sys <is ARG1 ARG2>
```

Comparison of ARG1 and ARG2

### `::sys <getc VAR>`

One character is inputted into VAR.

### `::sys <putc CHAR>`

One character is outputted.

### `::sys <getline VAR [PRED...]>`

One line is inputted and it is set as VAR. When PRED is set up, PRED is performed by considering a tmp file as an input.

### `::sys <syntax STRINGS PRED...>`

A predicate is performed by making a character string into an input file.

### `::sys <tmpfile VAR>`

Temporary FILE NAME is set as VAR

### `::sys <openr FILE-NAME PRED...>`

The file of FILE-NAME is opened in postscript reading, and PRED is performed.

### `::sys <openw FILE-NAME PRED...>`

The file of FILE-NAME is opened in postscript writing, and PRED is performed.

### `::sys <openwp FILE-NAME PRED...>`

The file of FILE-NAME is opened in postscript writing, and PRED is performed.

### `::sys <http METHOD URL HEADERS BODY STATUS RESP-HEADERS RESP-BODY>`

Performs an HTTPS request to a REST API and sets the HTTP status code, the list of response headers, and the response body.

METHOD is one of GET, POST, PUT, PATCH, DELETE, HEAD, OPTIONS. HEADERS is a list of "Name: value" strings; () means no headers. BODY is a string ("" for none).

For security, the following restrictions apply.

- Only https:// URLs are allowed. TLS certificates are always verified and cannot be disabled. Userinfo (@) and IPv6 literals are not allowed in URLs, and the URL length is limited to 8192 bytes.
- Redirects are not followed (a 3xx status and its headers are returned as-is).
- Hosts that may be accessed must be listed with the --net-allow option (repeatable, comma separated): host, *.domain, host:port or * (*.domain:port and *:port are also accepted). The default port is 443 only when the port is omitted. If --net-allow is not given, or its list is empty, all network access is denied. The option is given on the descartes command line only and cannot be changed from a program.
- Limits: request body 4MiB, response body 8MiB, response headers 256KiB, request headers 64 entries / 16KiB (8192 bytes per header). At most 256 response headers are kept; extra ones are dropped. Timeouts: 10 s connect, 30 s transfer, 45 s overall.
- Control headers such as Host, Content-Length, Transfer-Encoding, Connection, Expect and Proxy-* cannot be specified. Leading and trailing whitespace in header values is trimmed. A HEAD request must not have a body.
- The transfer is performed by the system curl command (/usr/bin/curl etc.) without a shell and with an empty environment, so curl configuration and proxy/CA environment variables have no effect. --net-ca-cert FILE uses FILE as the trusted CA bundle (default: curl's built-in CA store). Authentication headers are never passed in process arguments or written to files. The default User-Agent is "descartes-http".
- Request and response bodies must not contain NUL bytes (binary data is not supported).
- Response headers are returned as a list of "Name: value" strings without the status line (folded lines are joined with a space).
- On failure the predicate returns unknown and the reason is printed to standard error. Not supported on Windows.

### `::sys <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>`

Starts an HTTP server. By default it listens on IPv4 0.0.0.0:PORT. HTTP/1.0 and HTTP/1.1 are supported, including keep-alive and chunked request bodies. Connections are handled one at a time (no parallelism).

MAX-REQUESTS is the number of requests to which a response is sent (error responses count; connections closed without sending anything do not; each request served over a keep-alive connection counts). With 0 the server runs until SIGINT (Ctrl-C) or SIGTERM and then returns true; with 1 or more it returns true after serving that many requests (the last response gets Connection: close).

OPTIONS (optional) is a list of (key value) pairs; `()` uses all defaults.

- "bind": listen address (numeric IPv4 or IPv6, e.g. "127.0.0.1", "::1"); default "0.0.0.0"
- "backlog": listen backlog (1..4096); default 64
- "max-headers": maximum number of request headers (1..10000); default 100
- "max-header-bytes": maximum header block size including the request line in bytes (256..67108864); default 16384
- "max-body": maximum request body bytes (1..1073741824); default 1048576
- "timeout": I/O timeout in seconds for reading requests and writing responses (1..3600); default 10
- "workers": number of worker processes (1..64); default 1. With 2 or more the server prefork()s that many worker processes that each accept and serve connections sequentially. Handler state changed with assert/retract is not shared between workers. MAX-REQUESTS counts the total over all workers; under parallelism the limit can be exceeded by up to about workers-1 requests
- "access-log": path of the access log file. When set, each request appends a line `remote - - [date] "METHOD target HTTP/x.y" status bytes ms` (default off)
- "tls-cert": PEM server certificate file; enables TLS when given (requires "tls-key")
- "tls-key": PEM private key file

TLS uses libssl.so.3 or libssl.so (on Windows libssl-3-x64.dll / libssl-3.dll together with libcrypto-3-x64.dll / libcrypto-3.dll, placed next to the exe or on the DLL search path) loaded at run time with dlopen/LoadLibrary (no OpenSSL headers or link flags are needed at build time). If the library is missing or the certificate/key cannot be loaded, it is a usage error. A TLS listener does not accept plain HTTP connections.

HANDLER is an atom naming a predicate. For each request the server calls `<HANDLER REQUEST RESPONSE>`. The handler must unify RESPONSE with `(STATUS HEADERS BODY)`:

- STATUS: a number from 200 to 599
- HEADERS: a list of "Name: value" strings; `()` means no headers. Content-Length, Transfer-Encoding and Connection cannot be set (the server sets them)
- BODY: a string (no NUL bytes)

REQUEST is a list of (key value) pairs (the same shape as a `<json>` object, so `<jsonpath>` and `<findlist>` work on it):

- "method": the request method
- "target": the request target (e.g. "/echo?x=1")
- "path": the path without the query
- "query": everything after `?` (not decoded)
- "version": "HTTP/1.1" or "HTTP/1.0"
- "headers": list of `((name value) ...)` pairs (names lowercased, values trimmed)
- "body": the request body
- "remote": the client IP address (IPv4 or IPv6)

Limits and behaviour:

- Default limits: header block including the request line up to 16KiB (431), 100 headers (431), target up to 8192 bytes (400), body up to 1MiB (413). The max-headers, max-header-bytes and max-body options change these.
- Only origin-form targets starting with "/" are accepted (except "*" in "OPTIONS *"); other forms or targets containing control characters or spaces return 400
- Bodies support Content-Length and Transfer-Encoding: chunked. Chunk extensions are ignored and trailers are read and discarded (trailers count toward the header count and header block limits). A Transfer-Encoding other than chunked returns 501, multiple Transfer-Encoding headers return 400, Transfer-Encoding together with Content-Length returns 400, conflicting Content-Length values return 400, and a decoded body over max-body returns 413
- HTTP/1.1 requires a Host header. Multiple Host headers or an invalid Host value (empty, containing spaces or disallowed characters, bad port, etc.) return 400. The value must be a hostname (letters, digits, - . _) or a [IPv6] literal, optionally followed by :port. Control characters in header values and invalid header names/characters also return 400; repeated header names are kept in order in headers (not merged; duplicate Host is 400 as noted)
- If Content-Length or chunked is present, the body is read for methods other than POST/PUT too
- Responses to HEAD requests carry no body (Content-Length is still sent)
- The server does not add Date or Server headers automatically
- Methods: GET, POST, PUT, PATCH, DELETE, HEAD, OPTIONS only (others return 405 with an Allow header)
- Expect: 100-continue is supported; any other Expect value returns 417; folded header lines are rejected (400)
- When the handler returns 204 or 304, no body is sent and no Content-Length is added (a handler body is discarded)
- The response status line is always HTTP/1.1, even for HTTP/1.0 requests
- keep-alive: For HTTP/1.1 the response has Connection: keep-alive unless the request has Connection: close, and the same connection serves the next request. For HTTP/1.0 the connection is kept only when the request has Connection: keep-alive. Pipelined requests already in the buffer are processed in order while the connection stays open. After an error response (400/408/413/431/500 etc.) and on the last response when MAX-REQUESTS is reached, Connection: close is sent and the connection is closed
- Reading a request and writing a response time out after the timeout option (default 10 seconds). A read timeout returns 408, except that a connection that has sent nothing (just connected or idle keep-alive) is closed without a response. A write timeout closes the connection. These are I/O limits only: handler execution time is not limited (since connections are handled sequentially, a long-blocking handler stalls the whole server)
- With workers = 1 (default) connections are handled one at a time (no parallelism); one slow client can delay all requests for up to the timeout. With workers >= 2 that many worker processes handle connections in parallel. When exposing the server to the internet, put a reverse proxy such as nginx or Caddy in front to terminate TLS and provide connection buffering, concurrency limits and timeouts, and use the bind option or a firewall to allow only loopback or internal networks to reach descartes (the default bind is 0.0.0.0). See example/httpd-nginx.conf and example/httpd-Caddyfile for configuration samples
- If the handler fails, returns an invalid response, or raises syserr inside the handler (e.g. an argument usage error), 500 Internal Server Error is sent and the reason is printed to standard error; the server keeps running
- HTTPS is not supported unless tls-cert/tls-key are given; terminate TLS with nginx/Caddy in front or enable TLS with those options
- SIGINT and SIGTERM perform a graceful shutdown: stop accepting new connections, finish the current handler and response, close idle keep-alive connections, then return true (a running handler is waited for)
- Works on Windows too (built with mingw-w64 via Makefile.mingw64, using Winsock2). On Windows only workers=1 is supported (workers > 1 is a usage error) and SIGINT/SIGTERM/SIGBREAK (console Ctrl-C / Ctrl-Break) are handled through the C runtime signal().

Example:

```
<handle #req #res>
    ::sys <jsonpath #path #req ("path")>
    ::sys <concat #body ("path: " #path)>
    <is #res (200 ("Content-Type: text/plain; charset=utf-8") #body)>;

? ::sys <httpd 8080 0 handle>;
```

With options (localhost only, body up to 64KiB, timeout 5 seconds):

```
? ::sys <httpd 8080 0 handle (("bind" "127.0.0.1") ("max-body" 65536) ("timeout" 5))>;
```

### Streaming (SSE/chunked responses) and WebSocket

Inside a handler the following predicates write a response incrementally (chunked transfer). A handler that streams or uses WebSocket unifies its RESPONSE variable with the atom `streamed`.

- `::sys <httpstream STATUS HEADERS>`: sends the response headers with chunked transfer and starts streaming. STATUS is 200..599 (not 204/304/1xx or HEAD); HEADERS is a list of "Name: value" strings. Connection and Transfer-Encoding are set by the server. If the handler fails afterwards or does not return `streamed`, the connection is closed.
- `::sys <httpstreamsend STRING>`: sends one chunk (an empty string does nothing). On a write failure it returns unknown (useful to detect a disconnected client).
- `::sys <httpstreamend>`: sends the terminating zero chunk. If omitted and the handler succeeds with `streamed`, the server sends it automatically.
- `::sys <wsaccept>`: validates a WebSocket upgrade request (GET, HTTP/1.1, Upgrade: websocket, Sec-WebSocket-Key, Sec-WebSocket-Version: 13) and sends 101 Switching Protocols with Sec-WebSocket-Accept.
- `::sys <wssend STRING>`: sends a text frame.
- `::sys <wsrecv VAR>`: receives the next text message into VAR. Ping frames are answered with pong automatically and fragmented (continuation) frames are joined. Binary frames and text containing NUL are not supported (returns unknown and closes the connection). A close frame returns unknown. A read exceeding the timeout option also returns unknown.

SSE example:

```
<sse #req #res>
    ::sys <httpstream 200 ("Content-Type: text/event-stream" "Cache-Control: no-cache")>
    ::sys <httpstreamsend "data: first

">
    ::sys <httpstreamsend "data: second

">
    <is #res streamed>;

? ::sys <httpd 8080 0 sse>;
```

WebSocket echo example:

```
<ws #req #res>
    ::sys <wsaccept>
    ::sys <wsrecv #msg>
    ::sys <concat #reply ("echo: " #msg)>
    ::sys <wssend #reply>
    <is #res streamed>;

? ::sys <httpd 8080 0 ws>;
```

### `::sys <staticfile VAR ROOT PATH>`

Reads the file under ROOT addressed by PATH and unifies VAR with the response term `(STATUS HEADERS BODY)`. PATH is percent-decoded (`%XX`) and split on `/`; path components `.` or `..` return 403, and symlinks escaping ROOT also return 403. For a directory, `index.html` is tried.

- Success: 200 with Content-Type from the extension (html/css/js/json/txt/xml/svg/png/jpg/gif/ico/webp/wasm/pdf, otherwise application/octet-stream), `X-Content-Type-Options: nosniff`, and the file body
- Missing file: 404 / outside ROOT or unreadable: 403 / larger than 16MiB: 413
- Files containing NUL bytes (binary) cannot be represented as string atoms and return 415
- Works on Windows too (symlinks and junctions are resolved with GetFinalPathNameByHandleW and escapes outside ROOT return 403). ROOT may contain Japanese or spaces and is interpreted using the program encoding (-u UTF-8 or the default SJIS); URL paths are decoded as UTF-8.

### `::sys <cookieparse VAR STRING>`

Parses a Cookie header value (e.g. `a=1; b=2`) into a list of pairs `(("a" "1") ("b" "2"))` and sets VAR to it. Names and values are trimmed, and surrounding double quotes around a value are removed. Elements without `=` or with an empty name are ignored.

### `::sys <hmacsha256 VAR STRING KEY>`

Computes the HMAC-SHA256 of STRING with KEY as lowercase hex (64 characters) and sets VAR to it. Useful for signing cookies or verifying session tokens.

### `::sys <urlencode VAR STRING>`

Percent-encodes STRING for use in a URL query and sets it to VAR. Alphanumerics and - _ . ~ are kept as-is.

### `::sys <urldecode VAR STRING>`

Percent-decodes STRING and sets it to VAR (`%XX` becomes one byte). Invalid percent sequences are kept as they are and `+` is not converted to a space. `%00` (NUL) is not supported: the predicate returns unknown and prints the reason to standard error.

Example:

```
? ::sys <urldecode #s "a%20b%26c"> ::sys <writenl #s>;
```

### `::sys <htmlescape VAR STRING>`

Escapes HTML special characters in STRING and sets the result to VAR: `&` -> `&amp;`, `<` -> `&lt;`, `>` -> `&gt;`, `"` -> `&quot;`, `'` -> `&#39;`. Use it in an HTTP handler before embedding input into HTML.

Example:

```
<handle #req #res>
    ::sys <jsonpath #query #req ("query")>
    ::sys <split #p #query "=">
    <is #p (#k #v)>
    ::sys <htmlescape #safe #v>
    ::sys <concat #body ("<p>" #safe "</p>")>
    <is #res (200 ("Content-Type: text/html; charset=utf-8") #body)>;
```

### `::sys <json VAR STRING>`

Parses a JSON string and sets VAR to the data.

- An object becomes a list of (key value) pairs, e.g. `{"a":1,"b":2}` becomes `(("a" 1) ("b" 2))`. An empty object becomes `()`. If a key is repeated, all pairs are kept in input order (<findlist> returns the first one).
- An array becomes a list of values, e.g. `[1,"x"]` becomes `(1 "x")`. An empty array becomes `()`.
- A string becomes a string atom (the escapes `\"` `\\` `\/` `\b` `\f` `\n` `\r` `\t` and `\uXXXX` are decoded; surrogate pairs are combined and a lone surrogate becomes U+FFFD). A `\u0000` escape is rejected as a parse error.
- A number becomes a numeric atom (integers as integers, fractions and exponents as floating point).
- An integer that overflows the integer range becomes a floating-point atom; a number too large even for floating point is kept as a string atom holding its original text.
- true, false and null become atoms named true, false and null.

On malformed JSON it returns unknown and prints the reason to standard error. Nesting is limited to 256 levels.

Example:

```
? ::sys <json #v '{"name":"descartes","tags":["logic","prolog"]}'>
  ::sys <findlist #p "name" #v>
  ::sys <cadr #name #p>
  ::sys <writenl #name>;
```

### `::sys <jsonpath VAR JSON PATH>`

Looks up the value addressed by PATH in JSON data produced by `<json>` (or data of the same shape) and sets VAR to it. PATH is a list whose elements are object keys (strings) or array indices (0-based numbers).

Digits-only path elements are treated as array indices. Use `<findlist>` to look up an object key that consists only of digits. When the path is not found the predicate returns unknown. The empty path `()` returns the whole data. A PATH that is not a list, or that contains a non-atom element, causes a usage error.

Example:

```
? ::sys <json #v '{"choices":[{"message":{"content":"hello"}}]}'>
  ::sys <jsonpath #c #v ("choices" 0 "message" "content")>
  ::sys <writenl #c>;
```

### `::sys <jsonencode VAR TERM>`

Encodes TERM as a JSON string and sets it to VAR.

- An atom true, false or null is written as that literal.
- An atom that has JSON number syntax (-? digits, fraction, exponent) is written as a number. Any other atom is written as a JSON string (quotes, backslash and control characters are escaped).
- A list whose elements are all 2-element lists starting with an atom becomes an object `{key:value,...}`; any other list becomes an array `[...]`. The empty list `()` becomes `[]` (it cannot be distinguished from an empty object).
- Nesting is limited to 256 levels. For a term that cannot be encoded (an unbound variable or a predicate), the predicate returns unknown and prints the reason to standard error.

Numbers and strings are both atoms and cannot be distinguished, so a numeric-looking string ("123") is written as a number. A list of 2-element lists with digits-only keys is treated as an object.

Example:

```
? ::sys <json #v '{"name":"descartes","tags":["logic","prolog"]}'>
  ::sys <jsonencode #j #v>
  ::sys <writenl #j>;
```

### `::sys <gettime VAR>`

The present time is set as a variable by a micro second bit.

### `::sys <time VAR>`

List of (the user time, sys time, and elapsed time) of the predicate under execution is set as a variable.

### `::sys <date VAR>`

Time is set as a variable.

### `::sys <sleep SEC>`

Sleep is done during SEC second.

### `::sys <usleep SEC>`

Sleep is done during micro SEC second.

### `::sys <pause>`

It waits until Enter is pushed.

### `::sys <uname VAR>`

The information on a system is set as VAR.

### `::sys <countnode VAR>`

The number of nodes currently used is set as VAR.

### `::sys <gc>`

A garbage collector is started.
