/*
 * lib include module program copyright (C) 2009 - 2026 H.Niwa
 */

/*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <setjmp.h>

#include <errno.h>

#include <string>
#include <complex>

#include "syserr.h"

#include "bin_node.h"
#include "gc.h"
#include "var.h"
#include "pred.h"
#include "context.h"
#include "unify.h"
#include "sysmodule.h"
#include "matrix.h"
#include "opcall.h"
#include "lib_include.h"

#define MAXPATHLEN 4096

extern FILE* MksTemp(char* templ);

extern const char* liblist;
extern const char* libsys;
extern const char* libcurses;
extern const char* libcompiler;
extern const char* libmatrix;
extern const char* libgenerator;


FILE* lib_include(const char* s, char* &fname)
{
	std::string slib = s;

	if (slib == "list") {
		return savelibtmpfile(liblist, fname);
	} else if (slib == "compiler") {
		return savelibtmpfile(libcompiler, fname);
	} else if (slib == "matrix") {
		return savelibtmpfile(libmatrix, fname);
#if HAVE_LIBNCURSES && !defined(__MINGW32__)
	} else if (slib == "curses") {
		return savelibtmpfile(libcurses, fname);
#endif
	} else if (slib == "generator") {
		return savelibtmpfile(libgenerator, fname);
	}

	return NULL;
}

FILE* savelibtmpfile(const char* s, char* &fname)
{
	static char tmpfilename[MAXPATHLEN];
	snprintf(tmpfilename, sizeof(tmpfilename), "%s/descXXXXXX", tmppath);
	FILE* fd = MksTemp(tmpfilename);
	if (fd == NULL) {
		syserr("tmpfile : cannot open tmp file \n");
		return 0;
	}
	
	for (; *s != 0; s++) {
		fputc(*s, fd);
	}
	rewind(fd);
	fname = strdup(tmpfilename);
	if (fname == NULL) {
		fclose(fd);
		unlink(tmpfilename);
		syserr("tmpfile : can't get memory \n");
		return 0;
	}
	return fd;
}



/* ---------- list module ---------------------- */
const char* liblist 
	=
"<append #X () #X >;"
"<append (#A : #Z) (#A : #X)  #Y>"
	"<append #Z #X #Y >;"
"<reverse () ()>;"
"<reverse #r (#x: #l) >	"
	"<reverse #r1 #l >"
	"<append #r #r1 (#x) >;"
"<member #x (#x : #rest)>;"
"<member #x (#y : #rest)>"
	"<member #x #rest>;"
"<last #x (#x)>;"
"<last #x (_:#list)>"
	"<last #x #list>;"
"<flatten () ()>;"
"<flatten #list (#x:#l)>"
	"::sys <isList #x>"
	"<flatten #list1 #x>"
	"<flatten #list2 #l>"
	"<append #list #list1 #list2>;"
"<flatten #list (#x:#l) >"
	"<flatten #list2 #l>"
	"<append #list (#x) #list2>;"
"<difference () () _ >;"
"<difference #diff (#x:#set1) #set2 >"
	"<member #x #set2>"
	"<difference #diff #set1 #set2>;"
"<difference (#x : #diff) (#x:#set1) #set2>"
	"<difference #diff #set1 #set2>;"
"<equal_sets #set1 #set2>"
	"<difference () #set1 #set2>"
	"<difference () #set2 #set1>;"
"<intersect () () _ >;"
"<intersect (#x:#int) (#x:#set1) #set2>"
	"<member #x #set2>"
	"<intersect #int #set1 #set2>;"
"<intersect #int (_:#set1) #set2>"
	"<intersect #int #set1 #set2>;"
"<union #out () #out>;"
"<union #out (#x : #in1) #in2>"
	"<member #x #in2>"
	"<union #out #in1 #in2>;"
"<union (#x : #out) (#x : #in1) #in2>"
	"<union #out #in1 #in2>;"
"<subset () #set>;"
"<subset (#x : #subset) #set>"
	"<member #x #set>"
	"<subset #subset #set>;"
"<join () () ()>;"
"<join (#x #y : #out) (#x : #in1) (#y : #in2)>"
	"<join #out #in1 #in2>;"
"<occurs 0 _ ()>;"
"<occurs #n #e (#e : #list)>"
	"<occurs #m #e #list>"
	"<let #n = #m+1>;"
"<occurs #n #e (_ : #list)>"
	"<occurs #n #e #list>;"
	;


const char* libsys =
"<args:#x><opcall 1:#x>;"
"<DLIBPATH:#x><opcall 2:#x>;"
"<cutall:#x><opcall 3:#x>;"
"<mkpred:#x><opcall 4:#x>;"
"<writenl:#x><opcall 5:#x>;"
"<writeln:#x><opcall 6:#x>;"
"<print:#x><opcall 7:#x>;"
"<write:#x><opcall 8:#x>;"
"<isNil:#x><opcall 9:#x>;"
"<isAtom:#x><opcall 10:#x>;"
"<isList:#x><opcall 11:#x>;"
"<isPred:#x><opcall 12:#x>;"
"<isVar:#x><opcall 13:#x>;"
"<isUndefVar:#x><opcall 14:#x>;"
"<isFloat:#x><opcall 15:#x>;"
"<isInteger:#x><opcall 16:#x>;"
"<isInf:#x><opcall 17:#x>;"
"<isNan:#x><opcall 18:#x>;"
"<finte:#x><opcall 19:#x>;"
"<isTrue:#x><opcall 20:#x>;"
"<isFalse:#x><opcall 21:#x>;"
"<isUnknown:#x><opcall 22:#x>;"
"<max:#x><opcall 23:#x>;"
"<min:#x><opcall 24:#x>;"
"<maxf:#x><opcall 25:#x>;"
"<minf:#x><opcall 26:#x>;"
"<sum:#x><opcall 27:#x>;"
"<sumf:#x><opcall 28:#x>;"
"<avg:#x><opcall 29:#x>;"
"<avgf:#x><opcall 30:#x>;"
"<regex:#x><opcall 31:#x>;"
"<sub:#x><opcall 32:#x>;"
"<gsub:#x><opcall 33:#x>;"
"<split:#x><opcall 34:#x>;"
"<toupper:#x><opcall 35:#x>;"
"<tolower:#x><opcall 36:#x>;"
"<length:#x><opcall 37:#x>;"
"<random:#x><opcall 38:#x>;"
"<real:#x><opcall 39:#x>;"
"<image:#x><opcall 40:#x>;"
"<arg:#x><opcall 41:#x>;"
"<norm:#x><opcall 42:#x>;"
"<conj:#x><opcall 43:#x>;"
"<polar:#x><opcall 44:#x>;"
"<sin:#x><opcall 45:#x>;"
"<cos:#x><opcall 46:#x>;"
"<tan:#x><opcall 47:#x>;"
"<asin:#x><opcall 48:#x>;"
"<acos:#x><opcall 49:#x>;"
"<atan:#x><opcall 50:#x>;"
"<atan2:#x><opcall 51:#x>;"
"<sinh:#x><opcall 52:#x>;"
"<cosh:#x><opcall 53:#x>;"
"<tanh:#x><opcall 54:#x>;"
"<asinh:#x><opcall 55:#x>;"
"<acosh:#x><opcall 56:#x>;"
"<atanh:#x><opcall 57:#x>;"
"<log:#x><opcall 58:#x>;"
"<log10:#x><opcall 59:#x>;"
"<exp:#x><opcall 60:#x>;"
"<exp2:#x><opcall 61:#x>;"
"<exp10:#x><opcall 62:#x>;"
"<pow:#x><opcall 63:#x>;"
"<sqrt:#x><opcall 64:#x>;"
"<abs:#x><opcall 65:#x>;"
"<PI:#x><opcall 66:#x>;"
"<e:#x><opcall 67:#x>;"
"<int:#x><opcall 68:#x>;"
"<floor:#x><opcall 69:#x>;"
"<ceil:#x><opcall 70:#x>;"
"<trunc:#x><opcall 71:#x>;"
"<car:#x><opcall 72:#x>;"
"<cdr:#x><opcall 73:#x>;"
"<caar:#x><opcall 74:#x>;"
"<cadr:#x><opcall 75:#x>;"
"<cdar:#x><opcall 76:#x>;"
"<cddr:#x><opcall 77:#x>;"
"<caaar:#x><opcall 78:#x>;"
"<caadr:#x><opcall 79:#x>;"
"<cadar:#x><opcall 80:#x>;"
"<caddr:#x><opcall 81:#x>;"
"<cdaar:#x><opcall 82:#x>;"
"<cdadr:#x><opcall 83:#x>;"
"<cddar:#x><opcall 84:#x>;"
"<cdddr:#x><opcall 85:#x>;"
"<caaaar:#x><opcall 86:#x>;"
"<caaadr:#x><opcall 87:#x>;"
"<caadar:#x><opcall 88:#x>;"
"<caaddr:#x><opcall 89:#x>;"
"<cadaar:#x><opcall 90:#x>;"
"<cadadr:#x><opcall 91:#x>;"
"<caddar:#x><opcall 92:#x>;"
"<cadddr:#x><opcall 93:#x>;"
"<cdaaar:#x><opcall 94:#x>;"
"<cdaadr:#x><opcall 95:#x>;"
"<cdadar:#x><opcall 96:#x>;"
"<cdaddr:#x><opcall 97:#x>;"
"<cddaar:#x><opcall 98:#x>;"
"<cddadr:#x><opcall 99:#x>;"
"<cdddar:#x><opcall 100:#x>;"
"<cddddr:#x><opcall 101:#x>;"
"<cons:#x><opcall 102:#x>;"
"<nth:#x><opcall 103:#x>;"
"<code:#x><opcall 104:#x>;"
"<char:#x><opcall 105:#x>;"
"<byte:#x><opcall 106:#x>;"
"<asciichar:#x><opcall 107:#x>;"
"<utf8char:#x><opcall 108:#x>;"
"<eucchar:#x><opcall 109:#x>;"
"<sjischar:#x><opcall 110:#x>;"
"<concat:#x><opcall 111:#x>;"
"<concatcode:#x><opcall 112:#x>;"
"<leftstr:#x><opcall 113:#x>;"
"<rightstr:#x><opcall 114:#x>;"
"<substr:#x><opcall 115:#x>;"
"<insertstr:#x><opcall 116:#x>;"
"<bitand:#x><opcall 117:#x>;"
"<bitor:#x><opcall 118:#x>;"
"<bitxor:#x><opcall 119:#x>;"
"<bitnot:#x><opcall 120:#x>;"
"<shiftl:#x><opcall 121:#x>;"
"<shiftr:#x><opcall 122:#x>;"
"<eq:#x><opcall 123:#x>;"
"<noteq:#x><opcall 124:#x>;"
"<is:#x><opcall 125:#x>;"
"<getc:#x><opcall 126:#x>;"
"<putc:#x><opcall 127:#x>;"
"<getline:#x><opcall 128:#x>;"
"<syntax:#x><opcall 129:#x>;"
"<tmpfile:#x><opcall 130:#x>;"
"<line:#x><opcall 131:#x>;"
"<openr:#x><opcall 132:#x>;"
"<openw:#x><opcall 133:#x>;"
"<openwp:#x><opcall 134:#x>;"
"<gettime:#x><opcall 135:#x>;"
"<time:#x><opcall 136:#x>;"
"<date:#x><opcall 137:#x>;"
"<sleep:#x><opcall 138:#x>;"
"<usleep:#x><opcall 139:#x>;"
"<pause:#x><opcall 140:#x>;"
"<basename:#x><opcall 141:#x>;"
"<dirname:#x><opcall 142:#x>;"
"<suffix:#x><opcall 143:#x>;"
"<clear:#x><opcall 144:#x>;"
"<uname:#x><opcall 145:#x>;"
"<countnode:#x><opcall 146:#x>;"
"<gc:#x><opcall 147:#x>;"
	;

const char* libcurses =
"<start:#x><opcall 501:#x>;"
"<mvprintw:#x><opcall 502:#x>;"
"<printw:#x><opcall 503:#x>;"
"<refresh:#x><opcall 504:#x>;"
"<move:#x><opcall 505:#x>;"
"<cbreak:#x><opcall 506:#x>;"
"<nocbreak:#x><opcall 507:#x>;"
"<raw:#x><opcall 508:#x>;"
"<noraw:#x><opcall 509:#x>;"
"<echo:#x><opcall 510:#x>;"
"<noecho:#x><opcall 511:#x>;"
"<erase:#x><opcall 512:#x>;"
"<clear:#x><opcall 513:#x>;"
"<getch:#x><opcall 514:#x>;"
"<ungetch:#x><opcall 515:#x>;"
"<getstr:#x><opcall 516:#x>;"
"<inch:#x><opcall 517:#x>;"
"<instr:#x><opcall 518:#x>;"
"<isendwin:#x><opcall 519:#x>;"
"<beep:#x><opcall 520:#x>;"
"<flash:#x><opcall 521:#x>;"
"<hline:#x><opcall 522:#x>;"
"<vline:#x><opcall 523:#x>;"
"<keypad:#x><opcall 524:#x>;"
"<scrollok:#x><opcall 525:#x>;"
"<scrl:#x><opcall 526:#x>;"
"<LINES:#x><opcall 527:#x>;"
"<COLS:#x><opcall 528:#x>;"
"<delch:#x><opcall 529:#x>;"
"<mvdelch:#x><opcall 530:#x>;"
"<clrtobot:#x><opcall 531:#x>;"
"<clrtoeol:#x><opcall 532:#x>;"
"<border:#x><opcall 533:#x>;"
	;

const char* libcompiler =
"<CheckReserved:#x><opcall 601:#x>;"
"<GetVar:#x><opcall 602:#x>;"
"<AddVar:#x><opcall 603:#x>;"
"<CheckVar:#x><opcall 604:#x>;"
"<NewFunc:#x><opcall 605:#x>;"
"<EndFunc:#x><opcall 606:#x>;"
	;

const char* libmatrix =
"<zero:#x><opcall 701:#x>;"
"<unit:#x><opcall 702:#x>;"
"<i:#x><opcall 702:#x>;"
"<set:#x><opcall 703:#x>;"
"<display:#x><opcall 704:#x>;"
"<add:#x><opcall 705:#x>;"
"<sub:#x><opcall 706:#x>;"
"<mul:#x><opcall 707:#x>;"
"<mulscalar:#x><opcall 708:#x>;"
"<divscalar:#x><opcall 709:#x>;"
"<transpose:#x><opcall 710:#x>;"
"<t:#x><opcall 710:#x>;"
"<equal:#x><opcall 711:#x>;"
"<notequal:#x><opcall 712:#x>;"
"<dimentions:#x><opcall 713:#x>;"
"<getrow:#x><opcall 714:#x>;"
"<getcolumn:#x><opcall 715:#x>;"
"<swaprow:#x><opcall 716:#x>;"
"<swapcolumn:#x><opcall 717:#x>;"
"<rangerow:#x><opcall 718:#x>;"
"<rangecolumn:#x><opcall 719:#x>;"
"<range:#x><opcall 720:#x>;"
"<ismatrix:#x><opcall 721:#x>;"
"<isvector:#x><opcall 722:#x>;"
"<issquare:#x><opcall 723:#x>;"
"<isnull:#x><opcall 724:#x>;"
"<isdiagonal:#x><opcall 725:#x>;"
"<issymmetric:#x><opcall 726:#x>;"
"<isregular:#x><opcall 727:#x>;"
"<issingular:#x><opcall 728:#x>;"
"<det:#x><opcall 729:#x>;"
"<inv:#x><opcall 730:#x>;"
"<random:#x><opcall 731:#x>;"
"<getval:#x><opcall 732:#x>;"
"<setval:#x><opcall 733:#x>;"
"<solve:#x><opcall 734:#x>;"
"<eigen:#x><opcall 735:#x>;"
"<fourier:#x><opcall 736:#x>;"
"<invfourier:#x><opcall 737:#x>;"
"<RowSortAscend:#x><opcall 738:#x>;"
"<RowSortDescend:#x><opcall 739:#x>;"
"<ColumnSortAscend:#x><opcall 740:#x>;"
"<ColumnSortDescend:#x><opcall 741:#x>;"
"<copy:#x><opcall 742:#x>;"
	;

const char* libgenerator =
"<perm_rep:#x><opcall 801:#x>;"
"<combi_rep:#x><opcall 802:#x>;"
"<permutation:#x><opcall 803:#x>;"
"<combination:#x><opcall 804:#x>;"
"<permutationAll:#x><opcall 805:#x>;"
"<combinationAll:#x><opcall 806:#x>;"
	;

/* ------------------------------------------------------------------ */
/* Built-in webui library                                             */
/* ------------------------------------------------------------------ */

/*
 * libwebui is the Descartes source of the webui library (formerly
 * example/webui).  It is loaded into the main program module on the
 * first call of a webui_* predicate (GoalIsWebui + LoadWebuiPrelude in
 * unify.c), so no <load> is needed and the library can call the
 * application predicate <webui_app> in the same module.
 * See docj/webui.md.
 */
const char* libwebui = R"DESCARTES_WEBUI(
/*
 * webui - a small Streamlit-like web UI library for the Descartes language.
 *
 * webui is built into descartes: the predicates below (webui_*) are loaded
 * into the main program module automatically on first use; no <load> or
 * <include> is needed.
 *
 * Usage:
 *
 *   <webui_app>
 *       <webui_title "Counter">
 *       <webui_button "inc" "+1" #clicked>
 *       <webui_session_get "count" 0 #count>
 *       ( <is #clicked 1> <#n = #count + 1> <webui_session_set "count" #n>
 *       | <is #n #count> )
 *       <webui_text ("count = " #n)>
 *       ;
 *
 *   ? <webui_serve 8080>;
 *
 * Define <webui_app> before the <webui_serve> query.  The library lives in
 * the same module as the app so that its handler can call <webui_app>.
 *
 * The server calls <webui_app> on every request (the "rerun" model).
 * Output is produced by the webui_* widget predicates below, which append
 * HTML to a per-request buffer.  Session state is kept per browser session
 * in the descartes database (assert/retract) and is keyed by a cookie.
 * State lives in the worker process: with "workers" > 1 the state is not
 * shared between workers (see docj/webui.md).
 *
 * Widgets:
 *   <webui_title TEXT>                  h1 (also sets the page title)
 *   <webui_heading TEXT>                h2
 *   <webui_subheading TEXT>             h3
 *   <webui_text CONTENT>                paragraph (CONTENT is a string or a
 *                                       list for <concat>)
 *   <webui_html HTML>                   raw HTML (not escaped)
 *   <webui_separator>                   <hr>
 *   <webui_link HREF LABEL>             link
 *   <webui_code TEXT>                   <pre>
 *   <webui_input KEY LABEL DEFAULT VAL>       text input, VAL = current value
 *   <webui_textarea KEY LABEL DEFAULT VAL>    textarea
 *   <webui_number KEY LABEL DEFAULT VAL>      number input, VAL = number
 *   <webui_checkbox KEY LABEL DEFAULT VAL>    checkbox, VAL = 1 or 0
 *   <webui_select KEY LABEL OPTIONS DEFAULT VAL>  select, OPTIONS is a list of
 *                                       values or (value label) pairs
 *   <webui_slider KEY LABEL MIN MAX DEFAULT VAL>  range input, VAL = number
 *   <webui_button KEY LABEL CLICKED>    submit button, CLICKED = 1 on the
 *                                       rerun caused by clicking it, else 0
 *   <webui_table HEADER ROWS>           table (HEADER is a list or (), ROWS
 *                                       is a list of cell lists)
 *
 * Session state:
 *   <webui_session_get KEY DEFAULT VAL>
 *   <webui_session_set KEY VAL>
 *
 * Entry point:
 *   <webui_serve PORT>                  listen on 127.0.0.1:PORT
 *   <webui_serve PORT OPTIONS>          OPTIONS is passed to <httpd>
 *                                       (e.g. (("bind" "0.0.0.0") ("workers" 4)))
 */

/* ------------------------------------------------------------------ */
/* helpers                                                            */
/* ------------------------------------------------------------------ */

/* CONTENT as a string: a list is concatenated, anything else is used as is */
<webui_tostr #x #s>
    ( ::sys <isList #x> ::sys <concat #s #x>
    | <is #s #x> );

/* escape an arbitrary content value for HTML text / attribute value */
<webui_esc #x #e>
    <webui_tostr #x #s>
    ::sys <htmlescape #e #s>;

/* append one HTML fragment to the per-request render buffer */
<webui_emit #html>
    <webui_buf #cur>
    ::sys <concat #new (#cur #html)>
    <retractpred <webui_buf #cur>>
    <assertz <webui_buf #new>>;

/* ------------------------------------------------------------------ */
/* session state                                                      */
/* ------------------------------------------------------------------ */

<webui_setvar #sid #key #val>
    ( <webui_sess #sid #key #old>
      <retractpred <webui_sess #sid #key #old>>
    | <true> )
    <assertz <webui_sess #sid #key #val>>;

<webui_getvar #sid #key #default #val>
    ( <webui_sess #sid #key #val>
    | <is #val #default> );

<webui_session_get #key #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #val>;

<webui_session_set #key #val>
    <webui_cur #sid>
    <webui_setvar #sid #key #val>;

/* ------------------------------------------------------------------ */
/* text and layout widgets                                            */
/* ------------------------------------------------------------------ */

<webui_title #x>
    <webui_esc #x #e>
    ( <retractpred <webui_title_fact #old>> | <true> )
    <assertz <webui_title_fact #e>>
    ::sys <concat #h ('<h1 class="webui-title">' #e '</h1>')>
    <webui_emit #h>;

<webui_heading #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<h2 class="webui-heading">' #e '</h2>')>
    <webui_emit #h>;

<webui_subheading #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<h3 class="webui-subheading">' #e '</h3>')>
    <webui_emit #h>;

<webui_text #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<p class="webui-text">' #e '</p>')>
    <webui_emit #h>;

<webui_html #raw>
    <webui_tostr #raw #s>
    <webui_emit #s>;

<webui_separator>
    <webui_emit '<hr class="webui-sep">'>;

<webui_link #href #label>
    <webui_esc #label #el>
    <webui_esc #href #eh>
    ::sys <concat #h ('<p class="webui-text"><a href="' #eh '">' #el '</a></p>')>
    <webui_emit #h>;

<webui_code #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<pre class="webui-code">' #e '</pre>')>
    <webui_emit #h>;

/* ------------------------------------------------------------------ */
/* form widgets                                                       */
/* ------------------------------------------------------------------ */

<webui_field #key #label #control #html>
    <webui_esc #key #ek>
    <webui_esc #label #el>
    ::sys <concat #html (
        '<div class="webui-field" id="f-' #ek '"><label for="w-' #ek '">' #el '</label>'
        #control '</div>')>;

<webui_input #key #label #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #val>
    <webui_esc #val #ev>
    <webui_esc #key #ek>
    ::sys <concat #ctl (
        '<input type="text" id="w-' #ek '" name="' #ek '" value="' #ev '" autocomplete="off">')>
    <webui_field #key #label #ctl #html>
    <webui_emit #html>;

<webui_textarea #key #label #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #val>
    <webui_esc #val #ev>
    <webui_esc #key #ek>
    ::sys <concat #ctl (
        '<textarea id="w-' #ek '" name="' #ek '" rows="5">' #ev '</textarea>')>
    <webui_field #key #label #ctl #html>
    <webui_emit #html>;

/* is S an integer string (optional leading '-', 1..18 digits)?
   <let> raises "not a number" (which aborts an httpd handler) on a bad
   string, so the string is checked before any arithmetic.  The length
   cap keeps a huge digit string from recursing once per digit (which
   would block the worker) and keeps the value inside a 64-bit integer. */
<webui_digit #c>
    ( <is #c '0'> | <is #c '1'> | <is #c '2'> | <is #c '3'> | <is #c '4'>
    | <is #c '5'> | <is #c '6'> | <is #c '7'> | <is #c '8'> | <is #c '9'> );

<webui_isnum_l #s #i #len>
    <compare #i < #len>
    ::sys <substr #c #s #i 1>
    ( <webui_digit #c>
    | <is #i 0> <is #c '-'> )
    <#j = #i + 1>
    <webui_isnum_l #s #j #len>;
<webui_isnum_l #s #e #e>;

<webui_isnum #s>
    ::sys <strlen #len #s>
    <compare #len > 0>
    <compare #len <= 18>
    <webui_isnum_l #s 0 #len>;

/* string (session value) to integer; empty or non-numeric -> DEFAULT */
<webui_tonum #s #default #n>
    ( <webui_isnum #s> <#n = #s + 0>
    | <is #n #default> );

<webui_number #key #label #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #sval>
    <webui_tonum #sval #default #val>
    <webui_esc #val #ev>
    <webui_esc #key #ek>
    ::sys <concat #ctl (
        '<input type="number" id="w-' #ek '" name="' #ek '" step="1" value="' #ev '">')>
    <webui_field #key #label #ctl #html>
    <webui_emit #html>;

/* session value to flag 1/0; anything else -> DEFAULT */
<webui_tobool #s #default #v>
    ( <is #s 1> <is #v 1>
    | <is #s 0> <is #v 0>
    | <is #v #default> );

<webui_checkbox #key #label #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #sval>
    <webui_tobool #sval #default #val>
    <webui_esc #key #ek>
    <webui_esc #label #el>
    ( <is #val 1> <is #chk ' checked'> | <is #chk ""> )
    ::sys <concat #html (
        '<div class="webui-field webui-check" id="f-' #ek '"><label>'
        '<input type="hidden" name="' #ek '" value="0">'
        '<input type="checkbox" id="w-' #ek '" name="' #ek '" value="1"' #chk '> '
        #el '</label></div>')>
    <webui_emit #html>;

/* select option helpers */
<webui_optval #o #v>
    ( ::sys <isList #o> ::sys <car #v #o>
    | <is #v #o> );

<webui_optlabel #o #l>
    ( ::sys <isList #o> ::sys <cadr #l #o>
    | <is #l #o> );

<webui_opt #html #o #sel>
    <webui_optval #o #v>
    <webui_optlabel #o #l>
    <webui_esc #v #ev>
    <webui_esc #l #el>
    ( <is #v #sel> <is #sattr ' selected'> | <is #sattr ""> )
    ::sys <concat #html ('<option value="' #ev '"' #sattr '>' #el '</option>')>;

/* does OPTIONS contain a value equal to SEL (as a string)? */
<webui_hasval #sel (#o : #rest)>
    ( <webui_optval #o #v>
      <webui_tostr #v #vs>
      <is #vs #sel>
    | <webui_hasval #sel #rest> );

<webui_select #key #label #options #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #sval>
    <webui_tostr #sval #ss>
    ( <webui_hasval #ss #options> <is #val #sval>
    | <is #val #default> )
    <webui_tostr #val #selstr>
    <foreach #opts (#o #options) <webui_opt #oh #o #selstr>>
    ::sys <concat #opthtml #opts>
    <webui_esc #key #ek>
    ::sys <concat #ctl ('<select id="w-' #ek '" name="' #ek '">' #opthtml '</select>')>
    <webui_field #key #label #ctl #html>
    <webui_emit #html>;

/* value of a slider: integer, clamped to MIN..MAX */
<webui_clamp #v #min #max #out>
    <compare #v < #min>
    <is #out #min>;
<webui_clamp #v #min #max #out>
    <compare #v > #max>
    <is #out #max>;
<webui_clamp #v #min #max #v>
    <compare #v >= #min>
    <compare #v <= #max>;

<webui_slider #key #label #min #max #default #val>
    <webui_cur #sid>
    <webui_getvar #sid #key #default #sval>
    <webui_tonum #sval #default #v0>
    <webui_clamp #v0 #min #max #val>
    <webui_esc #val #ev>
    <webui_esc #key #ek>
    ::sys <concat #ctl (
        '<input type="range" id="w-' #ek '" name="' #ek '" min="' #min '" max="' #max '" value="' #ev '">')>
    ::sys <concat #ll (#label ' = ' #ev)>
    <webui_field #key #ll #ctl #html>
    <webui_emit #html>;

<webui_button #key #label #clicked>
    <webui_cur #sid>
    ( <webui_evt #sid #key> <is #clicked 1>
    | <is #clicked 0> )
    <webui_esc #key #ek>
    <webui_esc #label #el>
    ::sys <concat #h (
        '<button type="submit" name="_webui_btn" value="' #ek '">' #el '</button>')>
    <webui_emit #h>;

/* ------------------------------------------------------------------ */
/* table                                                              */
/* ------------------------------------------------------------------ */

<webui_cell #h #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<td>' #e '</td>')>;

<webui_row #h #row>
    <foreach #cells (#c #row) <webui_cell #ch #c>>
    ::sys <concat #h ('<tr>' #cells '</tr>')>;

<webui_th #h #x>
    <webui_esc #x #e>
    ::sys <concat #h ('<th>' #e '</th>')>;

<webui_table #header #rows>
    ( <is #header ()> <is #thead "">
    | <foreach #hs (#c #header) <webui_th #hh #c>>
      ::sys <concat #thead ('<thead><tr>' #hs '</tr></thead>')> )
    <foreach #trs (#r #rows) <webui_row #rh #r>>
    ::sys <concat #tbody #trs>
    ::sys <concat #h ('<table class="webui-table">' #thead '<tbody>' #tbody '</tbody></table>')>
    <webui_emit #h>;

/* ------------------------------------------------------------------ */
/* form decoding (application/x-www-form-urlencoded)                  */
/* ------------------------------------------------------------------ */

/* browser form encoding: '+' means a space (do this before <urldecode>
   so that an encoded %2B still decodes to a literal plus).  gsub/regex
   are not available on Windows.  Per-character loops in the interpreter
   are slow (tens of microseconds per turn), so:
   - a value without '+' is returned unchanged (checked with one <split>)
   - isolated interior '+' (the normal case) is decoded by joining the
     <split> parts with single spaces
   - anything else is scanned per character in chunks of <= 64 up to
     4096 characters; longer values collapse runs of '+' to one space
     (a per-character scan of a very large value would block the worker) */
<webui_fixch #ch #in #pos>
    ::sys <substr #c #in #pos 1>
    ( <is #c '+'> <is #ch ' '>
    | <is #ch #c> );

<webui_notplus #c>
    <noteq #c '+'>;

<webui_fixplus #in #out>
    ::sys <strlen #len #in>
    ( <is #len 0> <is #out "">
    | ::sys <split #parts #in '+'>
      ( <is #parts (#in)>
        <is #out #in>
      | <is #parts ()>
        ::sys <strrepeat #out ' ' #len>
      | <webui_fixjoin #in #len #parts #out> ) );

<webui_fixjoin #in #len #parts #out>
    <foreach #pieces (#p #parts) ::sys <concat #pc (#p ' ')>>
    ::sys <concat #joined #pieces>
    ::sys <strlen #jlen #joined>
    <#need = #jlen - 1>
    (
      <is #need #len>
      ::sys <substr #first #in 0 1>
      ::sys <substr #lastc #in #need 1>
      <webui_notplus #first>
      <webui_notplus #lastc>
      ::sys <leftstr #out #joined #need>
    | <compare #len <= 4096>
      <webui_fixrec #in #len #out>
    | <webui_fixapprox #in #len #joined #jlen #out>
    );

/* fallback for a large value with leading/trailing/consecutive '+' */
<webui_fixapprox #in #len #joined #jlen #out>
    <#need = #jlen - 1>
    ::sys <leftstr #base #joined #need>
    ::sys <substr #first #in 0 1>
    ::sys <substr #lastc #in #need 1>
    ( <is #first '+'>
      ::sys <concat #b1 (' ' #base)>
    | <is #b1 #base> )
    ( <is #lastc '+'>
      ::sys <concat #out (#b1 ' ')>
    | <is #out #b1> );

<webui_fixrec #s #len #out>
    <compare #len > 64>
    <#half = #len / 2>
    <#rest = #len - #half>
    ::sys <leftstr #a #s #half>
    ::sys <rightstr #b #s #rest>
    <webui_fixrec #a #half #ao>
    <webui_fixrec #b #rest #bo>
    ::sys <concat #out (#ao #bo)>;

<webui_fixrec #s #len #out>
    <compare #len <= 64>
    <webui_fixsmall #s #len #out>;

<webui_fixsmall #s #len #out>
    <compare #len > 0>
    <#last = #len - 1>
    <for #chars (#i 0 #last) <webui_fixch #ch #s #i>>
    ::sys <concat #out #chars>;

<webui_fixsmall #s #len #out>
    <compare #len <= 0>
    <is #out "">;

/* join list elements with a separator string (used to rebuild values
   that contain '=' after splitting on '=') */
<webui_join () #sep "">;
<webui_join (#a) #sep #a>;
<webui_join (#a : #r) #sep #out>
    <webui_join #r #sep #r2>
    ::sys <concat #out (#a #sep #r2)>;

<webui_parse_field #pair #f>
    <webui_fixplus #f #f2>
    ::sys <split #kv #f2 "=">
    <is #kv (#k : #rest)>
    ::sys <length #n #rest>
    <compare #n <= 64>
    <webui_join #rest "=" #v>
    ::sys <urldecode #key #k>
    ::sys <urldecode #val #v>
    <is #pair (#key #val)>;

/* apply one decoded form field: the button field records the click,
   every other field updates the session value named by its key.
   Malformed fields (bad percent escapes, too many '=' parts) are
   skipped so that the remaining fields of the POST are still applied.
   To bound the worker time, a body longer than 128 KiB and a form with
   more than 256 fields are ignored (the POST still redirects to /). */
<webui_apply_field #sid #f>
    ( <webui_parse_field #pair #f>
      <is #pair (#key #val)>
      (
        <is #key '_webui_btn'>
        ( <retractpred <webui_evt #sid #old>> | <true> )
        <assertz <webui_evt #sid #val>>
      |
        <webui_setvar #sid #key #val>
      )
    | <true> );

/* ------------------------------------------------------------------ */
/* request handling                                                   */
/* ------------------------------------------------------------------ */

/* a session id is a 1..32 digit string (created by <random>); anything
   else in the cookie is ignored so that the session key stays small */
<webui_sid_l #s #i #len>
    <compare #i < #len>
    ::sys <substr #c #s #i 1>
    <webui_digit #c>
    <#j = #i + 1>
    <webui_sid_l #s #j #len>;
<webui_sid_l #s #e #e>;

<webui_sid_ok #s>
    ::sys <strlen #len #s>
    <compare #len > 0>
    <compare #len <= 32>
    <webui_sid_l #s 0 #len>;

<webui_hdr_sid #hdrs #sid>
    ::sys <findlist #pair 'cookie' #hdrs>
    ::sys <cadr #cv #pair>
    ::sys <cookieparse #cs #cv>
    ::sys <findlist #sp 'wx_sid' #cs>
    ::sys <cadr #sid #sp>
    <webui_sid_ok #sid>;

<webui_begin #sid>
    ( <retractpred <webui_cur #c>> | <true> )
    <assertz <webui_cur #sid>>
    ( <retractpred <webui_buf #b>> | <true> )
    ( <retractpred <webui_title_fact #t>> | <true> )
    <assertz <webui_buf "">>;

<webui_finish #sid #title #html>
    <webui_buf #html>
    <retractpred <webui_buf #html>>
    <assertz <webui_buf "">>
    ( <retractpred <webui_evt #sid #ev>> | <true> )
    ( <retractpred <webui_cur #c>> | <true> )
    ( <webui_title_fact #title>
      <retractpred <webui_title_fact #title>>
    | <is #title "descartes webui"> );

<webui_abort #sid>
    ( <retractpred <webui_buf #b>> | <true> )
    ( <retractpred <webui_title_fact #t>> | <true> )
    ( <retractpred <webui_evt #sid #e>> | <true> )
    ( <retractpred <webui_cur #c>> | <true> );

<webui_wrap #title #body #page>
    ::sys <concat #page (
        '<!doctype html><html lang="en"><head><meta charset="utf-8">'
        '<meta name="viewport" content="width=device-width, initial-scale=1">'
        '<title>' #title '</title><link rel="stylesheet" href="/webui.css"></head>'
        '<body><main class="webui">'
        '<form id="webui-form" method="post" action="/event" accept-charset="utf-8">'
        '<button type="submit" class="webui-default" tabindex="-1" aria-hidden="true"></button>'
        #body
        '</form></main><script src="/webui.js"></script></body></html>')>;

<webui_cookie_header #sid #sc>
    ::sys <concat #sc ('Set-Cookie: wx_sid=' #sid '; Path=/; HttpOnly; SameSite=Lax')>;

<webui_render #req #res>
    ::sys <jsonpath #hdrs #req ("headers")>
    (
      <webui_hdr_sid #hdrs #sid>
      <webui_do_render #sid 0 #res>
    |
      ::sys <random #sid>
      <webui_do_render #sid 1 #res>
    );

<webui_do_render #sid #new #res>
    <webui_begin #sid>
    ( <webui_app> <is #ok 1>
    | <is #ok 0> )
    (
      <is #ok 1>
      <webui_finish #sid #title #html>
      <webui_wrap #title #html #page>
      ( <is #new 1>
        <webui_cookie_header #sid #sc>
        <is #res (200 ("Content-Type: text/html; charset=utf-8" "Cache-Control: no-store"
                       "X-Content-Type-Options: nosniff" "X-Frame-Options: SAMEORIGIN" #sc) #page)>
      | <is #new 0>
        <is #res (200 ("Content-Type: text/html; charset=utf-8" "Cache-Control: no-store"
                       "X-Content-Type-Options: nosniff" "X-Frame-Options: SAMEORIGIN") #page)>
      )
    |
      <is #ok 0>
      <webui_abort #sid>
      <warn "webui: <webui_app> failed or was not defined">
      <is #res (500 ("Content-Type: text/plain; charset=utf-8" "Cache-Control: no-store"
                     "X-Content-Type-Options: nosniff")
                    "webui: <webui_app> failed (define it before the <webui_serve> query)")>
    );

<webui_event_req #req #res>
    ::sys <jsonpath #hdrs #req ("headers")>
    ::sys <jsonpath #body #req ("body")>
    (
      <webui_hdr_sid #hdrs #sid>
      ::sys <strlen #blen #body>
      (
        <compare #blen <= 131072>
        ::sys <split #fields #body "&">
        ::sys <length #nf #fields>
        (
          <compare #nf <= 256>
          <foreach (#f #fields) <webui_apply_field #sid #f>>
        | <true> )
      | <true> )
      <is #res (303 ("Location: /" "Cache-Control: no-store") "")>
    |
      <is #res (400 ("Content-Type: text/plain; charset=utf-8" "X-Content-Type-Options: nosniff")
                    "webui: missing session cookie")>
    );

<webui_handle #req #res>
    ::sys <jsonpath #method #req ("method")>
    ::sys <jsonpath #path #req ("path")>
    (
      <is #method "GET"> <is #path "/">
      <webui_render #req #res>
    |
      <is #method "POST"> <is #path "/event">
      <webui_event_req #req #res>
    |
      <is #method "GET"> <is #path "/webui.css">
      <webui_css #css>
      <is #res (200 ("Content-Type: text/css; charset=utf-8" "Cache-Control: max-age=3600"
                     "X-Content-Type-Options: nosniff") #css)>
    |
      <is #method "GET"> <is #path "/webui.js">
      <webui_js #js>
      <is #res (200 ("Content-Type: application/javascript; charset=utf-8" "Cache-Control: max-age=3600"
                     "X-Content-Type-Options: nosniff") #js)>
    |
      <is #method "GET"> <is #path "/favicon.ico">
      <is #res (204 ("Cache-Control: max-age=3600") "")>
    |
      <is #res (404 ("Content-Type: text/plain; charset=utf-8" "X-Content-Type-Options: nosniff") "Not Found")>
    );

/* ------------------------------------------------------------------ */
/* entry point                                                        */
/* ------------------------------------------------------------------ */

<webui_serve #port>
    <webui_serve #port (("bind" "127.0.0.1"))>;

<webui_serve #port #options>
    ::sys <httpd #port 0 webui_handle #options>;

/* ------------------------------------------------------------------ */
/* built-in assets                                                    */
/* ------------------------------------------------------------------ */

<webui_css #css>
    <is #css ':root{--fg:#1f2328;--muted:#59636e;--border:#d1d9e0;--accent:#e5484d;--accent-hover:#cf3a3f;--panel:#f6f8fa;--radius:8px}
*{box-sizing:border-box}
body{margin:0;background:#fff;color:var(--fg);font:16px/1.55 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,"Helvetica Neue",Arial,"Noto Sans JP","Hiragino Sans",sans-serif}
.webui{max-width:46rem;margin:0 auto;padding:2.5rem 1.25rem 4rem}
.webui-title{font-size:2rem;line-height:1.2;margin:0 0 .75rem;font-weight:700}
.webui-heading{font-size:1.4rem;margin:1.5rem 0 .5rem;font-weight:650}
.webui-subheading{font-size:1.1rem;margin:1.25rem 0 .4rem;font-weight:650}
.webui-text{margin:.5rem 0}
.webui-sep{border:0;border-top:1px solid var(--border);margin:1.5rem 0}
.webui-code{background:var(--panel);border:1px solid var(--border);border-radius:var(--radius);padding:.75rem 1rem;overflow:auto;font:13px/1.5 ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}
.webui-field{margin:1rem 0}
.webui-field>label{display:block;font-size:.875rem;color:var(--muted);margin-bottom:.3rem}
.webui-check>label{display:flex;align-items:center;gap:.5rem;font-size:1rem;color:var(--fg);margin:0}
input[type=text],input[type=number],textarea,select{width:100%;padding:.5rem .65rem;border:1px solid var(--border);border-radius:var(--radius);font:inherit;color:inherit;background:#fff}
input[type=text]:focus,input[type=number]:focus,textarea:focus,select:focus{outline:2px solid rgba(229,72,77,.35);outline-offset:1px;border-color:var(--accent)}
textarea{min-height:6rem;resize:vertical}
input[type=range]{width:100%;accent-color:var(--accent)}
button{appearance:none;border:0;border-radius:var(--radius);padding:.5rem 1rem;font:inherit;cursor:pointer;background:var(--accent);color:#fff;margin:.25rem .5rem .25rem 0}
button:hover{background:var(--accent-hover)}
.webui-default{position:absolute;left:-9999px;top:0;width:1px;height:1px;padding:0;margin:0;overflow:hidden;opacity:0}
.webui-table{border-collapse:collapse;width:100%;margin:.75rem 0;font-size:.95rem}
.webui-table th,.webui-table td{border:1px solid var(--border);padding:.45rem .6rem;text-align:left;vertical-align:top}
.webui-table thead th{background:var(--panel);font-weight:600}
a{color:var(--accent)}'>;

<webui_js #js>
    <is #js '(function () {
  var f = document.getElementById("webui-form");
  if (!f) return;
  var t = null;
  function go() {
    if (t) clearTimeout(t);
    t = setTimeout(function () { t = null; f.submit(); }, 350);
  }
  f.addEventListener("change", function (e) {
    var el = e.target;
    if (!el || el.tagName === "BUTTON") return;
    go();
  });
  f.addEventListener("click", function (e) {
    var el = e.target;
    if (el && el.closest && el.closest("button") && t) {
      clearTimeout(t);
      t = null;
    }
  });
  f.addEventListener("submit", function () {
    if (t) { clearTimeout(t); t = null; }
  });
})();'>;
)DESCARTES_WEBUI";

static int WebuiPreludeLoaded = 0;

int LoadWebuiPrelude(Context* cx)
{
	if (WebuiPreludeLoaded) {
		return 0;
	}
	WebuiPreludeLoaded = 1;

	char* fname = NULL;
	FILE* fd = savelibtmpfile(libwebui, fname);
	if (fd == NULL) {
		fprintf(stderr, "webui: cannot create a temporary file\n");
		return 0;
	}

	extern FILE* RdFp;
	FILE* fdsave = RdFp;
	RdFp = fd;

	extern jmp_buf program_jb;
	extern int NwccMain();

	cxpush(cx, Module);

	jmp_buf savejb;
	memcpy(&savejb, &program_jb, sizeof(jmp_buf));

	NwccMain();

	memcpy(&program_jb, &savejb, sizeof(jmp_buf));
	cxpop(cx);

	fclose(fd);
	if (fname != NULL) {
		unlink(fname);
		free(fname);
		fname = NULL;
	}
	RdFp = fdsave;
	return 1;
}
