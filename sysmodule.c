/*
 * sys module program copyright (C) 2009 - 2026 H.Niwa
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

#ifdef __MINGW32__
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
/* The Windows headers typedef ATOM; rename it to avoid clashing with
   descartes' Knode enum value ATOM. */
#define ATOM WIN32_ATOM_TYPE
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <signal.h>
#undef ATOM
#endif

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <errno.h>
#include <setjmp.h>
#include <sys/time.h>
#include <math.h>
#include <libgen.h>
#include <setjmp.h>
#include <string.h>

#ifndef __MINGW32__ 
#include <sys/times.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>

#if HAVE_LIBREADLINE
#include <readline/readline.h>
#include <readline/history.h>
#endif /* HAVE_LIBREADLINE */

#include <sys/utsname.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <dlfcn.h>
#include <time.h>
#include <limits.h>
#endif /* __MINGW32__ */

#include <string>
#include <complex>
#include <vector>

#include "syserr.h"

#include "bin_node.h"
#include "gc.h"
#include "var.h"
#include "pred.h"
#include "context.h"
#include "unify.h"
#include "builtin.h"
#include "sysmodule.h"
#include "expression.h"
#include "let.h"
#include "func.h"
#include "token.h"
#include "module.h"
#include "code.h"
#include "timeout.h"
#include "help.h"
#include "sleep.h"
#include "complx.h"
#include "lisp.h"
#include "ncurlib.h"
#include "compiler.h"

#define MAXPATHLEN 4096

extern int TraceFlag;
extern jmp_buf program_jb;

extern void PushStack(Context* cx, Node* goals, Node* md, Node* env);
extern int PopStack(Context* cx, Node* &goals, Node* &md, Node* &env);

extern Node* UTF8Char(char* str);
extern Node* SJISChar(char* str);
extern Node* EUCChar(char* str);

extern FILE* MksTemp(char* templ);

/* Network options supplied on the command line (--net-allow/--net-ca-cert). */
static std::string NetAllowSpec;
static std::string NetCaCertPath;

void SetNetAllow(const char* spec)
{
	if (spec == NULL || spec[0] == '\0') {
		return;
	}
	if (!NetAllowSpec.empty()) {
		NetAllowSpec += ",";
	}
	NetAllowSpec += spec;
}

void SetNetCaCert(const char* path)
{
	if (path == NULL || path[0] == '\0') {
		return;
	}
	NetCaCertPath = path;
}


int CmdArgs(Context* cx, Node* goalscar, List* module);
int DlibPath(Context* cx, Node* goalscar, List* module);
int CutAll(Context* cx, Node* goalscar, List* module);
int Write(Context* cx, Node* goalscar, List* module);
int WriteNl(Context* cx, Node* goalscar, List* module);

int dois(Context* cx, Node* n, List* module);
int eq(Context* cx, Node* n, List* module);
int noteq(Context* cx, Node* n, List* module);
int isNil(Context* cx, Node* n, List* module);
int isAtom(Context* cx, Node* n, List* module);
int isList(Context* cx, Node* n, List* module);
int isPred(Context* cx, Node* n, List* module);
int isVar(Context* cx, Node* n, List* module);
int isUndefVar(Context* cx, Node* n, List* module);
int isFloat(Context* cx, Node* n, List* module);
int isInteger(Context* cx, Node* n, List* module);

int isTrue(Context* cx, Node* goalscar, List* module);
int isFalse(Context* cx, Node* goalscar, List* module);
int isUnknown(Context* cx, Node* goalscar, List* module);

int isRegistered(Context* cx, Node* goalscar, List* module);
int isUnregistered(Context* cx, Node* goalscar, List* module);

int isObj(Context* cx, Node* goalscar, List* module);

int Max(Context* cx, Node* goalscar, List* module);
int Min(Context* cx, Node* goalscar, List* module);
int Maxf(Context* cx, Node* goalscar, List* module);
int Minf(Context* cx, Node* goalscar, List* module);
int Sum(Context* cx, Node* goalscar, List* module);
int Sumf(Context* cx, Node* goalscar, List* module);
int Avg(Context* cx, Node* goalscar, List* module);
int Avgf(Context* cx, Node* goalscar, List* module);


int DoOpenR(Context* cx, Node* goalscar, List* module);
int DoOpenW(Context* cx, Node* goalscar, List* module);
int DoOpenWP(Context* cx, Node* goalscar, List* module);
int DoHttp(Context* cx, Node* goalscar, List* module);
int DoUrlEncode(Context* cx, Node* goalscar, List* module);
int DoHttpd(Context* cx, Node* goalscar, List* module);
int DoHttpStream(Context* cx, Node* goalscar, List* module);
int DoHttpStreamSend(Context* cx, Node* goalscar, List* module);
int DoHttpStreamEnd(Context* cx, Node* goalscar, List* module);
int DoWsAccept(Context* cx, Node* goalscar, List* module);
int DoWsSend(Context* cx, Node* goalscar, List* module);
int DoWsRecv(Context* cx, Node* goalscar, List* module);
int DoStaticFile(Context* cx, Node* goalscar, List* module);
int DoCookieParse(Context* cx, Node* goalscar, List* module);
int DoHmacSha256(Context* cx, Node* goalscar, List* module);
int DoUrlDecode(Context* cx, Node* goalscar, List* module);
int DoHtmlEscape(Context* cx, Node* goalscar, List* module);
int DoJsonEncode(Context* cx, Node* goalscar, List* module);
int DoJson(Context* cx, Node* goalscar, List* module);
int DoJsonPath(Context* cx, Node* goalscar, List* module);

int DoGetc(Context* cx, Node* goalscar, List* module);
int DoPutc(Context* cx, Node* goalscar, List* module);
int GetLine(Context* cx, Node* goalscar, List* module);
int SyntaxLine(Context* cx, Node* goalscar, List* module);
int TmpFile(Context* cx, Node* goalscar, List* module);
int Line(Context* cx, Node* goalscar, List* module);
int DoFlush(Context* cx, Node* goalscar, List* module);

int DoRegex(Context* cx, Node* goalscar, List* module);
int DoSub(Context* cx, Node* goalscar, List* module);
int DoGSub(Context* cx, Node* goalscar, List* module);
int Split(Context* cx, Node* goalscar, List* module);
int Toupper(Context* cx, Node* goalscar, List* module);
int Tolower(Context* cx, Node* goalscar, List* module);
int Length(Context* cx, Node* goalscar, List* module);
int Random(Context* cx, Node* goalscar, List* module);

int Char(Context* cx, Node* goalscar, List* module);
int Concat(Context* cx, Node* goalscar, List* module);
int ConcatCode(Context* cx, Node* goalscar, List* module);
int LeftStr(Context* cx, Node* goalscar, List* module);
int RightStr(Context* cx, Node* goalscar, List* module);
int SubStr(Context* cx, Node* goalscar, List* module);
int InsertStr(Context* cx, Node* goalscar, List* module);

int SetCode(Context* cx, Node* goalscar, List* module);
int CodeCharPrd(Context* cx, Node* goalscar, List* module);
int UTF8CharPrd(Context* cx, Node* goalscar, List* module);
int EUCCharPrd(Context* cx, Node* goalscar, List* module);
int SJISCharPrd(Context* cx, Node* goalscar, List* module);

int And(Context* cx, Node* goalscar, List* module);
int Or(Context* cx, Node* goalscar, List* module);
int Xor(Context* cx, Node* goalscar, List* module);
int BitNot(Context* cx, Node* goalscar, List* module);
int ShiftL(Context* cx, Node* goalscar, List* module);
int ShiftR(Context* cx, Node* goalscar, List* module);

int DoMkPred(Context* cx, Node* goalscar, List* module);

int DoCountNode(Context* cx, Node* goalscar, List* module);

int GetTime(Context* cx, Node* goalscar, List* module);
int Time(Context* cx, Node* goalscar, List* module);
int Date(Context* cx, Node* goalscar, List* module);
int Sleep(Context* cx, Node* goalscar, List* module);
int USleep(Context* cx, Node* goalscar, List* module);
int Pause(Context* cx, Node* goalscar, List* module);

int BaseName(Context* cx, Node* goalscar, List* module);
int DirName(Context* cx, Node* goalscar, List* module);
int Suffix(Context* cx, Node* goalscar, List* module);

#ifndef __MINGW32__
int ClearScreen(Context* cx, Node* goalscar, List* module);
int Uname(Context* cx, Node* goalscar, List* module);
#endif

int SortAscending(Context* cx, Node* goalscar, List* module);
int SortDescending(Context* cx, Node* goalscar, List* module);

int FindList(Context* cx, Node* goalscar, List* module);

int Trim(Context* cx, Node* goalscar, List* module);
int LeftTrim(Context* cx, Node* goalscar, List* module);
int RightTrim(Context* cx, Node* goalscar, List* module);
int Chop(Context* cx, Node* goalscar, List* module);
int Chomp(Context* cx, Node* goalscar, List* module);
int StrReverse(Context* cx, Node* goalscar, List* module);
int StrRepeat(Context* cx, Node* goalscar, List* module);
int StrShiftRight(Context* cx, Node* goalscar, List* module);
int StrShiftLeft(Context* cx, Node* goalscar, List* module);
int StrRotateRight(Context* cx, Node* goalscar, List* module);
int StrRotateLeft(Context* cx, Node* goalscar, List* module);
int StrSort(Context* cx, Node* goalscar, List* module);
int StrSortReverse(Context* cx, Node* goalscar, List* module);
int StrLen(Context* cx, Node* goalscar, List* module);
int StrByte(Context* cx, Node* goalscar, List* module);
int StrFry(Context* cx, Node* goalscar, List* module);
int StrDelcntl(Context* cx, Node* goalscar, List* module);
int Seq(Context* cx, Node* goalscar, List* module);
int Padding(Context* cx, Node* goalscar, List* module);

int EqOR(Context* cx, Node* goalscar, List* module);
int Switch(Context* cx, Node* goalscar, List* module);

int DoAppend(Context* cx, Node* goalscar, List* module);

int CheckObj(Context* cx, Node* goalscar, List* module);

// program start time
struct ProgTime progtime;


// lib path
Node*	dlibpathnode = Nil;

int FuncArg(Context* cx, Node*& args, Node* goalscar, List* module)
{
	Node* retn;
	int rn;
			
	cxpush(cx, goalscar);
	cxpush(cx, args);
	cxpush(cx, module);
	if ((rn=FuncPred(cx, args, module, retn))>0) {
		cxpop(cx);
		cxpop(cx);
		cxpop(cx);
		args = retn->Val();
	} else {
		cxpop(cx);
		cxpop(cx);
		cxpop(cx);
	}
	return rn;
}

void GetLibPath(const char* dlibpath)
{
	if (dlibpath == NULL) {
		dlibpath = "";
	}
	dlibpathnode = Nil;
	if (dlibpath != NULL) {
		int	i, j;
		char*	pathbuf = new char[strlen(dlibpath) + 1];
		
		for (i = 0, j = 0; i <= strlen(dlibpath); i++, j++) {
			switch (dlibpath[i]) {
#ifdef __MINGW32__
			case ';' :	// semicolon
#else 
			case ':' :	
#endif
			case 0 :
				pathbuf[j] = 0;
				dlibpathnode = Append(dlibpathnode, 
							MkList(mka(pathbuf)));
				j = -1;
				break;
			default :
				pathbuf[j] = dlibpath[i];
				break;
			}
		}
		delete[] pathbuf;
	}

}

static std::string	dlibpath_local;
static int		dlibpath_localset = 0;

void GetLibPath()
{
	const char* dlibpath;

	if (dlibpath_localset) {
		GetLibPath(dlibpath_local.c_str());
		return;
	}
	dlibpath = getenv(DLIBPATH);
	if (dlibpath == NULL) {
		dlibpath = ".";
	}
	GetLibPath(dlibpath);
}

int sysmodule(Context* cx, Node* goalscar, Node* goalscdr, 
				Node* goals, List* module, int& r)
{
	Node* retn;
	int	rn;

	std::string	s;

	if (goalscar->Val()->Car()->kind() == ATOM) {
		((Atom*)(goalscar->Val()->Car()))->toString(s);

		if (s == "args") {
			r = CmdArgs(cx, goalscar, module);
			return 1;
		} else if (s == "DLIBPATH") {
			r = DlibPath(cx, goalscar, module);
			return 1;
#if 0
		} else if (s == "cutall") {
			r = CutAll(cx, goalscar, module);
			return 1;
#endif
		} else if (s == "mkpred") {
			r = DoMkPred(cx, goalscar, module);
			return 1;
		} else if (s == "writenl") {
			WriteNl(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "writeln") {
			WriteNl(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "print") {
			WriteNl(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "write") {
			Write(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "isNil") {
			r = isNil(cx, goalscar, module);
			return 1;
		} else if (s == "isAtom") {
			r = isAtom(cx, goalscar, module);
			return 1;
		} else if (s == "isList") {
			r = isList(cx, goalscar, module);
			return 1;
		} else if (s == "isPred") {
			r = isPred(cx, goalscar, module);
			return 1;
		} else if (s == "isVar") {
			r = isVar(cx, goalscar, module);
			return 1;
		} else if (s == "isUndefVar") {
			r = isUndefVar(cx, goalscar, module);
			return 1;
		} else if (s == "isFloat") {
			r = isFloat(cx, goalscar, module);
			return 1;
		} else if (s == "isInteger") {
			r = isInteger(cx, goalscar, module);
			return 1;
#if !defined(__MINGW32__) && !defined(__sun)
		} else if (s == "isInf") {
			r = isInf(cx, goalscar, module);
			return 1;
		} else if (s == "isNan") {
			r = isNan(cx, goalscar, module);
			return 1;
		} else if (s == "finte") {
			r = Finite(cx, goalscar, module);
			return 1;
#endif
		} else if (s == "isTrue") {
			r = isTrue(cx, goalscar, module);
			return 1;
		} else if (s == "isFalse") {
			r = isFalse(cx, goalscar, module);
			return 1;
		} else if (s == "isUnknown") {
			r = isUnknown(cx, goalscar, module);
			return 1;
		} else if (s == "isRegistered") {
			r = isRegistered(cx, goalscar, module);
			return 1;
		} else if (s == "isUnregistered") {
			r = isUnregistered(cx, goalscar, module);
			return 1;
		} else if (s == "isObj") {
			r = isObj(cx, goalscar, module);
			return 1;
		} else if (s == "max") {
			r = Max(cx, goalscar, module);
			return 1;
		} else if (s == "min") {
			r = Min(cx, goalscar, module);
			return 1;
		} else if (s == "maxf") {
			r = Maxf(cx, goalscar, module);
			return 1;
		} else if (s == "minf") {
			r = Minf(cx, goalscar, module);
			return 1;
		} else if (s == "sum") {
			r = Sum(cx, goalscar, module);
			return 1;
		} else if (s == "sumf") {
			r = Sumf(cx, goalscar, module);
			return 1;
		} else if (s == "avg") {
			r = Avg(cx, goalscar, module);
			return 1;
		} else if (s == "avgf") {
			r = Avgf(cx, goalscar, module);
			return 1;
		} else if (s == "regex") {
			r = DoRegex(cx, goalscar, module);
			return 1;
		} else if (s == "sub") {
			r = DoSub(cx, goalscar, module);
			return 1;
		} else if (s == "gsub") {
			r = DoGSub(cx, goalscar, module);
			return 1;
		} else if (s == "split") {
			r = Split(cx, goalscar, module);
			return 1;
		} else if (s == "toupper") {
			r = Toupper(cx, goalscar, module);
			return 1;
		} else if (s == "tolower") {
			r = Tolower(cx, goalscar, module);
			return 1;
		} else if (s == "length") {
			r = Length(cx, goalscar, module);
			return 1;
		} else if (s == "random") {
			r = Random(cx, goalscar, module);
			return 1;

		} else if (s == "real") {
			r = CReal(cx, goalscar, module);
			return 1;
		} else if (s == "image") {
			r = CImage(cx, goalscar, module);
			return 1;
		} else if (s == "arg") {
			r = CArg(cx, goalscar, module);
			return 1;
		} else if (s == "norm") {
			r = CNorm(cx, goalscar, module);
			return 1;
		} else if (s == "conj") {
			r = CConj(cx, goalscar, module);
			return 1;
		} else if (s == "polar") {
			r = CPolar(cx, goalscar, module);
			return 1;

#if 0
		} else if (s == "sin") {
			r = Sin(cx, goalscar, module);
			return 1;
		} else if (s == "cos") {
			r = Cos(cx, goalscar, module);
			return 1;
		} else if (s == "tan") {
			r = Tan(cx, goalscar, module);
			return 1;
		} else if (s == "asin") {
			r = ASin(cx, goalscar, module);
			return 1;
		} else if (s == "acos") {
			r = ACos(cx, goalscar, module);
			return 1;
		} else if (s == "atan") {
			r = ATan(cx, goalscar, module);
			return 1;
		} else if (s == "atan2") {
			r = ATan2(cx, goalscar, module);
			return 1;
		} else if (s == "sinh") {
			r = Sinh(cx, goalscar, module);
			return 1;
		} else if (s == "cosh") {
			r = Cosh(cx, goalscar, module);
			return 1;
		} else if (s == "tanh") {
			r = Tanh(cx, goalscar, module);
			return 1;
		} else if (s == "asinh") {
			r = ASinh(cx, goalscar, module);
			return 1;
		} else if (s == "acosh") {
			r = ACosh(cx, goalscar, module);
			return 1;
		} else if (s == "atanh") {
			r = ATanh(cx, goalscar, module);
			return 1;
		} else if (s == "log") {
			r = Log(cx, goalscar, module);
			return 1;
		} else if (s == "log10") {
			r = Log10(cx, goalscar, module);
			return 1;
		} else if (s == "exp") {
			r = Exp(cx, goalscar, module);
			return 1;
		} else if (s == "exp2") {
			r = Exp2(cx, goalscar, module);
			return 1;
		} else if (s == "exp10") {
			r = Exp10(cx, goalscar, module);
			return 1;
		} else if (s == "pow") {
			r = Pow(cx, goalscar, module);
			return 1;
		} else if (s == "sqrt") {
			r = Sqrt(cx, goalscar, module);
			return 1;
		} else if (s == "abs") {
			r = Abs(cx, goalscar, module);
			return 1;
#else
		} else if (s == "sin") {
			r = CSin(cx, goalscar, module);
			return 1;
		} else if (s == "cos") {
			r = CCos(cx, goalscar, module);
			return 1;
		} else if (s == "tan") {
			r = CTan(cx, goalscar, module);
			return 1;
		} else if (s == "asin") {
			r = CASin(cx, goalscar, module);
			return 1;
		} else if (s == "acos") {
			r = CACos(cx, goalscar, module);
			return 1;
		} else if (s == "atan") {
			r = CATan(cx, goalscar, module);
			return 1;
		} else if (s == "atan2") {
			r = ATan2(cx, goalscar, module);
			return 1;
		} else if (s == "sinh") {
			r = CSinh(cx, goalscar, module);
			return 1;
		} else if (s == "cosh") {
			r = CCosh(cx, goalscar, module);
			return 1;
		} else if (s == "tanh") {
			r = CTanh(cx, goalscar, module);
			return 1;
		} else if (s == "asinh") {
			r = CASinh(cx, goalscar, module);
			return 1;
		} else if (s == "acosh") {
			r = CACosh(cx, goalscar, module);
			return 1;
		} else if (s == "atanh") {
			r = CATanh(cx, goalscar, module);
			return 1;
		} else if (s == "log") {
			r = CLog(cx, goalscar, module);
			return 1;
		} else if (s == "log10") {
			r = CLog10(cx, goalscar, module);
			return 1;
		} else if (s == "exp") {
			r = CExp(cx, goalscar, module);
			return 1;
		} else if (s == "exp2") {
			r = CExp2(cx, goalscar, module);
			return 1;
		} else if (s == "exp10") {
			r = CExp10(cx, goalscar, module);
			return 1;
		} else if (s == "pow") {
			r = CPow(cx, goalscar, module);
			return 1;
		} else if (s == "sqrt") {
			r = CSqrt(cx, goalscar, module);
			return 1;
		} else if (s == "abs") {
			r = CAbs(cx, goalscar, module);
			return 1;
#endif

		} else if (s == "PI") {
			r = PI(cx, goalscar, module);
			return 1;
		} else if (s == "e") {
			r = E(cx, goalscar, module);
			return 1;
		} else if (s == "int") {
			r = Int(cx, goalscar, module);
			return 1;
		} else if (s == "floor") {
			r = Floor(cx, goalscar, module);
			return 1;
		} else if (s == "ceil") {
			r = Ceil(cx, goalscar, module);
			return 1;
		} else if (s == "trunc") {
			r = Trunc(cx, goalscar, module);
			return 1;
		} else if (s == "car") {
			r = Car(cx, goalscar, module);
			return 1;
		} else if (s == "cdr") {
			r = Cdr(cx, goalscar, module);
			return 1;

		} else if (s == "caar") {
			r = Caar(cx, goalscar, module);
			return 1;
		} else if (s == "cadr") {
			r = Cadr(cx, goalscar, module);
			return 1;
		} else if (s == "cdar") {
			r = Cdar(cx, goalscar, module);
			return 1;
		} else if (s == "cddr") {
			r = Cddr(cx, goalscar, module);
			return 1;

		} else if (s == "caaar") {
			r = Caaar(cx, goalscar, module);
			return 1;
		} else if (s == "caadr") {
			r = Caadr(cx, goalscar, module);
			return 1;
		} else if (s == "cadar") {
			r = Cadar(cx, goalscar, module);
			return 1;
		} else if (s == "caddr") {
			r = Caddr(cx, goalscar, module);
			return 1;
		} else if (s == "cdaar") {
			r = Cdaar(cx, goalscar, module);
			return 1;
		} else if (s == "cdadr") {
			r = Cdadr(cx, goalscar, module);
			return 1;
		} else if (s == "cddar") {
			r = Cddar(cx, goalscar, module);
			return 1;
		} else if (s == "cdddr") {
			r = Cdddr(cx, goalscar, module);
			return 1;

		} else if (s == "caaaar") {
			r = Caaaar(cx, goalscar, module);
			return 1;
		} else if (s == "caaadr") {
			r = Caaadr(cx, goalscar, module);
			return 1;
		} else if (s == "caadar") {
			r = Caadar(cx, goalscar, module);
			return 1;
		} else if (s == "caaddr") {
			r = Caaddr(cx, goalscar, module);
			return 1;
		} else if (s == "cadaar") {
			r = Cadaar(cx, goalscar, module);
			return 1;
		} else if (s == "cadadr") {
			r = Cadadr(cx, goalscar, module);
			return 1;
		} else if (s == "caddar") {
			r = Caddar(cx, goalscar, module);
			return 1;
		} else if (s == "cadddr") {
			r = Cadddr(cx, goalscar, module);
			return 1;
		} else if (s == "cdaaar") {
			r = Cdaaar(cx, goalscar, module);
			return 1;
		} else if (s == "cdaadr") {
			r = Cdaadr(cx, goalscar, module);
			return 1;
		} else if (s == "cdadar") {
			r = Cdadar(cx, goalscar, module);
			return 1;
		} else if (s == "cdaddr") {
			r = Cdaddr(cx, goalscar, module);
			return 1;
		} else if (s == "cddaar") {
			r = Cddaar(cx, goalscar, module);
			return 1;
		} else if (s == "cddadr") {
			r = Cddadr(cx, goalscar, module);
			return 1;
		} else if (s == "cdddar") {
			r = Cdddar(cx, goalscar, module);
			return 1;
		} else if (s == "cddddr") {
			r = Cddddr(cx, goalscar, module);
			return 1;

		} else if (s == "cons") {
			r = Cons(cx, goalscar, module);
			return 1;
		} else if (s == "nth") {
			r = Nth(cx, goalscar, module);
			return 1;
		} else if (s == "setnth") {
			r = SetNth(cx, goalscar, module);
			return 1;
		} else if (s == "code") {
			r = SetCode(cx, goalscar, module);
			return 1;
		} else if (s == "char") {
			r = CodeCharPrd(cx, goalscar, module);
			return 1;
		} else if (s == "byte") {
			r = Char(cx, goalscar, module);
			return 1;
		} else if (s == "asciichar") {
			r = Char(cx, goalscar, module);
			return 1;
		} else if (s == "utf8char") {
			r = UTF8CharPrd(cx, goalscar, module);
			return 1;
		} else if (s == "eucchar") {
			r = EUCCharPrd(cx, goalscar, module);
			return 1;
		} else if (s == "sjischar") {
			r = SJISCharPrd(cx, goalscar, module);
			return 1;
		} else if (s == "concat") {
			r = Concat(cx, goalscar, module);
			return 1;
		} else if (s == "concatcode") {
			r = ConcatCode(cx, goalscar, module);
			return 1;
		} else if (s == "leftstr") {
			r = LeftStr(cx, goalscar, module);
			return 1;
		} else if (s == "rightstr") {
			r = RightStr(cx, goalscar, module);
			return 1;
		} else if (s == "substr") {
			r = SubStr(cx, goalscar, module);
			return 1;
		} else if (s == "insertstr") {
			r = InsertStr(cx, goalscar, module);
			return 1;
		} else if (s == "bitand") {
			r = And(cx, goalscar, module);
			return 1;
		} else if (s == "bitor") {
			r = Or(cx, goalscar, module);
			return 1;
		} else if (s == "bitxor") {
			r = Xor(cx, goalscar, module);
			return 1;
		} else if (s == "bitnot") {
			r = BitNot(cx, goalscar, module);
			return 1;
		} else if (s == "shiftl") {
			r = ShiftL(cx, goalscar, module);
			return 1;
		} else if (s == "shiftr") {
			r = ShiftR(cx, goalscar, module);
			return 1;
		} else if (s == "eq") {
			r = eq(cx, goalscar, module);
			return 1;
		} else if (s == "noteq") {
			r = noteq(cx, goalscar, module);
			return 1;
		} else if (s == "is") {
			r = eq(cx, goalscar, module);
			return 1;
		} else if (s == "EqOR") {
			r = EqOR(cx, goalscar, module);
			return 1;
		} else if (s == "switch") {
			r = Switch(cx, goalscar, module);
			return 1;
		} else if (s == "getc") {
			r = DoGetc(cx, goalscar, module);
			return 1;
		} else if (s == "putc") {
			r = DoPutc(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "getline") {
			r = GetLine(cx, goalscar, module);
			return 1;
		} else if (s == "syntax") {
			r = SyntaxLine(cx, goalscar, module);
			return 1;
		} else if (s == "tmpfile") {
			r = TmpFile(cx, goalscar, module);
			return 1;
		} else if (s == "line") {
			r = Line(cx, goalscar, module);
			return 1;
		} else if (s == "flush") {
			r = DoFlush(cx, goalscar, module);
			return 1;
		} else if (s == "openr") {
			r = DoOpenR(cx, goalscar, module);
			return 1;
		} else if (s == "openw") {
			r = DoOpenW(cx, goalscar, module);
			return 1;
		} else if (s == "openwp") {
			r = DoOpenWP(cx, goalscar, module);
			return 1;
		} else if (s == "http") {
			r = DoHttp(cx, goalscar, module);
			return 1;
		} else if (s == "urlencode") {
			r = DoUrlEncode(cx, goalscar, module);
			return 1;
		} else if (s == "httpd") {
			r = DoHttpd(cx, goalscar, module);
			return 1;
		} else if (s == "urldecode") {
			r = DoUrlDecode(cx, goalscar, module);
			return 1;
		} else if (s == "staticfile") {
			r = DoStaticFile(cx, goalscar, module);
			return 1;
		} else if (s == "cookieparse") {
			r = DoCookieParse(cx, goalscar, module);
			return 1;
		} else if (s == "hmacsha256") {
			r = DoHmacSha256(cx, goalscar, module);
			return 1;
		} else if (s == "httpstream") {
			r = DoHttpStream(cx, goalscar, module);
			return 1;
		} else if (s == "httpstreamsend") {
			r = DoHttpStreamSend(cx, goalscar, module);
			return 1;
		} else if (s == "httpstreamend") {
			r = DoHttpStreamEnd(cx, goalscar, module);
			return 1;
		} else if (s == "wsaccept") {
			r = DoWsAccept(cx, goalscar, module);
			return 1;
		} else if (s == "wssend") {
			r = DoWsSend(cx, goalscar, module);
			return 1;
		} else if (s == "wsrecv") {
			r = DoWsRecv(cx, goalscar, module);
			return 1;
		} else if (s == "htmlescape") {
			r = DoHtmlEscape(cx, goalscar, module);
			return 1;
		} else if (s == "jsonencode") {
			r = DoJsonEncode(cx, goalscar, module);
			return 1;
		} else if (s == "json") {
			r = DoJson(cx, goalscar, module);
			return 1;
		} else if (s == "jsonpath") {
			r = DoJsonPath(cx, goalscar, module);
			return 1;
		} else if (s == "gettime") {
			r = GetTime(cx, goalscar, module);
			return 1;
		} else if (s == "time") {
			r = Time(cx, goalscar, module);
			return 1;
		} else if (s == "date") {
			r = Date(cx, goalscar, module);
			return 1;
		} else if (s == "sleep") {
			r = Sleep(cx, goalscar, module);
			return 1;
		} else if (s == "usleep") {
			r = USleep(cx, goalscar, module);
			return 1;
		} else if (s == "pause") {
			r = Pause(cx, goalscar, module);
			return 1;
		} else if (s == "basename") {
			r = BaseName(cx, goalscar, module);
			return 1;
		} else if (s == "dirname") {
			r = DirName(cx, goalscar, module);
			return 1;
		} else if (s == "suffix") {
			r = Suffix(cx, goalscar, module);
			return 1;
#ifndef __MINGW32__
		} else if (s == "clear") {
			r = ClearScreen(cx, goalscar, module);
			return 1;
		} else if (s == "uname") {
			r = Uname(cx, goalscar, module);
			return 1;
#endif
		} else if (s == "sort") {
			r = SortAscending(cx, goalscar, module);
			return 1;
		} else if (s == "sortascend") {
			r = SortAscending(cx, goalscar, module);
			return 1;
		} else if (s == "sortdescend") {
			r = SortDescending(cx, goalscar, module);
			return 1;
		} else if (s == "findlist") {
			r = FindList(cx, goalscar, module);
			return 1;
		} else if (s == "trim") {
			r = Trim(cx, goalscar, module);
			return 1;
		} else if (s == "lefttrim") {
			r = LeftTrim(cx, goalscar, module);
			return 1;
		} else if (s == "righttrim") {
			r = RightTrim(cx, goalscar, module);
			return 1;
		} else if (s == "chop") {
			r = Chop(cx, goalscar, module);
			return 1;
		} else if (s == "chomp") {
			r = Chomp(cx, goalscar, module);
			return 1;
		} else if (s == "strreverse") {
			r = StrReverse(cx, goalscar, module);
			return 1;
		} else if (s == "strrepeat") {
			r = StrRepeat(cx, goalscar, module);
			return 1;
		} else if (s == "strshiftright") {
			r = StrShiftRight(cx, goalscar, module);
			return 1;
		} else if (s == "strshiftleft") {
			r = StrShiftLeft(cx, goalscar, module);
			return 1;
		} else if (s == "strrotateright") {
			r = StrRotateRight(cx, goalscar, module);
			return 1;
		} else if (s == "strrotateleft") {
			r = StrRotateLeft(cx, goalscar, module);
			return 1;
		} else if (s == "strsort") {
			r = StrSort(cx, goalscar, module);
			return 1;
		} else if (s == "strsortreverse") {
			r = StrSortReverse(cx, goalscar, module);
			return 1;
		} else if (s == "strlen") {
			r = StrLen(cx, goalscar, module);
			return 1;
		} else if (s == "strbyte") {
			r = StrByte(cx, goalscar, module);
			return 1;
		} else if (s == "strfry") {
			r = StrFry(cx, goalscar, module);
			return 1;
		} else if (s == "strdelcntl") {
			r = StrDelcntl(cx, goalscar, module);
			return 1;
		} else if (s == "seq") {
			r = Seq(cx, goalscar, module);
			return 1;
		} else if (s == "padding") {
			r = Padding(cx, goalscar, module);
			return 1;
		} else if (s == "append") {
			r = DoAppend(cx, goalscar, module);
			return 1;
		} else if (s == "checkObj") {
			r = CheckObj(cx, goalscar, module);
			return 1;
		} else if (s == "countnode") {
			r = DoCountNode(cx, goalscar, module);
			return 1;
		} else if (s == "gc") {
			r = 1;
			GC();
			return 1;
		}
	}
	r = -1;
	syserr("::sys %s: The predicate that did not exist in the sys module is used. \n"
			, s.c_str());
	return 1;
}

int CmdArgs(Context* cx, Node* goalscar, List* module)
{
	extern int	pargc;
	extern char**	pargv;

	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <args VAR> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("args: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("args: argument of args should be a variable. ");
		return 0;
	}

	Node*	n = Nil;

	for (int i=1; i < pargc; i++) {
		n = Append(n, MkList(mka(pargv[i])));
	}

	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(n);

	PushStack(cx, Nil, Nil, env);
	return 1;
	
}

int DlibPath(Context* cx, Node* goalscar, List* module)
{
	extern int	pargc;
	extern char**	pargv;

	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <DLIBPATH VAR> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("DLIBPATH: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		if (nvar->kind() == ATOM) {	// set DLIBPATH
			std::string sdpath;
			
			((Atom*)nvar)->toString(sdpath);
			// keep the change process-local: do not mutate the
			// environment (children inherit it) and do not keep
			// pointers into temporaries (MinGW putenv bug).
			dlibpath_local = sdpath;
			dlibpath_localset = 1;
			GetLibPath(dlibpath_local.c_str());
			return 1;
		}
		syserr("DLIBPATH: argument of args should be a variable or an atom. \n");
		return 0;		
	}

	GetLibPath();

	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(Dup(dlibpathnode));

	PushStack(cx, Nil, Nil, env);
	return 1;
	
}

int CutAll(Context* cx, Node* goalscar, List* module)
{
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <cutall> \n");
		return 0;
	}
	cx->CutAll();
	
	return 1;
}


int DoMkPred(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <mkpred LIST> \n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	Node* n1   = g->Cdr()->Car();

	if (nvar->kind() != UNDEF) {
		syserr("usage : <mkpred LIST> \n");
		return 0;
	}

	int rn;

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("mkpred: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* prd = MkPred(n1);
		
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(prd);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}


int Write(Context* cx, Node* goalscar, List* module)
{
	Node*	n = goalscar->Cdr()->Val();
	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("write: failed in the evaluation of the argument. \n");
		return 0;
	}

	n->Car()->print(cx->ioout);
	n->Cdr()->printcdr(cx->ioout);

	return 1;
}

int WriteNl(Context* cx, Node* goalscar, List* module)
{
	int rn;

	if (ListLength(goalscar) != 1) {
		if ((rn=Write(cx, goalscar, module)) <= 0) {
			syserr("writenl: failed in the evaluation of the argument. \n");
			return 0;
		}
	}
	
	fprintf(cx->ioout, "\n");
	return 1;
}

int dois(Context* cx, Node* goalscar, List* module)
{
	Node*	env = Nil->Cons(Nil);
	
	Node* n = goalscar->Cdr()->Val();
	if (ListLength(n) != 2) {
		syserr("usage : <is LIST1 LIST2>\n");
		return 0;
	}
	Node* n1 = n->Car();
	Node* n2 = n->Cdr()->Car();

	if (Unification(n1, n2, env, cx)) {
		PushStack(cx, Nil, Nil, env);
		return 1;
	}
	return -1;
}

int eq(Context* cx, Node* goalscar, List* module)
{
	Node*	env = Nil->Cons(Nil);
	
	Node* n = goalscar->Cdr()->Val();
	if (ListLength(n) != 2) {
		syserr("usage : <eq LIST1 LIST2>\n");
		return 0;
	}
	Node* n1 = n->Car();
	Node* n2 = n->Cdr()->Car();

	if (Unification(n1, n2, env, cx)) {
		PushStack(cx, Nil, Nil, env);
		return 1;
	}
	return -1;
}

int noteq(Context* cx, Node* goalscar, List* module)
{
	Node*	env = Nil->Cons(Nil);
	
	Node* n = goalscar->Cdr()->Val();
	if (ListLength(n) != 2) {
		syserr("usage : <noteq LIST1 LIST2>\n");
		return 0;
	}
	Node* n1 = n->Car();
	Node* n2 = n->Cdr()->Car();

	if (Unification(n1, n2, env, cx)) {
		PushStack(cx, Nil, Nil, env);
		return -1;
	}
	return 1;
}

int isNil(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;
	
	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isNil: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car() == Nil) {
		return 1;
	} else {
		return -1;
	}
}

int isAtom(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;

	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isAtom: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car()->kind() == ATOM) {
		return 1;
	} else {
		return -1;
	}
}

int isList(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;

	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isList: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car()->kind() == LIST) {
		return 1;
	} else {
		return -1;
	}
}

int isPred(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;

	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	if (n->Car()->kind() == PRED) {
		return 1;
	} else {
		return -1;
	}
}

int isVar(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;

	n = n->Cdr();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isVar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((n->Car()->kind() == VAR) || (n->Car()->kind() == UNDEF)) {
		return 1;
	} else {
		return -1;
	}

}

int isUndefVar(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;

	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isUndefVar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car()->kind() == UNDEF) {
		return 1;
	} else {
		return -1;
	}
}

int isFloat(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;
	long double	d;
	
	n = n->Cdr()->Val();
	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isFloat: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car()->kind() != ATOM) {
		return -1;
	}
	if (((Atom*)(n->Car()))->toFloat(d)) {
		return 1;
	} else {
		return -1;
	}

}

int isInteger(Context* cx, Node* n, List* module)
{
	Node* goalscar = n;
	long long i;
	
	n = n->Cdr()->Val();

	if (ListLength(n) != 1) {
		return -1;
	}

	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("isInteger: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n->Car()->kind() != ATOM) {
		return -1;
	}
	if (((Atom*)(n->Car()))->toInt(i)) {
		return 1;
	} else {
		return -1;
	}
}


int isTrue(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		return -1;
	}

	Node* gl = goalscar->Cdr()->Car()->Val();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	int r;
	if ((r=Unify(cx2, gl, module))) {
		cx->Merge(cx2);
	}

	cxpop(cx2);

	delete cx2;
	cx2 = 0;

	return r;
}

int isFalse(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		return -1;
	}

	Node* gl = goalscar->Cdr()->Car()->Val();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	int r;
	if ((r=Unify(cx2, gl, module))) {
		cx->Merge(cx2);
	}

	cxpop(cx2);

	delete cx2;
	cx2 = 0;

	if (r > 0) {
		return -1;
	} else if (r == 0) {
		return 1;
	}
	return r;
}

int isUnknown(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		return -1;
	}

	Node* gl = goalscar->Cdr()->Car()->Val();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	int r;
	if ((r=Unify(cx2, gl, module))) {
		cx->Merge(cx2);
	}

	cxpop(cx2);

	delete cx2;
	cx2 = 0;

	if (r > 0) {
		return -1;
	} else if (r == 0) {
		return -1;
	}
	return 1;
}


int isRegistered(Context* cx, Node* goalscar, List* module)
{
	Node* n = goalscar;

	n = n->Cdr()->Val();
	if (ListLength(n) != 2) {
		syserr("usage : <isRegistered VAL LIST>\n");
		return 0;
	}

	Node* nval = n->Car();
	
	int rn;

	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("isRegistered: failed in the evaluation of the argument. \n");
		return 0;
	}

	n = n->Cdr();
	Node* nlist = n->Car();

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("isRegistered: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((nlist->kind() != LIST) && (nlist != Nil)){
		syserr("usage : <isRegistered VAL LIST>\n");
		return 0;
	}

	for ( ; nlist->kind() != ATOM; nlist=nlist->Cdr()) {
		if (nlist->Car()->Eq(nval)) {
			return 1;
		}
	}
	return -1;
}

int isUnregistered(Context* cx, Node* goalscar, List* module)
{
	Node* n = goalscar;

	n = n->Cdr()->Val();
	if (ListLength(n) != 2) {
		syserr("usage : <isUnregistered VAL LIST>\n");
		return 0;
	}

	Node* nval = n->Car();
	
	int rn;

	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("isUnregistered: failed in the evaluation of the argument. \n");
		return 0;
	}

	n = n->Cdr();
	Node* nlist = n->Car();

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("isUnregistered: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <isUnregistered VAL LIST>\n");
		return 0;
	}

	for ( ; nlist->kind() != ATOM; nlist=nlist->Cdr()) {
		if (nlist->Car()->Eq(nval)) {
			return -1;
		}
	}
	return 1;
}

int Max(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <max VAR LIST> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("max: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <max VAR LIST> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <max VAR LIST> \n");
		return 0;
	}

	long long max=0, num;
	Node* n;
	n = nlist;

	if ((n->Car()->kind() != ATOM) || !((Atom*)(n->Car()))->toInt(max)) {
		syserr("max: argument have to be number. \n");
		return 0;
	}

	for ( ; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();

		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("max: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();

		if ((np->Car()->kind() != ATOM) 
				|| !((Atom*)np->Car())->toInt(num)) {
			syserr("max: argument have to be number. \n");
			return 0;
		}
		if (num > max) {
			max = num;
		}
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(max));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Min(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <min VAR LIST> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("min: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <min VAR LIST> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <min VAR LIST> \n");
		return 0;
	}

	long long min=0, num;
	Node* n;
	n = nlist;

	if ((n->Car()->kind() != ATOM) || !((Atom*)(n->Car()))->toInt(min)) {
		syserr("min: argument have to be number. \n");
		return 0;
	}

	for ( ; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("min: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->Car()->kind() != ATOM) 
				|| !((Atom*)np->Car())->toInt(num)) {
			syserr("min: argument have to be number. \n");
			return 0;
		}
		if (num < min) {
			min = num;
		}
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(min));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Maxf(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <maxf VAR LIST> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("maxf: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <maxf VAR LIST> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <maxf VAR LIST> \n");
		return 0;
	}

	long double max=0, num;
	Node* n;
	n = nlist;

	if ((n->Car()->kind() != ATOM) || !((Atom*)(n->Car()))->toFloat(max)) {
		syserr("maxf: argument have to be number. \n");
		return 0;
	}

	for ( ; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("maxf: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->Car()->kind() != ATOM) 
				|| !((Atom*)np->Car())->toFloat(num)) {
			syserr("maxf: argument have to be number. \n");
			return 0;
		}
		if (num > max) {
			max = num;
		}
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(max));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Minf(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <minf VAR LIST> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("minf: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <minf VAR LIST> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <minf VAR LIST> \n");
		return 0;
	}

	long double min=0, num;
	Node* n;
	n = nlist;

	if ((n->Car()->kind() != ATOM) || !((Atom*)(n->Car()))->toFloat(min)) {
		syserr("minf: argument have to be number. \n");
		return 0;
	}

	for ( ; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("minf: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->Car()->kind() != ATOM) 
				|| !((Atom*)np->Car())->toFloat(num)) {
			syserr("minf: argument have to be number. \n");
			return 0;
		}
		if (num < min) {
			min = num;
		}
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(min));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Sum(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <sum VAR LIST ...> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("sum: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <sum VAR LIST ...> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <sum VAR LIST ...> \n");
		return 0;
	}

	long long sum = 0, num;
	Node* n;
	n = nlist;

	for (n = nlist; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("sum: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->kind() != ATOM) 
				|| !((Atom*)np)->toInt(num)) {
			syserr("sum: argument have to be number. \n");
			return 0;
		}
		sum += num;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(sum));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Sumf(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <sumf VAR LIST ...> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("sumf: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <sumf VAR LIST ...> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <sumf VAR LIST ...> \n");
		return 0;
	}

	long double sum = 0, num;
	Node* n;
	n = nlist;

	for (n = nlist; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("sumf: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->kind() != ATOM) 
				|| !((Atom*)np)->toFloat(num)) {
			syserr("sumf: argument have to be number. \n");
			return 0;
		}
		sum += num;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(sum));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Avg(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <avg VAR LIST ...> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("avg: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <avg VAR LIST ...> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <avg VAR LIST ...> \n");
		return 0;
	}

	int count = 0;
	long long sum = 0, num;
	Node* n;
	n = nlist;

	for (n = nlist; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("avg: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->kind() != ATOM) 
				|| !((Atom*)np)->toInt(num)) {
			syserr("avg: argument have to be number. \n");
			return 0;
		}
		sum += num;
		count++;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(sum/count));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Avgf(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <avgf VAR LIST ...> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("avgf: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <avgf VAR LIST ...> \n");
		return 0;
	}

	Node* nlist = g->Cdr()->Val();
	if ((ll == 2) && (nlist->Car()->kind() == LIST)) {
		nlist = nlist->Car();
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <avgf VAR LIST ...> \n");
		return 0;
	}

	int count = 0;
	long double sum = 0, num;
	Node* n;
	n = nlist;

	for (n = nlist; n->kind() != ATOM; n = n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("avgf: failed in the evaluation of the argument. \n");
			return 0;
		}

		np = np->Val();
		if ((np->kind() != ATOM) 
				|| !((Atom*)np)->toFloat(num)) {
			syserr("avgf: argument have to be number. \n");
			return 0;
		}
		sum += num;
		count++;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(sum/count));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int DoOpenR(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <openr FILENAME [PRED]>\n");
		return 0;
	}

	Node* fname = goalscar->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, fname, goalscar, module)) <= 0) {
		syserr("openr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (fname->kind() != ATOM) {
		syserr("usage : <openr FILENAME [PRED]>\n");
		return 0;
	}

	if (fname == Nil) {
		syserr("usage : <openr FILENAME [PRED]>\n");
		return 0;
	}
	
	std::string sfname;
	((Atom*)fname)->toString(sfname);

	FILE* fd;
	fd = fopen(sfname.c_str(), "rb");
	if (fd == NULL) {
		return 0;
	}
	

	Node*	gl = goalscar->Cdr()->Cdr();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = fd;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	int r;
	r=Unify(cx2, gl, cx->module);

	cxpop(cx2);

	if (cx2->ioin != stdin) {
		fclose(cx2->ioin);
	}

	delete cx2;
	cx2 = 0;

	return r;
}

int DoOpenW(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <openw FILENAME [PRED]>\n");
		return 0;
	}

	Node* fname = goalscar->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, fname, goalscar, module)) <= 0) {
		syserr("openw: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (fname->kind() != ATOM) {
		syserr("usage : <openw FILENAME [PRED]>\n");
		return 0;
	}

	if (fname == Nil) {
		syserr("usage : <openw FILENAME [PRED]>\n");
		return 0;
	}
	
	std::string sfname;
	((Atom*)fname)->toString(sfname);
	FILE* fd;
	fd = fopen(sfname.c_str(), "w");
	if (fd == NULL) {
		return 0;
	}


	Node*	gl = goalscar->Cdr()->Cdr();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = fd;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;
	
	cxpush(cx2, gl);

	int r;
	r=Unify(cx2, gl, cx->module);

	cxpop(cx2);

	if (cx2->ioout != stdout) {
		fclose(cx2->ioout);
	}

	delete cx2;
	cx2 = 0;

	return r;
}

int DoOpenWP(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <openwp FILENAME [PRED]>\n");
		return 0;
	}

	Node* fname = goalscar->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, fname, goalscar, module)) <= 0) {
		syserr("openwp: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (fname->kind() != ATOM) {
		syserr("usage : <openwp FILENAME [PRED]>\n");
		return 0;
	}

	if (fname == Nil) {
		syserr("usage : <openwp FILENAME [PRED]>\n");
		return 0;
	}
	
	std::string sfname;
	((Atom*)fname)->toString(sfname);
	FILE* fd;
	fd = fopen(sfname.c_str(), "w+");
	if (fd == NULL) {
		return 0;
	}

	Node*	gl = goalscar->Cdr()->Cdr();

	Context *cx2 = new Context(cx->module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = fd;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;
	
	cxpush(cx2, gl);

	int r;
	r=Unify(cx2, gl, cx->module);

	cxpop(cx2);

	if (cx2->ioout != stdout) {
		fclose(cx2->ioout);
	}

	delete cx2;
	cx2 = 0;

	return r;
}



#ifndef __MINGW32__
/* ------------------------------------------------------------------ */
/*  HTTP(S) client predicates                                          */
/*                                                                     */
/*  <http METHOD URL HEADERS BODY STATUS RESP-HEADERS RESP-BODY>       */
/*                                                                     */
/*  The transfer is performed by the system curl executable (no shell  */
/*  is involved), HTTPS only, TLS verification always enabled, no      */
/*  redirects, host allowlist via --net-allow.                          */
/* ------------------------------------------------------------------ */

namespace {

const size_t HTTP_MAX_URL = 8192;
const size_t HTTP_MAX_REQ_BODY = 4 * 1024 * 1024;
const size_t HTTP_MAX_RESP_BODY = 8 * 1024 * 1024;
const size_t HTTP_MAX_RESP_HEADERS = 256 * 1024;
const size_t HTTP_MAX_REQ_HEADER_BYTES = 16 * 1024;
const size_t HTTP_MAX_REQ_HEADER_COUNT = 64;
const size_t HTTP_MAX_HEADER_LINE = 8192;
const size_t HTTP_MAX_RESP_HEADER_COUNT = 256;
const long long HTTP_HARD_TIMEOUT_MS = 45000;

struct HttpTempFile {
	std::string path;
	~HttpTempFile() {
		if (!path.empty()) {
			unlink(path.c_str());
		}
	}
};

static std::string HttpLower(const std::string& s)
{
	std::string r = s;
	for (size_t i = 0; i < r.size(); i++) {
		if (r[i] >= 'A' && r[i] <= 'Z') {
			r[i] = (char)(r[i] - 'A' + 'a');
		}
	}
	return r;
}

static std::string HttpTrim(const std::string& s)
{
	size_t b = 0, e = s.size();
	while (b < e && (s[b] == ' ' || s[b] == '\t')) b++;
	while (e > b && (s[e-1] == ' ' || s[e-1] == '\t')) e--;
	return s.substr(b, e - b);
}

static bool HttpIsDigits(const std::string& s)
{
	if (s.empty()) return false;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] < '0' || s[i] > '9') return false;
	}
	return true;
}

static std::string HttpDec(int n)
{
	char buf[32];
	snprintf(buf, sizeof(buf), "%d", n);
	return std::string(buf);
}

/* returns 0: network disabled, 1: host denied, 2: allowed */
static int HttpHostAccess(const std::string& host, int port)
{
	if (NetAllowSpec.empty()) {
		return 0;
	}
	bool any = false;
	const char* p = NetAllowSpec.c_str();
	while (*p) {
		const char* q = p;
		while (*q && *q != ',') q++;
		std::string ent = HttpTrim(std::string(p, (size_t)(q - p)));
		p = *q ? q + 1 : q;
		if (ent.empty()) continue;
		any = true;

		int eport = -1;
		std::string pat = ent;
		size_t c = ent.find_last_of(':');
		if (c != std::string::npos) {
			std::string ps = ent.substr(c + 1);
			if (!HttpIsDigits(ps) || ps.size() > 5) continue;
			eport = atoi(ps.c_str());
			if (eport < 1 || eport > 65535) continue;
			pat = ent.substr(0, c);
		}

		std::string lpat = HttpLower(pat);
		if (lpat.empty()) continue;

		bool match = false;
		if (lpat == "*") {
			match = true;
		} else if (lpat.size() > 2 && lpat[0] == '*' && lpat[1] == '.') {
			std::string suf = lpat.substr(1);
			if (host.size() > suf.size() &&
			    host.compare(host.size() - suf.size(), suf.size(), suf) == 0) {
				match = true;
			}
		} else {
			match = (host == lpat);
		}
		if (!match) continue;

		if (eport < 0) {
			if (port == 443) return 2;
		} else {
			if (port == eport) return 2;
		}
	}
	return any ? 1 : 0;
}

static bool HttpParseUrl(const std::string& url, std::string& host,
                         int& port, std::string& err)
{
	if (url.empty()) {
		err = "URL is empty";
		return false;
	}
	if (url.size() > HTTP_MAX_URL) {
		err = "URL is too long";
		return false;
	}
	for (size_t i = 0; i < url.size(); i++) {
		unsigned char c = (unsigned char)url[i];
		if (c <= 0x20 || c == 0x7f || c == '"' || c == '\\') {
			err = "URL contains an invalid character";
			return false;
		}
	}
	size_t sep = url.find("://");
	if (sep == std::string::npos) {
		err = "URL has no scheme";
		return false;
	}
	if (HttpLower(url.substr(0, sep)) != "https") {
		err = "only https:// URLs are allowed";
		return false;
	}
	size_t abeg = sep + 3;
	size_t aend = url.find_first_of("/?#", abeg);
	if (aend == std::string::npos) aend = url.size();
	std::string auth = url.substr(abeg, aend - abeg);
	if (auth.empty()) {
		err = "URL has no host";
		return false;
	}
	if (auth.find('@') != std::string::npos) {
		err = "userinfo in URL is not allowed";
		return false;
	}
	if (auth.find('[') != std::string::npos || auth.find(']') != std::string::npos) {
		err = "IPv6 literal hosts are not supported";
		return false;
	}

	std::string h;
	port = 443;
	size_t colon = auth.find(':');
	if (colon != std::string::npos) {
		if (auth.find(':', colon + 1) != std::string::npos) {
			err = "invalid host:port in URL";
			return false;
		}
		h = auth.substr(0, colon);
		std::string ps = auth.substr(colon + 1);
		if (!HttpIsDigits(ps) || ps.size() > 5) {
			err = "invalid port in URL";
			return false;
		}
		port = atoi(ps.c_str());
		if (port < 1 || port > 65535) {
			err = "invalid port in URL";
			return false;
		}
	} else {
		h = auth;
	}

	if (h.empty() || h.size() > 253) {
		err = "invalid host in URL";
		return false;
	}
	size_t start = 0;
	for (;;) {
		size_t dot = h.find('.', start);
		std::string label = (dot == std::string::npos)
		                    ? h.substr(start) : h.substr(start, dot - start);
		if (label.empty() || label.size() > 63) {
			err = "invalid host in URL";
			return false;
		}
		for (size_t i = 0; i < label.size(); i++) {
			char c = label[i];
			bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
			          || (c >= '0' && c <= '9') || c == '-';
			if (!ok) {
				err = "invalid host in URL";
				return false;
			}
		}
		if (label[0] == '-' || label[label.size() - 1] == '-') {
			err = "invalid host in URL";
			return false;
		}
		if (dot == std::string::npos) break;
		start = dot + 1;
	}

	host = HttpLower(h);
	return true;
}

static bool HttpMethodAllowed(const std::string& m)
{
	return m == "GET" || m == "POST" || m == "PUT" || m == "PATCH"
	       || m == "DELETE" || m == "HEAD" || m == "OPTIONS";
}

static bool HttpIsTchar(unsigned char c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
	    || (c >= '0' && c <= '9')) {
		return true;
	}
	switch (c) {
	case '!': case '#': case '$': case '%': case '&': case '\'':
	case '*': case '+': case '-': case '.': case '^': case '_':
	case '`': case '|': case '~':
		return true;
	}
	return false;
}

static bool HttpCheckHeader(const std::string& line, std::string& out,
                            std::string& err)
{
	if (line.size() > HTTP_MAX_HEADER_LINE) {
		err = "request header line is too long";
		return false;
	}
	for (size_t i = 0; i < line.size(); i++) {
		unsigned char c = (unsigned char)line[i];
		if (c == '\r' || c == '\n' || c == '\0') {
			err = "request header contains an invalid character";
			return false;
		}
	}
	size_t colon = line.find(':');
	if (colon == std::string::npos || colon == 0) {
		err = "request header must be a string 'Name: value'";
		return false;
	}
	std::string name = line.substr(0, colon);
	for (size_t i = 0; i < name.size(); i++) {
		if (!HttpIsTchar((unsigned char)name[i])) {
			err = "invalid request header name";
			return false;
		}
	}
	std::string lname = HttpLower(name);
	if (lname == "host" || lname == "content-length"
	    || lname == "transfer-encoding" || lname == "connection"
	    || lname == "expect" || lname == "proxy-connection"
	    || lname == "proxy-authorization") {
		err = "request header '" + name + "' is not allowed";
		return false;
	}
	std::string value = HttpTrim(line.substr(colon + 1));
	for (size_t i = 0; i < value.size(); i++) {
		unsigned char c = (unsigned char)value[i];
		if (c == '\t') continue;
		if (c < 0x20 || c == 0x7f) {
			err = "request header value contains a control character";
			return false;
		}
	}
	out = name + ": " + value;
	return true;
}

static void HttpCurlQuote(const std::string& in, std::string& out)
{
	out += '"';
	for (size_t i = 0; i < in.size(); i++) {
		unsigned char c = (unsigned char)in[i];
		switch (c) {
		case '\\': out += "\\\\"; break;
		case '"':  out += "\\\""; break;
		case '\t': out += "\\t"; break;
		case '\r': out += "\\r"; break;
		case '\n': out += "\\n"; break;
		default:   out += (char)c; break;
		}
	}
	out += '"';
}

static void HttpSetCloexec(int fd)
{
	int fl = fcntl(fd, F_GETFD, 0);
	if (fl >= 0) fcntl(fd, F_SETFD, fl | FD_CLOEXEC);
}

static void HttpSetNonblock(int fd)
{
	int fl = fcntl(fd, F_GETFL, 0);
	if (fl >= 0) fcntl(fd, F_SETFL, fl | O_NONBLOCK);
}

static long long HttpNowMs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (long long)tv.tv_sec * 1000LL + (long long)tv.tv_usec / 1000LL;
}

static const char* HttpFindCurl()
{
	static const char* const paths[] = {
		"/usr/bin/curl", "/bin/curl", "/usr/local/bin/curl",
		"/usr/bin/curl-minimal", NULL
	};
	for (int i = 0; paths[i] != NULL; i++) {
		if (access(paths[i], X_OK) == 0) {
			return paths[i];
		}
	}
	return NULL;
}

static bool HttpWriteBodyFile(HttpTempFile& tf, const std::string& body,
                              std::string& err)
{
#ifdef P_tmpdir
	const char* tmpdir = P_tmpdir;
#else
	const char* tmpdir = "/tmp";
#endif
	char tmpl[MAXPATHLEN];
	int n = snprintf(tmpl, sizeof(tmpl), "%s/descartes-body-XXXXXX", tmpdir);
	if (n < 0 || (size_t)n >= sizeof(tmpl)) {
		err = "temporary path is too long";
		return false;
	}
	int fd = mkstemp(tmpl);
	if (fd < 0) {
		err = "cannot create a temporary file";
		return false;
	}
	tf.path = tmpl;
	size_t off = 0;
	while (off < body.size()) {
		ssize_t w = write(fd, body.data() + off, body.size() - off);
		if (w < 0) {
			if (errno == EINTR) continue;
			close(fd);
			err = "cannot write a temporary file";
			return false;
		}
		off += (size_t)w;
	}
	if (close(fd) != 0) {
		err = "cannot write a temporary file";
		return false;
	}
	return true;
}

struct HttpOutcome {
	int status;
	std::string body;
	std::vector<std::string> headers;
};

static bool HttpPerform(const std::string& url, const std::string& method,
                        const std::vector<std::string>& reqheaders,
                        const std::string& body, HttpOutcome& out,
                        std::string& err)
{
	const char* curlpath = HttpFindCurl();
	if (curlpath == NULL) {
		err = "curl executable was not found (/usr/bin/curl etc.)";
		return false;
	}

	std::string cfg;
	cfg += "url = ";
	HttpCurlQuote(url, cfg);
	cfg += "\n";
	if (!NetCaCertPath.empty()) {
		cfg += "cacert = ";
		HttpCurlQuote(NetCaCertPath, cfg);
		cfg += "\n";
	}
	if (method != "HEAD") {
		cfg += "request = ";
		HttpCurlQuote(method, cfg);
		cfg += "\n";
	}
	for (size_t i = 0; i < reqheaders.size(); i++) {
		cfg += "header = ";
		HttpCurlQuote(reqheaders[i], cfg);
		cfg += "\n";
	}

	bool sendbody = (!body.empty()) || method == "POST"
	                || method == "PUT" || method == "PATCH";
	HttpTempFile bodyfile;
	if (sendbody) {
		if (!HttpWriteBodyFile(bodyfile, body, err)) {
			return false;
		}
	}

	int cfgp[2] = { -1, -1 };
	int outp[2] = { -1, -1 };
	int errp[2] = { -1, -1 };
	if (pipe(cfgp) != 0) {
		err = "cannot create a pipe";
		return false;
	}
	if (pipe(outp) != 0) {
		close(cfgp[0]); close(cfgp[1]);
		err = "cannot create a pipe";
		return false;
	}
	if (pipe(errp) != 0) {
		close(cfgp[0]); close(cfgp[1]);
		close(outp[0]); close(outp[1]);
		err = "cannot create a pipe";
		return false;
	}
	HttpSetCloexec(cfgp[0]); HttpSetCloexec(cfgp[1]);
	HttpSetCloexec(outp[0]); HttpSetCloexec(outp[1]);
	HttpSetCloexec(errp[0]); HttpSetCloexec(errp[1]);

	std::vector<const char*> av;
	av.push_back(curlpath);
	av.push_back("-q");
	av.push_back("--silent");
	av.push_back("--proto");
	av.push_back("=https");
	av.push_back("--max-redirs");
	av.push_back("0");
	av.push_back("--globoff");
	av.push_back("--proxy");
	av.push_back("");
	av.push_back("--noproxy");
	av.push_back("*");
	av.push_back("--tlsv1.2");
	av.push_back("--connect-timeout");
	av.push_back("10");
	av.push_back("--max-time");
	av.push_back("30");
	av.push_back("--user-agent");
	av.push_back("descartes-http");
	av.push_back("--dump-header");
	av.push_back("/dev/stderr");
	av.push_back("--config");
	av.push_back("-");
	std::string bodyarg;
	if (method == "HEAD") {
		av.push_back("--head");
		av.push_back("--output");
		av.push_back("/dev/null");
	}
	if (sendbody) {
		bodyarg = "@" + bodyfile.path;
		av.push_back("--data-binary");
		av.push_back(bodyarg.c_str());
	}
	av.push_back(NULL);

	pid_t pid = fork();
	if (pid < 0) {
		close(cfgp[0]); close(cfgp[1]);
		close(outp[0]); close(outp[1]);
		close(errp[0]); close(errp[1]);
		err = "fork failed";
		return false;
	}
	if (pid == 0) {
		signal(SIGPIPE, SIG_DFL);
		dup2(cfgp[0], STDIN_FILENO);
		dup2(outp[1], STDOUT_FILENO);
		dup2(errp[1], STDERR_FILENO);
		close(cfgp[0]); close(cfgp[1]);
		close(outp[0]); close(outp[1]);
		close(errp[0]); close(errp[1]);
		char* const empty_env[] = { NULL };
		execve(curlpath, (char* const*)&av[0], empty_env);
		_exit(127);
	}

	close(cfgp[0]); cfgp[0] = -1;
	close(outp[1]); outp[1] = -1;
	close(errp[1]); errp[1] = -1;

	HttpSetNonblock(cfgp[1]);
	HttpSetNonblock(outp[0]);
	HttpSetNonblock(errp[0]);

	struct sigaction sa_old, sa_new;
	bool sig_saved = false;
	if (sigaction(SIGPIPE, NULL, &sa_old) == 0) {
		sa_new = sa_old;
		sa_new.sa_handler = SIG_IGN;
		sigemptyset(&sa_new.sa_mask);
		sa_new.sa_flags = 0;
		if (sigaction(SIGPIPE, &sa_new, NULL) == 0) {
			sig_saved = true;
		}
	}

	int cfgfd = cfgp[1];
	int outfd = outp[0];
	int errfd = errp[0];
	size_t cfgoff = 0;
	std::string respbody;
	std::string hdrs;
	bool failed = false;
	long long deadline = HttpNowMs() + HTTP_HARD_TIMEOUT_MS;

	while (cfgfd >= 0 || outfd >= 0 || errfd >= 0) {
		struct pollfd p[3];
		int n = 0;
		int ic = -1, io = -1, ie = -1;
		if (cfgfd >= 0) {
			p[n].fd = cfgfd; p[n].events = POLLOUT; p[n].revents = 0;
			ic = n; n++;
		}
		if (outfd >= 0) {
			p[n].fd = outfd; p[n].events = POLLIN; p[n].revents = 0;
			io = n; n++;
		}
		if (errfd >= 0) {
			p[n].fd = errfd; p[n].events = POLLIN; p[n].revents = 0;
			ie = n; n++;
		}
		long long rem = deadline - HttpNowMs();
		if (rem <= 0) {
			failed = true;
			err = "request timed out";
			break;
		}
		int pr = poll(p, n, (int)(rem > 500 ? 500 : rem));
		if (pr < 0) {
			if (errno == EINTR) continue;
			failed = true;
			err = "poll failed";
			break;
		}
		if (ic >= 0 && (p[ic].revents & (POLLOUT | POLLERR | POLLHUP))) {
			if (cfgoff < cfg.size()) {
				ssize_t w = write(cfgfd, cfg.data() + cfgoff,
				                  cfg.size() - cfgoff);
				if (w > 0) {
					cfgoff += (size_t)w;
				} else if (w < 0 && errno == EINTR) {
					/* retry */
				} else if (w < 0 && (errno == EAGAIN
				                     || errno == EWOULDBLOCK)) {
					/* retry later */
				} else {
					close(cfgfd);
					cfgfd = -1;
				}
			}
			if (cfgfd >= 0 && cfgoff >= cfg.size()) {
				close(cfgfd);
				cfgfd = -1;
			}
		}
		if (io >= 0 && (p[io].revents & (POLLIN | POLLHUP | POLLERR))) {
			char buf[65536];
			for (;;) {
				ssize_t r = read(outfd, buf, sizeof(buf));
				if (r > 0) {
					if (respbody.size() + (size_t)r > HTTP_MAX_RESP_BODY) {
						failed = true;
						err = "response body is too large";
						break;
					}
					respbody.append(buf, (size_t)r);
				} else if (r == 0) {
					close(outfd);
					outfd = -1;
					break;
				} else if (errno == EINTR) {
					continue;
				} else if (errno == EAGAIN || errno == EWOULDBLOCK) {
					break;
				} else {
					close(outfd);
					outfd = -1;
					break;
				}
			}
			if (failed) break;
		}
		if (ie >= 0 && (p[ie].revents & (POLLIN | POLLHUP | POLLERR))) {
			char buf[65536];
			for (;;) {
				ssize_t r = read(errfd, buf, sizeof(buf));
				if (r > 0) {
					if (hdrs.size() + (size_t)r > HTTP_MAX_RESP_HEADERS) {
						failed = true;
						err = "response headers are too large";
						break;
					}
					hdrs.append(buf, (size_t)r);
				} else if (r == 0) {
					close(errfd);
					errfd = -1;
					break;
				} else if (errno == EINTR) {
					continue;
				} else if (errno == EAGAIN || errno == EWOULDBLOCK) {
					break;
				} else {
					close(errfd);
					errfd = -1;
					break;
				}
			}
			if (failed) break;
		}
	}

	if (failed) {
		kill(pid, SIGKILL);
	}
	if (cfgfd >= 0) close(cfgfd);
	if (outfd >= 0) close(outfd);
	if (errfd >= 0) close(errfd);
	int wstatus = 0;
	pid_t wr;
	do {
		wr = waitpid(pid, &wstatus, 0);
	} while (wr < 0 && errno == EINTR);
	if (sig_saved) {
		sigaction(SIGPIPE, &sa_old, NULL);
	}

	if (failed) {
		return false;
	}
	if (!WIFEXITED(wstatus) || WEXITSTATUS(wstatus) != 0) {
		if (WIFSIGNALED(wstatus)) {
			err = "curl was terminated by signal " + HttpDec(WTERMSIG(wstatus));
		} else {
			int code = WIFEXITED(wstatus) ? WEXITSTATUS(wstatus) : -1;
			err = "curl failed (exit code " + HttpDec(code) + ")";
		}
		return false;
	}

	int status = 0;
	std::vector<std::string> cur;
	size_t pos = 0;
	while (pos <= hdrs.size()) {
		size_t nl = hdrs.find('\n', pos);
		std::string line = (nl == std::string::npos)
		                   ? hdrs.substr(pos) : hdrs.substr(pos, nl - pos);
		pos = (nl == std::string::npos) ? hdrs.size() + 1 : nl + 1;
		if (!line.empty() && line[line.size() - 1] == '\r') {
			line.erase(line.size() - 1);
		}
		if (line.size() >= 5 && line.compare(0, 5, "HTTP/") == 0) {
			size_t sp = line.find(' ');
			status = 0;
			if (sp != std::string::npos) {
				while (sp + 1 < line.size() && line[sp + 1] == ' ') sp++;
				size_t ds = sp + 1;
				if (ds + 3 <= line.size()
				    && line[ds] >= '0' && line[ds] <= '9'
				    && line[ds+1] >= '0' && line[ds+1] <= '9'
				    && line[ds+2] >= '0' && line[ds+2] <= '9') {
					status = (line[ds]-'0')*100
					         + (line[ds+1]-'0')*10
					         + (line[ds+2]-'0');
				}
			}
			cur.clear();
			continue;
		}
		if (line.empty()) continue;
		if (line[0] == ' ' || line[0] == '\t') {
			if (!cur.empty()) {
				std::string cont = HttpTrim(line);
				if (!cont.empty()
				    && cur.back().size() + 1 + cont.size() <= HTTP_MAX_HEADER_LINE) {
					cur.back() += " ";
					cur.back() += cont;
				}
			}
			continue;
		}
		if (line.find(':') == std::string::npos) continue;
		if (cur.size() < HTTP_MAX_RESP_HEADER_COUNT) {
			std::string clean;
			for (size_t i = 0; i < line.size(); i++) {
				if (line[i] != '\0') clean += line[i];
			}
			cur.push_back(clean);
		}
	}

	if (status < 100 || status > 599) {
		err = "no valid HTTP status line in response";
		return false;
	}
	if (respbody.find('\0') != std::string::npos) {
		err = "binary response body is not supported";
		return false;
	}

	out.status = status;
	out.headers = cur;
	out.body = respbody;
	return true;
}

} /* namespace */

int DoHttp(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	if (ListLength(g) != 7) {
		syserr("usage : <http METHOD URL HEADERS BODY STATUS RESP-HEADERS RESP-BODY>\n");
		return -1;
	}

	int rn;
	Node* nmethod = g->Car()->Val();
	if ((rn = FuncArg(cx, nmethod, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of METHOD.\n");
		return -1;
	}
	if (nmethod->kind() != ATOM) {
		syserr("http: METHOD must be a string.\n");
		return -1;
	}
	std::string method;
	((Atom*)nmethod)->toString(method);

	g = g->Cdr();
	Node* nurl = g->Car()->Val();
	if ((rn = FuncArg(cx, nurl, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of URL.\n");
		return -1;
	}
	if (nurl->kind() != ATOM) {
		syserr("http: URL must be a string.\n");
		return -1;
	}
	std::string url;
	((Atom*)nurl)->toString(url);

	g = g->Cdr();
	Node* nhdrs = g->Car()->Val();
	if ((rn = FuncArg(cx, nhdrs, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of HEADERS.\n");
		return -1;
	}
	if (nhdrs != Nil && nhdrs->kind() != LIST) {
		syserr("http: HEADERS must be a list of strings.\n");
		return -1;
	}

	std::vector<std::string> reqheaders;
	if (nhdrs != Nil) {
		size_t total = 0;
		Node* n = nhdrs;
		while (n != Nil) {
			if (n->kind() != LIST) {
				syserr("http: HEADERS must be a list of strings.\n");
				return -1;
			}
			Node* eh = n->Car()->Val();
			if (eh->kind() != ATOM) {
				syserr("http: HEADERS must be a list of strings.\n");
				return -1;
			}
			std::string hs;
			((Atom*)eh)->toString(hs);
			if (reqheaders.size() >= HTTP_MAX_REQ_HEADER_COUNT
			    || hs.size() > HTTP_MAX_HEADER_LINE) {
				fprintf(stderr, "http: too many or too long request headers\n");
				return -1;
			}
			std::string norm, herr;
			if (!HttpCheckHeader(hs, norm, herr)) {
				fprintf(stderr, "http: %s\n", herr.c_str());
				return -1;
			}
			total += norm.size();
			if (total > HTTP_MAX_REQ_HEADER_BYTES) {
				fprintf(stderr, "http: request headers are too large\n");
				return -1;
			}
			reqheaders.push_back(norm);
			n = n->Cdr();
		}
	}

	g = g->Cdr();
	Node* nbody = g->Car()->Val();
	if ((rn = FuncArg(cx, nbody, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of BODY.\n");
		return -1;
	}
	if (nbody->kind() != ATOM) {
		syserr("http: BODY must be a string.\n");
		return -1;
	}
	std::string body;
	((Atom*)nbody)->toString(body);

	g = g->Cdr();
	Node* nstatus = g->Car()->Val();
	if ((rn = FuncArg(cx, nstatus, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of STATUS.\n");
		return -1;
	}
	if (nstatus->kind() != UNDEF) {
		syserr("http: STATUS must be an unbound variable.\n");
		return -1;
	}

	g = g->Cdr();
	Node* nrheaders = g->Car()->Val();
	if ((rn = FuncArg(cx, nrheaders, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of RESP-HEADERS.\n");
		return -1;
	}
	if (nrheaders->kind() != UNDEF) {
		syserr("http: RESP-HEADERS must be an unbound variable.\n");
		return -1;
	}

	g = g->Cdr();
	Node* nrbody = g->Car()->Val();
	if ((rn = FuncArg(cx, nrbody, goalscar, module)) <= 0) {
		syserr("http: failed in the evaluation of RESP-BODY.\n");
		return -1;
	}
	if (nrbody->kind() != UNDEF) {
		syserr("http: RESP-BODY must be an unbound variable.\n");
		return -1;
	}

	if (!HttpMethodAllowed(method)) {
		fprintf(stderr, "http: unsupported method '%s'\n", method.c_str());
		return -1;
	}
	if (method == "HEAD" && !body.empty()) {
		fprintf(stderr, "http: HEAD request must not have a body\n");
		return -1;
	}
	if (body.size() > HTTP_MAX_REQ_BODY) {
		fprintf(stderr, "http: request body is too large\n");
		return -1;
	}
	if (body.find('\0') != std::string::npos) {
		fprintf(stderr, "http: request body contains a NUL byte\n");
		return -1;
	}

	std::string host;
	int port = 443;
	std::string uerr;
	if (!HttpParseUrl(url, host, port, uerr)) {
		fprintf(stderr, "http: %s\n", uerr.c_str());
		return -1;
	}

	int access = HttpHostAccess(host, port);
	if (access == 0) {
		fprintf(stderr, "http: network access is disabled; use --net-allow to list allowed hosts\n");
		return -1;
	}
	if (access == 1) {
		fprintf(stderr, "http: host '%s' is not allowed by --net-allow\n", host.c_str());
		return -1;
	}

	HttpOutcome outcome;
	std::string perr;
	if (!HttpPerform(url, method, reqheaders, body, outcome, perr)) {
		fprintf(stderr, "http: %s\n", perr.c_str());
		return -1;
	}

	Node* hlist = Nil;
	for (size_t i = 0; i < outcome.headers.size(); i++) {
		hlist = Append(hlist, MkList(mka(outcome.headers[i].c_str())));
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nstatus);
	((Undef*)nstatus)->Set(mka((long long)outcome.status));
	SetEnv(env, nrheaders);
	((Undef*)nrheaders)->Set(hlist);
	SetEnv(env, nrbody);
	((Undef*)nrbody)->Set(mka(outcome.body.c_str()));

	PushStack(cx, Nil, Nil, env);
	return 1;
}
#else
int DoHttp(Context* cx, Node* goalscar, List* module)
{
	(void)cx; (void)goalscar; (void)module;
	fprintf(stderr, "http: this predicate is not supported on Windows.\n");
	return -1;
}
#endif

#ifdef __MINGW32__
#ifndef POLLIN
#define POLLIN 0x0001
#endif
#ifndef POLLOUT
#define POLLOUT 0x0004
#endif
static std::string HttpLower(const std::string& s)
{
    std::string r = s;
    for (size_t i = 0; i < r.size(); i++) {
        if (r[i] >= 'A' && r[i] <= 'Z') {
            r[i] = (char)(r[i] - 'A' + 'a');
        }
    }
    return r;
}
static std::string HttpTrim(const std::string& s)
{
    size_t b = 0, e = s.size();
    while (b < e && (s[b] == ' ' || s[b] == '\t')) b++;
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t')) e--;
    return s.substr(b, e - b);
}
static bool HttpIsDigits(const std::string& s)
{
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}
static std::string HttpDec(int n)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", n);
    return std::string(buf);
}
static bool HttpMethodAllowed(const std::string& m)
{
    return m == "GET" || m == "POST" || m == "PUT" || m == "PATCH"
           || m == "DELETE" || m == "HEAD" || m == "OPTIONS";
}
static bool HttpIsTchar(unsigned char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9')) {
        return true;
    }
    switch (c) {
    case '!': case '#': case '$': case '%': case '&': case '\'':
    case '*': case '+': case '-': case '.': case '^': case '_':
    case '`': case '|': case '~':
        return true;
    }
    return false;
}
typedef SOCKET HttpdFd;
#define HTTPD_INVALID_FD INVALID_SOCKET
static long long HttpNowMs()
{
    static LARGE_INTEGER freq;
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    LARGE_INTEGER cnt;
    QueryPerformanceCounter(&cnt);
    if (freq.QuadPart <= 0) {
        return 0;
    }
    return (long long)((cnt.QuadPart * 1000LL) / freq.QuadPart);
}
static bool HttpdWouldBlock()
{
    return WSAGetLastError() == WSAEWOULDBLOCK;
}
static bool HttpdInterrupted()
{
    return WSAGetLastError() == WSAEINTR;
}
static void HttpdCloseFd(HttpdFd fd)
{
    if (fd != HTTPD_INVALID_FD) {
        closesocket(fd);
    }
}
static int HttpdSendRaw(HttpdFd fd, const char* data, size_t len)
{
    int n = (len > 65536) ? 65536 : (int)len;
    return send(fd, data, n, 0);
}
static int HttpdRecvRaw(HttpdFd fd, char* buf, size_t cap)
{
    return recv(fd, buf, (int)cap, 0);
}
static int HttpdPollIn(HttpdFd fd, int timeout_ms)
{
    fd_set rfds;
    FD_ZERO(&rfds);
    FD_SET(fd, &rfds);
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    int r = select(0, &rfds, NULL, NULL, &tv);
    if (r < 0) {
        return -1;
    }
    return r;
}
static void* GWinCryptoLib = NULL;
static void* HttpdDlOpen(const char* name)
{
    (void)name;
    char exe[4096];
    DWORD n = GetModuleFileNameA(NULL, exe, (DWORD)sizeof(exe));
    std::string dir;
    if (n > 0 && n < sizeof(exe)) {
        std::string path(exe, n);
        size_t slash = path.find_last_of("\\/");
        if (slash != std::string::npos) {
            dir = path.substr(0, slash + 1);
        }
    }
    const char* crypto_names[] = {"libcrypto-3-x64.dll", "libcrypto-3.dll",
                                  "libcrypto.dll", "libeay32.dll", NULL};
    for (int i = 0; crypto_names[i] != NULL && GWinCryptoLib == NULL; i++) {
        std::string full = dir + crypto_names[i];
        HMODULE h = LoadLibraryA(full.c_str());
        if (h == NULL) {
            h = LoadLibraryA(crypto_names[i]);
        }
        if (h != NULL) {
            GWinCryptoLib = (void*)h;
        }
    }
    const char* names[] = {"libssl-3-x64.dll", "libssl-3.dll", "libssl.dll",
                           "ssleay32.dll", NULL};
    for (int i = 0; names[i] != NULL; i++) {
        std::string full = dir + names[i];
        HMODULE h = LoadLibraryA(full.c_str());
        if (h == NULL) {
            h = LoadLibraryA(names[i]);
        }
        if (h != NULL) {
            return (void*)h;
        }
    }
    return NULL;
}
static void* HttpdDlSym(void* h, const char* name)
{
    FARPROC fp = GetProcAddress((HMODULE)h, name);
    if (fp == NULL && GWinCryptoLib != NULL) {
        fp = GetProcAddress((HMODULE)GWinCryptoLib, name);
    }
    void* out = NULL;
    memcpy(&out, &fp, sizeof(fp) < sizeof(out) ? sizeof(fp) : sizeof(out));
    return out;
}
static void HttpdDlClose(void* h)
{
    FreeLibrary((HMODULE)h);
}
#else
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
typedef int HttpdFd;
#define HTTPD_INVALID_FD (-1)
static bool HttpdWouldBlock()
{
    return errno == EAGAIN || errno == EWOULDBLOCK;
}
static bool HttpdInterrupted()
{
    return errno == EINTR;
}
static void HttpdCloseFd(HttpdFd fd)
{
    close(fd);
}
static int HttpdSendRaw(HttpdFd fd, const char* data, size_t len)
{
    return (int)send(fd, data, len, MSG_NOSIGNAL);
}
static int HttpdRecvRaw(HttpdFd fd, char* buf, size_t cap)
{
    return (int)recv(fd, buf, cap, 0);
}
static int HttpdPollIn(HttpdFd fd, int timeout_ms)
{
    struct pollfd p;
    p.fd = fd;
    p.events = POLLIN;
    p.revents = 0;
    int r = poll(&p, 1, timeout_ms);
    if (r < 0) {
        return -1;
    }
    return r;
}
static void* HttpdDlOpen(const char* name)
{
    return dlopen(name, RTLD_NOW | RTLD_LOCAL);
}
static void* HttpdDlSym(void* h, const char* name)
{
    return dlsym(h, name);
}
static void HttpdDlClose(void* h)
{
    dlclose(h);
}
#endif

/* ------------------------------------------------------------------ */
/*  HTTP server predicate                                              */
/*                                                                     */
/*  <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>                        */
/*                                                                     */
/*  Listens on PORT (default 0.0.0.0). Supports HTTP/1.0 and 1.1,      */
/*  keep-alive, Content-Length and chunked request bodies. For every   */
/*  request it calls <HANDLER REQUEST RESPONSE> and writes the         */
/*  response term (STATUS HEADERS BODY). MAX-REQUESTS 0 serves until   */
/*  SIGINT. OPTIONS is a list of (key value) pairs.                    */
/* ------------------------------------------------------------------ */

namespace {

const size_t HTTPD_MAX_TARGET = 8192;
const size_t HTTPD_MAX_HEADER_LINE = 8192;

struct HttpdConfig {
    std::string bind_addr;
    int backlog;
    size_t max_header_bytes;
    size_t max_headers;
    size_t max_body;
    long long io_timeout_ms;
    int workers;
    std::string access_log;
    std::string tls_cert;
    std::string tls_key;
    void* tls_ctx;
    HttpdConfig() : bind_addr("0.0.0.0"), backlog(64),
                    max_header_bytes(16 * 1024), max_headers(100),
                    max_body(1024 * 1024), io_timeout_ms(10000),
                    workers(1), tls_ctx(NULL) {}
};

struct HttpdShared {
    volatile sig_atomic_t stop;
    volatile long long served;
};
static HttpdShared* GShared = NULL;

static volatile sig_atomic_t HttpdStopFlag = 0;

static bool HttpdStopping()
{
    return HttpdStopFlag != 0 || (GShared != NULL && GShared->stop != 0);
}

static void HttpdHandleSignal(int signum)
{
    (void)signum;
    HttpdStopFlag = 1;
    if (GShared != NULL) {
        GShared->stop = 1;
    }
}

struct HttpdRequest {
    std::string method;
    std::string target;
    std::string path;
    std::string query;
    std::string version;
    std::string body;
    std::string remote;
    bool keepalive;
    std::vector<std::pair<std::string, std::string> > headers;
    HttpdRequest() : keepalive(false) {}
};

struct HttpdConn {
    HttpdFd fd;
    void* ssl;
    std::string buf;
    HttpdConn(HttpdFd f, void* s = NULL) : fd(f), ssl(s) {}
};

struct HttpdActiveConn {
    HttpdConn* conn;
    const HttpdConfig* cfg;
    const HttpdRequest* req;
    bool keep;
    bool streaming;
    bool ended;
    bool ws;
    bool failed;
    int stream_status;
    size_t stream_bytes;
    HttpdActiveConn() : conn(NULL), cfg(NULL), req(NULL), keep(false),
        streaming(false), ended(false), ws(false), failed(false),
        stream_status(0), stream_bytes(0) {}
};
static HttpdActiveConn* GActive = NULL;

struct HttpdTlsApi {
    void* lib;
    void* (*TLS_server_method)(void);
    void* (*SSL_CTX_new)(void*);
    void (*SSL_CTX_free)(void*);
    int (*SSL_CTX_use_certificate_file)(void*, const char*, int);
    int (*SSL_CTX_use_PrivateKey_file)(void*, const char*, int);
    int (*SSL_CTX_check_private_key)(void*);
    void* (*SSL_new)(void*);
    void (*SSL_free)(void*);
    int (*SSL_set_fd)(void*, int);
    int (*SSL_accept)(void*);
    int (*SSL_read)(void*, void*, int);
    int (*SSL_write)(void*, const void*, int);
    int (*SSL_get_error)(void*, int);
    int (*SSL_shutdown)(void*);
    unsigned long (*ERR_get_error)(void);
    void (*ERR_error_string_n)(unsigned long, char*, size_t);
    HttpdTlsApi() : lib(NULL) {}
};
static HttpdTlsApi GTls;

static void HttpdSetNonblock(HttpdFd fd)
{
#ifdef __MINGW32__
    u_long mode = 1;
    ioctlsocket(fd, FIONBIO, &mode);
#else
    int fl = fcntl(fd, F_GETFL, 0);
    if (fl >= 0) {
        fcntl(fd, F_SETFL, fl | O_NONBLOCK);
    }
#endif
}

/* returns 1: ready, 0: timeout/stop, -1: error */
static int HttpdWaitFd(HttpdFd fd, short events, long long deadline)
{
    for (;;) {
        if (HttpdStopping()) {
            return 0;
        }
        long long rem = deadline - HttpNowMs();
        if (rem <= 0) {
            return 0;
        }
        int waitms = (int)(rem > 500 ? 500 : rem);
#ifdef __MINGW32__
        fd_set rfds, wfds;
        FD_ZERO(&rfds);
        FD_ZERO(&wfds);
        if (events & POLLIN) {
            FD_SET(fd, &rfds);
        }
        if (events & POLLOUT) {
            FD_SET(fd, &wfds);
        }
        struct timeval tv;
        tv.tv_sec = waitms / 1000;
        tv.tv_usec = (waitms % 1000) * 1000;
        int r = select(0, (events & POLLIN) ? &rfds : NULL,
                       (events & POLLOUT) ? &wfds : NULL, NULL, &tv);
        if (r < 0) {
            if (HttpdInterrupted()) {
                continue;
            }
            return -1;
        }
        if (r == 0) {
            continue;
        }
        return 1;
#else
        struct pollfd p;
        p.fd = fd;
        p.events = events;
        p.revents = 0;
        int r = poll(&p, 1, waitms);
        if (r < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (r == 0) continue;
        return 1;
#endif
    }
}

static bool HttpdTlsLoad()
{
    if (GTls.lib != NULL) {
        return true;
    }
    void* h = HttpdDlOpen("libssl.so.3");
    if (h == NULL) {
        return false;
    }
#define HTTPD_TLS_SYM(field, name) do { \
        *(void**)(&GTls.field) = HttpdDlSym(h, name); \
        if (GTls.field == NULL) { HttpdDlClose(h); return false; } \
    } while (0)
    HTTPD_TLS_SYM(TLS_server_method, "TLS_server_method");
    HTTPD_TLS_SYM(SSL_CTX_new, "SSL_CTX_new");
    HTTPD_TLS_SYM(SSL_CTX_free, "SSL_CTX_free");
    HTTPD_TLS_SYM(SSL_CTX_use_certificate_file, "SSL_CTX_use_certificate_file");
    HTTPD_TLS_SYM(SSL_CTX_use_PrivateKey_file, "SSL_CTX_use_PrivateKey_file");
    HTTPD_TLS_SYM(SSL_CTX_check_private_key, "SSL_CTX_check_private_key");
    HTTPD_TLS_SYM(SSL_new, "SSL_new");
    HTTPD_TLS_SYM(SSL_free, "SSL_free");
    HTTPD_TLS_SYM(SSL_set_fd, "SSL_set_fd");
    HTTPD_TLS_SYM(SSL_accept, "SSL_accept");
    HTTPD_TLS_SYM(SSL_read, "SSL_read");
    HTTPD_TLS_SYM(SSL_write, "SSL_write");
    HTTPD_TLS_SYM(SSL_get_error, "SSL_get_error");
    HTTPD_TLS_SYM(SSL_shutdown, "SSL_shutdown");
    HTTPD_TLS_SYM(ERR_get_error, "ERR_get_error");
    HTTPD_TLS_SYM(ERR_error_string_n, "ERR_error_string_n");
#undef HTTPD_TLS_SYM
    GTls.lib = h;
    return true;
}

static std::string HttpdTlsError()
{
    std::string msg = "unknown TLS error";
    unsigned long e = (GTls.ERR_get_error != NULL) ? GTls.ERR_get_error() : 0;
    if (e != 0 && GTls.ERR_error_string_n != NULL) {
        char buf[256];
        GTls.ERR_error_string_n(e, buf, sizeof(buf));
        msg = buf;
    }
    return msg;
}

static bool HttpdTlsAccept(void* ssl, HttpdFd fd, long long timeout_ms, std::string& err)
{
    long long deadline = HttpNowMs() + timeout_ms;
    GTls.SSL_set_fd(ssl, fd);
    for (;;) {
        int r = GTls.SSL_accept(ssl);
        if (r == 1) {
            return true;
        }
        int e = GTls.SSL_get_error(ssl, r);
        if (e == 2 || e == 3) {
            int w = HttpdWaitFd(fd, (e == 2) ? POLLIN : POLLOUT, deadline);
            if (w == 1) {
                continue;
            }
            err = (w == 0) ? "handshake timeout" : "wait failed";
            return false;
        }
        err = HttpdTlsError();
        return false;
    }
}

static bool HttpdSendAll(HttpdFd fd, void* ssl, const std::string& data, long long timeout_ms)
{
    size_t off = 0;
    long long deadline = HttpNowMs() + timeout_ms;
    while (off < data.size()) {
        if (ssl != NULL) {
            size_t chunk = data.size() - off;
            if (chunk > 65536) {
                chunk = 65536;
            }
            int n = GTls.SSL_write(ssl, data.data() + off, (int)chunk);
            if (n > 0) {
                off += (size_t)n;
                continue;
            }
            int e = GTls.SSL_get_error(ssl, n);
            if (e == 2) {
                if (HttpdWaitFd(fd, POLLIN, deadline) != 1) return false;
                continue;
            }
            if (e == 3) {
                if (HttpdWaitFd(fd, POLLOUT, deadline) != 1) return false;
                continue;
            }
            return false;
        }
        int n = HttpdSendRaw(fd, data.data() + off, data.size() - off);
        if (n > 0) {
            off += (size_t)n;
            continue;
        }
        if (n < 0 && HttpdInterrupted()) continue;
        if (n < 0 && HttpdWouldBlock()) {
            if (HttpdWaitFd(fd, POLLOUT, deadline) != 1) {
                return false;
            }
            continue;
        }
        return false;
    }
    return true;
}

/* returns 1: appended data, 0: timeout/stop, -1: error, -2: EOF */
static int HttpdConnFill(HttpdConn& c, long long deadline)
{
    char tmp[8192];
    if (c.ssl != NULL) {
        for (;;) {
            int n = GTls.SSL_read(c.ssl, tmp, (int)sizeof(tmp));
            if (n > 0) {
                c.buf.append(tmp, (size_t)n);
                return 1;
            }
            int e = GTls.SSL_get_error(c.ssl, n);
            if (e == 2) {
                int w = HttpdWaitFd(c.fd, POLLIN, deadline);
                if (w == 0) return 0;
                if (w < 0) return -1;
                continue;
            }
            if (e == 3) {
                int w = HttpdWaitFd(c.fd, POLLOUT, deadline);
                if (w == 0) return 0;
                if (w < 0) return -1;
                continue;
            }
            if (e == 6) return -2;
            if (e == 5 && n == 0) return -2;
            return -1;
        }
    }
    for (;;) {
        int n = HttpdRecvRaw(c.fd, tmp, sizeof(tmp));
        if (n > 0) {
            c.buf.append(tmp, (size_t)n);
            return 1;
        }
        if (n == 0) {
            return -2;
        }
        if (HttpdInterrupted()) continue;
        if (HttpdWouldBlock()) {
            int w = HttpdWaitFd(c.fd, POLLIN, deadline);
            if (w == 0) return 0;
            if (w < 0) return -1;
            continue;
        }
        return -1;
    }
}

static bool HttpdReadLine(HttpdConn& c, long long deadline, size_t maxline,
                          std::string& line, int& status)
{
    for (;;) {
        size_t nl = c.buf.find("\r\n");
        if (nl != std::string::npos) {
            if (nl > maxline) {
                status = 400;
                return false;
            }
            line = c.buf.substr(0, nl);
            c.buf.erase(0, nl + 2);
            return true;
        }
        if (c.buf.size() > maxline + 2) {
            status = 400;
            return false;
        }
        int f = HttpdConnFill(c, deadline);
        if (f == 1) continue;
        if (f == 0) {
            status = 408;
        } else {
            status = 400;
        }
        return false;
    }
}

static const char* HttpdReason(int status)
{
    switch (status) {
    case 100: return "Continue";
    case 200: return "OK";
    case 201: return "Created";
    case 202: return "Accepted";
    case 204: return "No Content";
    case 301: return "Moved Permanently";
    case 302: return "Found";
    case 303: return "See Other";
    case 304: return "Not Modified";
    case 307: return "Temporary Redirect";
    case 308: return "Permanent Redirect";
    case 400: return "Bad Request";
    case 401: return "Unauthorized";
    case 403: return "Forbidden";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    case 408: return "Request Timeout";
    case 411: return "Length Required";
    case 413: return "Payload Too Large";
    case 415: return "Unsupported Media Type";
    case 417: return "Expectation Failed";
    case 431: return "Request Header Fields Too Large";
    case 500: return "Internal Server Error";
    case 501: return "Not Implemented";
    case 502: return "Bad Gateway";
    case 503: return "Service Unavailable";
    case 505: return "HTTP Version Not Supported";
    default: return "Status";
    }
}

static std::string HttpdSizeStr(size_t n)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%lu", (unsigned long)n);
    return std::string(buf);
}

static bool HttpdSendResponse(HttpdFd fd, void* ssl, bool head, int status,
                              const std::vector<std::string>& headers,
                              const std::string& body, bool keepalive,
                              long long timeout_ms)
{
    std::string out = "HTTP/1.1 " + HttpDec(status) + " " + HttpdReason(status) + "\r\n";
    for (size_t i = 0; i < headers.size(); i++) {
        out += headers[i];
        out += "\r\n";
    }
    bool nobody = (status == 204 || status == 304
                   || (status >= 100 && status < 200));
    if (!nobody) {
        out += "Content-Length: " + HttpdSizeStr(body.size()) + "\r\n";
    }
    out += keepalive ? "Connection: keep-alive\r\n" : "Connection: close\r\n";
    out += "\r\n";
    if (!head && !nobody) {
        out += body;
    }
    return HttpdSendAll(fd, ssl, out, timeout_ms);
}

static void HttpdSendError(HttpdFd fd, void* ssl, bool head, int status, const std::string& msg,
                           long long timeout_ms,
                           const std::string& extra = std::string())
{
    std::vector<std::string> hs;
    hs.push_back("Content-Type: text/plain; charset=utf-8");
    if (!extra.empty()) {
        hs.push_back(extra);
    }
    HttpdSendResponse(fd, ssl, head, status, hs, msg + "\n", false, timeout_ms);
}

static void HttpdLogAccess(const HttpdConfig& cfg, const std::string& remote,
                           const std::string& method, const std::string& target,
                           const std::string& version, int status, size_t bytes,
                           long long ms)
{
    if (cfg.access_log.empty()) {
        return;
    }
    time_t now = time(NULL);
    struct tm tmv;
#ifdef __MINGW32__
    localtime_s(&tmv, &now);
#else
    localtime_r(&now, &tmv);
#endif
    char ts[80];
#ifdef __MINGW32__
    strftime(ts, sizeof(ts), "%d/%b/%Y:%H:%M:%S", &tmv);
    TIME_ZONE_INFORMATION tzi;
    DWORD tzid = GetTimeZoneInformation(&tzi);
    LONG bias = tzi.Bias;
    if (tzid == TIME_ZONE_ID_DAYLIGHT) {
        bias += tzi.DaylightBias;
    } else if (tzid == TIME_ZONE_ID_STANDARD) {
        bias += tzi.StandardBias;
    }
    int off = -(int)bias;
    char tzbuf[16];
    if (off >= 0) {
        snprintf(tzbuf, sizeof(tzbuf), "+%02d%02d", off / 60, off % 60);
    } else {
        snprintf(tzbuf, sizeof(tzbuf), "-%02d%02d", (-off) / 60, (-off) % 60);
    }
    size_t tslen = strlen(ts);
    snprintf(ts + tslen, sizeof(ts) - tslen, " %s", tzbuf);
#else
    strftime(ts, sizeof(ts), "%d/%b/%Y:%H:%M:%S %z", &tmv);
#endif
    char line[2048];
    const char* m = method.empty() ? "-" : method.c_str();
    const char* t = target.empty() ? "-" : target.c_str();
    const char* v = version.empty() ? "-" : version.c_str();
    int n = snprintf(line, sizeof(line), "%s - - [%s] \"%s %s %s\" %d %lu %lldms\n",
                     remote.c_str(), ts, m, t, v, status, (unsigned long)bytes, ms);
    if (n <= 0) {
        return;
    }
    if ((size_t)n >= sizeof(line)) {
        n = (int)sizeof(line) - 1;
    }
#ifdef __MINGW32__
    FILE* lf = fopen(cfg.access_log.c_str(), "ab");
    if (lf != NULL) {
        fwrite(line, 1, (size_t)n, lf);
        fclose(lf);
    }
#else
    int fd = open(cfg.access_log.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        return;
    }
    ssize_t wr = write(fd, line, (size_t)n);
    (void)wr;
    close(fd);
#endif
}

/* parses one "Name: value" header line; name is lowercased */
static bool HttpdParseHeaderLine(const std::string& line, std::string& lname,
                                 std::string& value)
{
    size_t colon = line.find(':');
    if (colon == std::string::npos || colon == 0) {
        return false;
    }
    std::string name = line.substr(0, colon);
    for (size_t i = 0; i < name.size(); i++) {
        if (!HttpIsTchar((unsigned char)name[i])) {
            return false;
        }
    }
    std::string val = HttpTrim(line.substr(colon + 1));
    for (size_t i = 0; i < val.size(); i++) {
        unsigned char c = (unsigned char)val[i];
        if (c == '\t') continue;
        if (c < 0x20 || c == 0x7f) {
            return false;
        }
    }
    lname = HttpLower(name);
    value = val;
    return true;
}

static bool HttpdHostValid(const std::string& host)
{
    if (host.empty() || host.size() > 1024) {
        return false;
    }
    size_t pos = 0;
    if (host[0] == '[') {
        size_t close = host.find(']');
        if (close == std::string::npos || close == 1) {
            return false;
        }
        for (size_t i = 1; i < close; i++) {
            char c = host[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')
                  || (c >= 'A' && c <= 'F') || c == ':' || c == '.')) {
                return false;
            }
        }
        pos = close + 1;
    } else {
        size_t colon = host.find(':');
        size_t end = (colon == std::string::npos) ? host.size() : colon;
        if (end == 0) {
            return false;
        }
        for (size_t i = 0; i < end; i++) {
            char c = host[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z')
                  || (c >= 'A' && c <= 'Z') || c == '-' || c == '.'
                  || c == '_')) {
                return false;
            }
        }
        if (colon != std::string::npos
            && host.find(':', colon + 1) != std::string::npos) {
            return false;
        }
        pos = end;
    }
    if (pos < host.size()) {
        if (host[pos] != ':') {
            return false;
        }
        std::string ps = host.substr(pos + 1);
        if (!HttpIsDigits(ps) || ps.size() > 5) {
            return false;
        }
        long long pn = strtoll(ps.c_str(), NULL, 10);
        if (pn < 1 || pn > 65535) {
            return false;
        }
    }
    return true;
}

static bool HttpdConnCloseToken(const std::string& value, bool& closeFlag, bool& keepFlag)
{
    size_t p = 0;
    while (p <= value.size()) {
        size_t e = value.find(',', p);
        std::string tok = HttpLower(HttpTrim((e == std::string::npos)
                                             ? value.substr(p)
                                             : value.substr(p, e - p)));
        if (tok == "close") {
            closeFlag = true;
        } else if (tok == "keep-alive") {
            keepFlag = true;
        }
        if (e == std::string::npos) break;
        p = e + 1;
    }
    return true;
}

static bool HttpdReadChunkedBody(HttpdConn& c, long long deadline,
                                 const HttpdConfig& cfg, std::string& body,
                                 int& status)
{
    body.clear();
    for (;;) {
        std::string line;
        if (!HttpdReadLine(c, deadline, 1024, line, status)) {
            return false;
        }
        size_t semi = line.find(';');
        std::string hex = HttpTrim((semi == std::string::npos)
                                   ? line : line.substr(0, semi));
        if (hex.empty() || hex.size() > 16) {
            status = 400;
            return false;
        }
        for (size_t i = 0; i < hex.size(); i++) {
            char ch = hex[i];
            if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f')
                  || (ch >= 'A' && ch <= 'F'))) {
                status = 400;
                return false;
            }
        }
        errno = 0;
        unsigned long long sz = strtoull(hex.c_str(), NULL, 16);
        if (errno == ERANGE) {
            status = 413;
            return false;
        }
        if (sz == 0) {
            size_t tbytes = 0;
            int tcount = 0;
            for (;;) {
                std::string tl;
                if (!HttpdReadLine(c, deadline, HTTPD_MAX_HEADER_LINE, tl, status)) {
                    return false;
                }
                if (tl.empty()) {
                    break;
                }
                tcount++;
                tbytes += tl.size() + 2;
                if (tcount > (int)cfg.max_headers
                    || tbytes > cfg.max_header_bytes) {
                    status = 431;
                    return false;
                }
            }
            return true;
        }
        if (sz > (unsigned long long)cfg.max_body
            || body.size() > cfg.max_body - (size_t)sz) {
            status = 413;
            return false;
        }
        size_t need = (size_t)sz + 2;
        while (c.buf.size() < need) {
            int f = HttpdConnFill(c, deadline);
            if (f == 1) continue;
            if (f == 0) {
                status = 408;
            } else {
                status = 400;
            }
            return false;
        }
        if (c.buf[(size_t)sz] != '\r' || c.buf[(size_t)sz + 1] != '\n') {
            status = 400;
            return false;
        }
        body.append(c.buf, 0, (size_t)sz);
        c.buf.erase(0, need);
    }
}

/* returns 0: request parsed, 1: connection closed / idle, else reject status */
static int HttpdReadRequest(HttpdConn& c, HttpdRequest& req, const HttpdConfig& cfg)
{
    long long deadline = HttpNowMs() + cfg.io_timeout_ms;
    size_t hdrEnd = std::string::npos;
    while ((hdrEnd = c.buf.find("\r\n\r\n")) == std::string::npos) {
        if (c.buf.size() > cfg.max_header_bytes) {
            return 431;
        }
        int f = HttpdConnFill(c, deadline);
        if (f == 1) {
            continue;
        }
        if (f == -2) {
            if (c.buf.empty()) {
                return 1;
            }
            return 400;
        }
        if (f == 0) {
            if (c.buf.empty()) {
                return 1;
            }
            return 408;
        }
        return 400;
    }
    if (hdrEnd > cfg.max_header_bytes) {
        return 431;
    }

    std::string head = c.buf.substr(0, hdrEnd);
    c.buf.erase(0, hdrEnd + 4);

    std::vector<std::string> lines;
    size_t p = 0;
    while (p <= head.size()) {
        size_t e = head.find("\r\n", p);
        if (e == std::string::npos) {
            lines.push_back(head.substr(p));
            break;
        }
        lines.push_back(head.substr(p, e - p));
        p = e + 2;
    }
    if (lines.empty() || lines[0].empty()) {
        return 400;
    }

    const std::string& rl = lines[0];
    size_t s1 = rl.find(' ');
    if (s1 == std::string::npos) {
        return 400;
    }
    size_t s2 = rl.find(' ', s1 + 1);
    if (s2 == std::string::npos) {
        return 400;
    }
    if (rl.find(' ', s2 + 1) != std::string::npos) {
        return 400;
    }
    req.method = rl.substr(0, s1);
    req.target = rl.substr(s1 + 1, s2 - s1 - 1);
    req.version = rl.substr(s2 + 1);

    if (req.method.empty() || req.method.size() > 32) {
        return 400;
    }
    for (size_t i = 0; i < req.method.size(); i++) {
        if (!HttpIsTchar((unsigned char)req.method[i])) {
            return 400;
        }
    }
    if (req.target.empty() || req.target.size() > HTTPD_MAX_TARGET) {
        return 400;
    }
    if (req.target[0] != '/'
        && !(req.method == "OPTIONS" && req.target == "*")) {
        return 400;
    }
    for (size_t i = 0; i < req.target.size(); i++) {
        unsigned char ch = (unsigned char)req.target[i];
        if (ch <= 0x20 || ch == 0x7f) {
            return 400;
        }
    }
    if (req.version != "HTTP/1.1" && req.version != "HTTP/1.0") {
        return 505;
    }
    if (!HttpMethodAllowed(req.method)) {
        return 405;
    }

    req.headers.clear();
    for (size_t i = 1; i < lines.size(); i++) {
        const std::string& ln = lines[i];
        if (ln.empty()) {
            continue;
        }
        if (ln[0] == ' ' || ln[0] == '\t') {
            return 400;
        }
        std::string name, value;
        if (!HttpdParseHeaderLine(ln, name, value)) {
            return 400;
        }
        if (req.headers.size() >= cfg.max_headers) {
            return 431;
        }
        req.headers.push_back(std::make_pair(name, value));
    }

    int hostCount = 0;
    std::string hostValue;
    for (size_t i = 0; i < req.headers.size(); i++) {
        if (req.headers[i].first == "host") {
            hostCount++;
            hostValue = req.headers[i].second;
        }
    }
    if (hostCount > 1) {
        return 400;
    }
    if (hostCount == 1 && !HttpdHostValid(hostValue)) {
        return 400;
    }
    if (req.version == "HTTP/1.1" && hostCount == 0) {
        return 400;
    }

    bool hasCL = false;
    long long cl = 0;
    bool hasTE = false;
    bool chunked = false;
    bool expectContinue = false;
    bool connClose = false;
    bool connKeep = false;
    for (size_t i = 0; i < req.headers.size(); i++) {
        const std::string& name = req.headers[i].first;
        const std::string& value = req.headers[i].second;
        if (name == "transfer-encoding") {
            if (hasTE) {
                return 400;
            }
            hasTE = true;
            if (HttpLower(HttpTrim(value)) != "chunked") {
                return 501;
            }
            chunked = true;
        }
        if (name == "content-length") {
            if (!HttpIsDigits(value) || value.size() > 9) {
                return 400;
            }
            long long v = strtoll(value.c_str(), NULL, 10);
            if (hasCL && v != cl) {
                return 400;
            }
            cl = v;
            hasCL = true;
        }
        if (name == "expect") {
            if (HttpLower(HttpTrim(value)) == "100-continue") {
                expectContinue = true;
            } else {
                return 417;
            }
        }
        if (name == "connection") {
            HttpdConnCloseToken(value, connClose, connKeep);
        }
    }
    if (hasCL && hasTE) {
        return 400;
    }
    if (hasCL && cl > (long long)cfg.max_body) {
        return 413;
    }
    if (expectContinue && req.version == "HTTP/1.1" && (cl > 0 || chunked)) {
        if (!HttpdSendAll(c.fd, c.ssl, "HTTP/1.1 100 Continue\r\n\r\n", cfg.io_timeout_ms)) {
            return 400;
        }
    }

    req.body.clear();
    if (chunked) {
        int cstatus = 400;
        if (!HttpdReadChunkedBody(c, deadline, cfg, req.body, cstatus)) {
            return cstatus;
        }
    } else if (hasCL && cl > 0) {
        while ((long long)c.buf.size() < cl) {
            int f = HttpdConnFill(c, deadline);
            if (f == 1) continue;
            if (f == 0) {
                return 408;
            }
            return 400;
        }
        req.body = c.buf.substr(0, (size_t)cl);
        c.buf.erase(0, (size_t)cl);
    }
    if (req.body.find('\0') != std::string::npos) {
        return 400;
    }

    size_t q = req.target.find('?');
    if (q == std::string::npos) {
        req.path = req.target;
        req.query = "";
    } else {
        req.path = req.target.substr(0, q);
        req.query = req.target.substr(q + 1);
    }
    req.keepalive = (req.version == "HTTP/1.1") ? !connClose : connKeep;
    return 0;
}

static Node* HttpdMakeRequestNode(const HttpdRequest& req)
{
    Node* hlist = Nil;
    for (int i = (int)req.headers.size() - 1; i >= 0; i--) {
        Node* pair = MkList(mka(req.headers[i].first.c_str()),
                            mka(req.headers[i].second.c_str()));
        hlist = Cons(pair, hlist);
    }

    Node* obj = Nil;
    obj = Append(obj, MkList(MkList(mka("method"), mka(req.method.c_str()))));
    obj = Append(obj, MkList(MkList(mka("target"), mka(req.target.c_str()))));
    obj = Append(obj, MkList(MkList(mka("path"), mka(req.path.c_str()))));
    obj = Append(obj, MkList(MkList(mka("query"), mka(req.query.c_str()))));
    obj = Append(obj, MkList(MkList(mka("version"), mka(req.version.c_str()))));
    obj = Append(obj, MkList(MkList(mka("headers"), hlist)));
    obj = Append(obj, MkList(MkList(mka("body"), mka(req.body.c_str()))));
    obj = Append(obj, MkList(MkList(mka("remote"), mka(req.remote.c_str()))));
    return obj;
}

/* calls <handler REQUEST RESPONSE>; returns true and sets respTerm on success */
static bool HttpdInvokeHandler(Context* cx, List* module, const std::string& handler,
                               Node* reqTerm, Node*& respTerm)
{
    Node* reqVar = (Node*)new Undef();
    ((Undef*)reqVar)->Set(reqTerm);
    Node* resVar = (Node*)new Undef();
    Node* call = MkPred(Cons(mka(handler.c_str()), MkList(reqVar, resVar)));

    Context* cx2 = new Context(module, cx->modulename);
    cx2->inherit = cx->inherit;
    cx2->ioin = cx->ioin;
    cx2->ioout = cx->ioout;
    cx2->tokenflag = cx->tokenflag;
    cxpush(cx2, call);
    cxpush(cx2, reqVar);
    cxpush(cx2, resVar);
    cxpush(cx2, module);

    jmp_buf savejb;
    memcpy(&savejb, &program_jb, sizeof(jmp_buf));
    if (setjmp(program_jb) != 0) {
        /* syserr inside the handler longjmps here: close the handler
           context and report a failure so the server keeps running. */
        memcpy(&program_jb, &savejb, sizeof(jmp_buf));
        delete cx2;
        return false;
    }
    int rn = Unify(cx2, call, module);
    memcpy(&program_jb, &savejb, sizeof(jmp_buf));
    cxpop(cx2);
    cxpop(cx2);
    cxpop(cx2);
    cxpop(cx2);
    delete cx2;

    if (rn != 1) {
        return false;
    }
    Node* v = resVar->Val();
    if (v == NULL || v->kind() == UNDEF) {
        return false;
    }
    respTerm = v;
    return true;
}

static bool HttpdCheckResponseHeader(const std::string& line, std::string& norm,
                                     std::string& err)
{
    if (line.size() > HTTPD_MAX_HEADER_LINE) {
        err = "response header is too long";
        return false;
    }
    for (size_t i = 0; i < line.size(); i++) {
        unsigned char c = (unsigned char)line[i];
        if (c == '\r' || c == '\n' || c == '\0') {
            err = "response header contains an invalid character";
            return false;
        }
    }
    size_t colon = line.find(':');
    if (colon == std::string::npos || colon == 0) {
        err = "response header must be a string 'Name: value'";
        return false;
    }
    std::string name = line.substr(0, colon);
    for (size_t i = 0; i < name.size(); i++) {
        if (!HttpIsTchar((unsigned char)name[i])) {
            err = "invalid response header name";
            return false;
        }
    }
    std::string lname = HttpLower(name);
    if (lname == "content-length" || lname == "transfer-encoding"
        || lname == "connection") {
        err = "response header '" + name + "' cannot be set by the handler";
        return false;
    }
    std::string value = HttpTrim(line.substr(colon + 1));
    for (size_t i = 0; i < value.size(); i++) {
        unsigned char c = (unsigned char)value[i];
        if (c == '\t') continue;
        if (c < 0x20 || c == 0x7f) {
            err = "response header value contains a control character";
            return false;
        }
    }
    norm = name + ": " + value;
    return true;
}

/* parses (STATUS HEADERS BODY) */
static bool HttpdParseResponse(Node* term, int& status,
                               std::vector<std::string>& headers,
                               std::string& body, std::string& err)
{
    Node* t = term->Val();
    if (t->kind() != LIST) {
        err = "response must be (STATUS HEADERS BODY)";
        return false;
    }
    Node* nstatus = t->Car()->Val();
    if (nstatus->kind() != ATOM) {
        err = "STATUS must be a number";
        return false;
    }
    long long st;
    if (!((Atom*)nstatus)->toInt(st) || st < 200 || st > 599) {
        err = "STATUS must be 200..599";
        return false;
    }
    Node* rest = t->Cdr();
    if (rest->kind() != LIST) {
        err = "response must be (STATUS HEADERS BODY)";
        return false;
    }
    Node* nhdrs = rest->Car()->Val();
    Node* rest2 = rest->Cdr();
    if (rest2->kind() != LIST) {
        err = "response must be (STATUS HEADERS BODY)";
        return false;
    }
    if (rest2->Cdr()->kind() == LIST) {
        err = "response must be (STATUS HEADERS BODY)";
        return false;
    }
    Node* nbody = rest2->Car()->Val();

    if (nhdrs != Nil && nhdrs->kind() != LIST) {
        err = "HEADERS must be a list of strings";
        return false;
    }
    headers.clear();
    if (nhdrs != Nil) {
        for (Node* n = nhdrs; n->kind() == LIST; n = n->Cdr()) {
            Node* e = n->Car()->Val();
            if (e->kind() != ATOM) {
                err = "HEADERS must be a list of strings";
                return false;
            }
            std::string line;
            ((Atom*)e)->toString(line);
            std::string norm;
            if (!HttpdCheckResponseHeader(line, norm, err)) {
                return false;
            }
            headers.push_back(norm);
        }
    }
    if (nbody->kind() != ATOM) {
        err = "BODY must be a string";
        return false;
    }
    std::string b;
    ((Atom*)nbody)->toString(b);
    if (b.find('\0') != std::string::npos) {
        err = "BODY contains a NUL byte";
        return false;
    }
    status = (int)st;
    body = b;
    return true;
}

static void HttpdSha1(const std::string& data, unsigned char out[20])
{
    unsigned int h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu,
                         0x10325476u, 0xC3D2E1F0u};
    std::vector<unsigned char> msg(data.begin(), data.end());
    unsigned long long bitlen = (unsigned long long)data.size() * 8;
    msg.push_back(0x80);
    while ((msg.size() % 64) != 56) {
        msg.push_back(0);
    }
    for (int i = 7; i >= 0; i--) {
        msg.push_back((unsigned char)(bitlen >> (i * 8)));
    }
    for (size_t off = 0; off < msg.size(); off += 64) {
        unsigned int w[80];
        for (int i = 0; i < 16; i++) {
            w[i] = ((unsigned int)msg[off + i * 4] << 24)
                 | ((unsigned int)msg[off + i * 4 + 1] << 16)
                 | ((unsigned int)msg[off + i * 4 + 2] << 8)
                 | (unsigned int)msg[off + i * 4 + 3];
        }
        for (int i = 16; i < 80; i++) {
            unsigned int x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
            w[i] = (x << 1) | (x >> 31);
        }
        unsigned int a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            unsigned int f, k;
            if (i < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999u;
            } else if (i < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1u;
            } else if (i < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDCu;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6u;
            }
            unsigned int temp = ((a << 5) | (a >> 27)) + f + e + k + w[i];
            e = d;
            d = c;
            c = (b << 30) | (b >> 2);
            b = a;
            a = temp;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    for (int i = 0; i < 5; i++) {
        out[i * 4] = (unsigned char)(h[i] >> 24);
        out[i * 4 + 1] = (unsigned char)(h[i] >> 16);
        out[i * 4 + 2] = (unsigned char)(h[i] >> 8);
        out[i * 4 + 3] = (unsigned char)h[i];
    }
}

static std::string HttpdBase64(const unsigned char* p, size_t n)
{
    static const char tb[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    for (size_t i = 0; i < n; i += 3) {
        unsigned int v = (unsigned int)p[i] << 16;
        if (i + 1 < n) v |= (unsigned int)p[i + 1] << 8;
        if (i + 2 < n) v |= (unsigned int)p[i + 2];
        out += tb[(v >> 18) & 63];
        out += tb[(v >> 12) & 63];
        out += (i + 1 < n) ? tb[(v >> 6) & 63] : '=';
        out += (i + 2 < n) ? tb[v & 63] : '=';
    }
    return out;
}

static bool HttpdHeaderFind(const HttpdRequest& req, const std::string& name,
                            std::string& value)
{
    for (size_t i = 0; i < req.headers.size(); i++) {
        if (req.headers[i].first == name) {
            value = req.headers[i].second;
            return true;
        }
    }
    return false;
}

static bool HttpdStreamStart(int status, const std::vector<std::string>& headers,
                             std::string& err)
{
    if (GActive == NULL || GActive->conn == NULL) {
        err = "not inside an httpd handler";
        return false;
    }
    if (GActive->streaming) {
        err = "response was already started";
        return false;
    }
    if (status == 204 || status == 304 || (status >= 100 && status < 200)) {
        err = "cannot stream this status";
        return false;
    }
    if (GActive->req != NULL && GActive->req->method == "HEAD") {
        err = "cannot stream a HEAD response";
        return false;
    }
    std::string out = "HTTP/1.1 " + HttpDec(status) + " " + HttpdReason(status) + "\r\n";
    for (size_t i = 0; i < headers.size(); i++) {
        out += headers[i];
        out += "\r\n";
    }
    out += "Transfer-Encoding: chunked\r\n";
    out += GActive->keep ? "Connection: keep-alive\r\n" : "Connection: close\r\n";
    out += "\r\n";
    if (!HttpdSendAll(GActive->conn->fd, GActive->conn->ssl, out,
                      GActive->cfg->io_timeout_ms)) {
        GActive->failed = true;
        err = "write failed";
        return false;
    }
    GActive->streaming = true;
    GActive->stream_status = status;
    return true;
}

static bool HttpdStreamSend(const std::string& data, std::string& err)
{
    if (GActive == NULL || !GActive->streaming || GActive->ws
        || GActive->conn == NULL) {
        err = "streaming is not active";
        return false;
    }
    if (GActive->ended) {
        err = "stream was already ended";
        return false;
    }
    if (GActive->failed) {
        err = "connection is closed";
        return false;
    }
    if (data.empty()) {
        return true;
    }
    char szbuf[32];
    snprintf(szbuf, sizeof(szbuf), "%zx", data.size());
    std::string chunk = std::string(szbuf) + "\r\n" + data + "\r\n";
    if (!HttpdSendAll(GActive->conn->fd, GActive->conn->ssl, chunk,
                      GActive->cfg->io_timeout_ms)) {
        GActive->failed = true;
        err = "write failed";
        return false;
    }
    GActive->stream_bytes += data.size();
    return true;
}

static bool HttpdStreamEnd(std::string& err)
{
    if (GActive == NULL || !GActive->streaming || GActive->ws
        || GActive->conn == NULL) {
        err = "streaming is not active";
        return false;
    }
    if (GActive->ended) {
        return true;
    }
    if (GActive->failed) {
        err = "connection is closed";
        return false;
    }
    if (!HttpdSendAll(GActive->conn->fd, GActive->conn->ssl, "0\r\n\r\n",
                      GActive->cfg->io_timeout_ms)) {
        GActive->failed = true;
        err = "write failed";
        return false;
    }
    GActive->ended = true;
    return true;
}

static bool HttpdWsSendFrame(int opcode, const std::string& payload, std::string& err)
{
    if (GActive == NULL || !GActive->ws || GActive->conn == NULL) {
        err = "not in a WebSocket session";
        return false;
    }
    std::string out;
    out += (char)(0x80 | (opcode & 0x0f));
    size_t n = payload.size();
    if (n < 126) {
        out += (char)n;
    } else if (n <= 65535) {
        out += (char)126;
        out += (char)((n >> 8) & 0xff);
        out += (char)(n & 0xff);
    } else {
        out += (char)127;
        for (int i = 7; i >= 0; i--) {
            out += (char)((n >> (i * 8)) & 0xff);
        }
    }
    out += payload;
    if (!HttpdSendAll(GActive->conn->fd, GActive->conn->ssl, out,
                      GActive->cfg->io_timeout_ms)) {
        GActive->failed = true;
        err = "write failed";
        return false;
    }
    GActive->stream_bytes += payload.size();
    return true;
}

static bool HttpdWsAccept(std::string& err)
{
    if (GActive == NULL || GActive->conn == NULL || GActive->req == NULL) {
        err = "not inside an httpd handler";
        return false;
    }
    if (GActive->streaming) {
        err = "response was already started";
        return false;
    }
    const HttpdRequest& req = *GActive->req;
    std::string key, upg, ver;
    if (req.method != "GET" || req.version != "HTTP/1.1") {
        err = "WebSocket requires GET and HTTP/1.1";
        return false;
    }
    if (!HttpdHeaderFind(req, "upgrade", upg)
        || HttpLower(HttpTrim(upg)) != "websocket") {
        err = "missing Upgrade: websocket";
        return false;
    }
    if (!HttpdHeaderFind(req, "sec-websocket-key", key)
        || key.empty() || key.size() > 128) {
        err = "missing or invalid Sec-WebSocket-Key";
        return false;
    }
    if (!HttpdHeaderFind(req, "sec-websocket-version", ver)
        || HttpTrim(ver) != "13") {
        err = "Sec-WebSocket-Version 13 is required";
        return false;
    }
    std::string src = key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    unsigned char digest[20];
    HttpdSha1(src, digest);
    std::string accept = HttpdBase64(digest, 20);
    std::string out = "HTTP/1.1 101 Switching Protocols\r\n"
                      "Upgrade: websocket\r\n"
                      "Connection: Upgrade\r\n"
                      "Sec-WebSocket-Accept: " + accept + "\r\n\r\n";
    if (!HttpdSendAll(GActive->conn->fd, GActive->conn->ssl, out,
                      GActive->cfg->io_timeout_ms)) {
        GActive->failed = true;
        err = "write failed";
        return false;
    }
    GActive->streaming = true;
    GActive->ws = true;
    GActive->stream_status = 101;
    GActive->keep = false;
    return true;
}

static bool HttpdWsReadExact(HttpdConn& c, long long deadline, size_t n,
                             std::string& out)
{
    while (c.buf.size() < n) {
        int f = HttpdConnFill(c, deadline);
        if (f != 1) {
            return false;
        }
    }
    out.assign(c.buf, 0, n);
    c.buf.erase(0, n);
    return true;
}

static bool HttpdWsRecv(std::string& out, std::string& err)
{
    if (GActive == NULL || !GActive->ws || GActive->conn == NULL) {
        err = "not in a WebSocket session";
        return false;
    }
    HttpdConn& c = *GActive->conn;
    std::string assembled;
    bool fragmented = false;
    for (;;) {
        long long deadline = HttpNowMs() + GActive->cfg->io_timeout_ms;
        std::string h2;
        if (!HttpdWsReadExact(c, deadline, 2, h2)) {
            err = "connection closed or timeout";
            return false;
        }
        unsigned char b0 = (unsigned char)h2[0];
        unsigned char b1 = (unsigned char)h2[1];
        if (b0 & 0x70) {
            err = "reserved bits set";
            return false;
        }
        int fin = (b0 & 0x80) != 0;
        int opcode = b0 & 0x0f;
        if (!(b1 & 0x80)) {
            err = "unmasked client frame";
            return false;
        }
        unsigned long long len = b1 & 0x7f;
        if (len == 126) {
            std::string ex;
            if (!HttpdWsReadExact(c, deadline, 2, ex)) {
                err = "connection closed";
                return false;
            }
            len = ((unsigned long long)(unsigned char)ex[0] << 8)
                | (unsigned long long)(unsigned char)ex[1];
        } else if (len == 127) {
            std::string ex;
            if (!HttpdWsReadExact(c, deadline, 8, ex)) {
                err = "connection closed";
                return false;
            }
            len = 0;
            for (int i = 0; i < 8; i++) {
                len = (len << 8) | (unsigned char)ex[i];
            }
        }
        if (len > 16ULL * 1024ULL * 1024ULL) {
            err = "frame too large";
            return false;
        }
        std::string mask, payload;
        if (!HttpdWsReadExact(c, deadline, 4, mask)
            || !HttpdWsReadExact(c, deadline, (size_t)len, payload)) {
            err = "connection closed";
            return false;
        }
        for (size_t i = 0; i < payload.size(); i++) {
            payload[i] = (char)((unsigned char)payload[i]
                                ^ (unsigned char)mask[i % 4]);
        }
        if (opcode == 8) {
            std::string e2;
            HttpdWsSendFrame(8, payload.substr(0, 2), e2);
            err = "connection closed by client";
            return false;
        }
        if (opcode == 9) {
            std::string e2;
            if (!HttpdWsSendFrame(10, payload, e2)) {
                err = e2;
                return false;
            }
            continue;
        }
        if (opcode == 10) {
            continue;
        }
        if (opcode == 2) {
            err = "binary frames are not supported";
            return false;
        }
        if (opcode == 1) {
            if (fragmented) {
                err = "protocol error";
                return false;
            }
            if (fin) {
                if (payload.find('\0') != std::string::npos) {
                    err = "text contains a NUL byte";
                    return false;
                }
                out = payload;
                return true;
            }
            fragmented = true;
            assembled = payload;
            continue;
        }
        if (opcode == 0) {
            if (!fragmented) {
                err = "unexpected continuation frame";
                return false;
            }
            assembled += payload;
            if (assembled.size() > 16ULL * 1024ULL * 1024ULL) {
                err = "message too large";
                return false;
            }
            if (fin) {
                if (assembled.find('\0') != std::string::npos) {
                    err = "text contains a NUL byte";
                    return false;
                }
                out = assembled;
                return true;
            }
            continue;
        }
        err = "unsupported opcode";
        return false;
    }
}

static bool HttpdRespIsAtom(Node* respTerm, const char* name)
{
    if (respTerm == NULL) {
        return false;
    }
    Node* v = respTerm->Val();
    if (v == NULL || v->kind() != ATOM) {
        return false;
    }
    std::string s;
    ((Atom*)v)->toString(s);
    return s == name;
}

/* returns the number of requests served (0 for an empty connection) */
static long long HttpdServeConnection(Context* cx, List* module, HttpdFd fd, void* ssl,
                                      const std::string& handler, const std::string& remote,
                                      const HttpdConfig& cfg, long long remaining)
{
    HttpdConn conn(fd, ssl);
    long long count = 0;
    for (;;) {
        long long t0 = HttpNowMs();
        HttpdRequest req;
        int rr = HttpdReadRequest(conn, req, cfg);
        if (rr == 1) {
            break;
        }
        if (rr != 0) {
            std::string extra;
            if (rr == 405) {
                extra = "Allow: GET, POST, PUT, PATCH, DELETE, HEAD, OPTIONS";
            }
            std::string reason = HttpdReason(rr);
            HttpdSendError(fd, ssl, false, rr, reason, cfg.io_timeout_ms, extra);
            HttpdLogAccess(cfg, remote, "", "", "", rr, reason.size() + 1,
                           HttpNowMs() - t0);
            return count + 1;
        }
        req.remote = remote;

        bool head = (req.method == "HEAD");
        bool keep = req.keepalive;
        if (remaining >= 0 && count + 1 >= remaining) {
            keep = false;
        }
        if (HttpdStopping()) {
            keep = false;
        }

        HttpdActiveConn active;
        active.conn = &conn;
        active.cfg = &cfg;
        active.req = &req;
        active.keep = keep;
        HttpdActiveConn* prevActive = GActive;
        GActive = &active;

        Node* reqTerm = HttpdMakeRequestNode(req);
        Node* respTerm = NULL;
        bool hok = HttpdInvokeHandler(cx, module, handler, reqTerm, respTerm);
        GActive = prevActive;

        if (active.streaming) {
            if (active.ws) {
                HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                               101, 0, HttpNowMs() - t0);
                return count + 1;
            }
            if (!hok || !HttpdRespIsAtom(respTerm, "streamed")) {
                HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                               active.stream_status, active.stream_bytes,
                               HttpNowMs() - t0);
                return count + 1;
            }
            if (!active.ended && !active.failed) {
                HttpdSendAll(fd, ssl, "0\r\n\r\n", cfg.io_timeout_ms);
            }
            HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                           active.stream_status, active.stream_bytes,
                           HttpNowMs() - t0);
            count++;
            if (!keep || active.failed) {
                break;
            }
            continue;
        }

        if (!hok) {
            fprintf(stderr, "httpd: handler '%s' failed for %s %s\n",
                    handler.c_str(), req.method.c_str(), req.path.c_str());
            HttpdSendError(fd, ssl, head, 500, "Internal Server Error",
                           cfg.io_timeout_ms);
            HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                           500, 22, HttpNowMs() - t0);
            return count + 1;
        }

        int status = 0;
        std::vector<std::string> rheaders;
        std::string body;
        std::string perr;
        if (!HttpdParseResponse(respTerm, status, rheaders, body, perr)) {
            fprintf(stderr, "httpd: invalid response from handler '%s': %s\n",
                    handler.c_str(), perr.c_str());
            HttpdSendError(fd, ssl, head, 500, "Internal Server Error",
                           cfg.io_timeout_ms);
            HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                           500, 22, HttpNowMs() - t0);
            return count + 1;
        }
        bool sent = HttpdSendResponse(fd, ssl, head, status, rheaders, body, keep,
                                      cfg.io_timeout_ms);
        size_t logsent = (head || status == 204 || status == 304
                          || (status >= 100 && status < 200)) ? 0 : body.size();
        HttpdLogAccess(cfg, remote, req.method, req.target, req.version,
                       status, logsent, HttpNowMs() - t0);
        count++;
        if (!sent || !keep) {
            break;
        }
    }
    return count;
}

static bool HttpdParseSize(const std::string& s, long long& val)
{
    if (s.empty() || s.size() > 18) {
        return false;
    }
    long long v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
        v = v * 10 + (s[i] - '0');
    }
    val = v;
    return true;
}

} /* namespace */

static void HttpdWorkerLoop(HttpdFd lfd, Context* cx, List* module, const std::string& handler,
                            const HttpdConfig& cfg, long long maxreq)
{
    while (!HttpdStopping()) {
        if (maxreq > 0 && GShared != NULL && GShared->served >= maxreq) {
            if (GShared != NULL) {
                GShared->stop = 1;
            }
            break;
        }
        int pr = HttpdPollIn(lfd, 200);
        if (pr < 0) {
            if (HttpdInterrupted()) {
                continue;
            }
            break;
        }
        if (pr == 0) {
            continue;
        }
        for (;;) {
            if (HttpdStopping()) {
                break;
            }
            struct sockaddr_storage peer;
            socklen_t plen = sizeof(peer);
            HttpdFd cfd = accept(lfd, (struct sockaddr*)&peer, &plen);
            if (cfd == HTTPD_INVALID_FD) {
                if (HttpdInterrupted()) {
                    continue;
                }
                if (HttpdWouldBlock()) {
                    break;
                }
                break;
            }
            HttpdSetNonblock(cfd);
            char ip[INET6_ADDRSTRLEN];
            ip[0] = '\0';
            if (peer.ss_family == AF_INET) {
                inet_ntop(AF_INET, (void*)&((struct sockaddr_in*)&peer)->sin_addr,
                          ip, sizeof(ip));
            } else if (peer.ss_family == AF_INET6) {
                inet_ntop(AF_INET6, (void*)&((struct sockaddr_in6*)&peer)->sin6_addr,
                          ip, sizeof(ip));
            }
            if (ip[0] == '\0') {
                snprintf(ip, sizeof(ip), "%s", "unknown");
            }

            long long remaining = -1;
            if (maxreq > 0) {
                long long nowserved = (GShared != NULL) ? GShared->served : 0;
                remaining = maxreq - nowserved;
                if (remaining <= 0) {
                    if (GShared != NULL) {
                        GShared->stop = 1;
                    }
                    HttpdCloseFd(cfd);
                    break;
                }
            }

            void* ssl = NULL;
            if (cfg.tls_ctx != NULL) {
                ssl = GTls.SSL_new(cfg.tls_ctx);
                if (ssl == NULL) {
                    HttpdCloseFd(cfd);
                    continue;
                }
                std::string terr;
                if (!HttpdTlsAccept(ssl, cfd, cfg.io_timeout_ms, terr)) {
                    fprintf(stderr, "httpd: TLS handshake from %s failed: %s\n",
                            ip, terr.c_str());
                    GTls.SSL_free(ssl);
                    HttpdCloseFd(cfd);
                    continue;
                }
            }
            long long got = HttpdServeConnection(cx, module, cfd, ssl, handler,
                                                 std::string(ip), cfg, remaining);
            if (ssl != NULL) {
                GTls.SSL_shutdown(ssl);
                GTls.SSL_free(ssl);
            }
            HttpdCloseFd(cfd);
            if (GShared != NULL) {
                __sync_add_and_fetch((long long*)&GShared->served, got);
            }
            if (maxreq > 0 && GShared != NULL && GShared->served >= maxreq) {
                GShared->stop = 1;
                break;
            }
        }
    }
}

int DoHttpd(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    int nargs = ListLength(g);
    if (nargs != 3 && nargs != 4) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }

    int rn;
    Node* nport = g->Car()->Val();
    if ((rn = FuncArg(cx, nport, goalscar, module)) <= 0) {
        syserr("httpd: failed in the evaluation of PORT.\n");
        return 0;
    }
    if (nport->kind() != ATOM) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }
    long long port;
    if (!((Atom*)nport)->toInt(port) || port < 1 || port > 65535) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }

    g = g->Cdr();
    Node* nmax = g->Car()->Val();
    if ((rn = FuncArg(cx, nmax, goalscar, module)) <= 0) {
        syserr("httpd: failed in the evaluation of MAX-REQUESTS.\n");
        return 0;
    }
    if (nmax->kind() != ATOM) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }
    long long maxreq;
    if (!((Atom*)nmax)->toInt(maxreq) || maxreq < 0) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }

    g = g->Cdr();
    Node* nhandler = g->Car()->Val();
    if ((rn = FuncArg(cx, nhandler, goalscar, module)) <= 0) {
        syserr("httpd: failed in the evaluation of HANDLER.\n");
        return 0;
    }
    if (nhandler->kind() != ATOM) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }
    std::string handler;
    ((Atom*)nhandler)->toString(handler);
    if (handler.empty()) {
        syserr("usage : <httpd PORT MAX-REQUESTS HANDLER [OPTIONS]>\n");
        return 0;
    }

    HttpdConfig cfg;
    if (nargs == 4) {
        g = g->Cdr();
        Node* nopts = g->Car()->Val();
        if ((rn = FuncArg(cx, nopts, goalscar, module)) <= 0) {
            syserr("httpd: failed in the evaluation of OPTIONS.\n");
            return 0;
        }
        if (nopts != Nil && nopts->kind() != LIST) {
            syserr("httpd: OPTIONS must be a list of (key value) pairs\n");
            return 0;
        }
        for (Node* n = nopts; n->kind() == LIST; n = n->Cdr()) {
            Node* pair = n->Car()->Val();
            if (pair->kind() != LIST) {
                syserr("httpd: OPTIONS must be a list of (key value) pairs\n");
                return 0;
            }
            Node* nk = pair->Car()->Val();
            Node* prest = pair->Cdr();
            if (prest->kind() != LIST || prest->Cdr()->kind() == LIST) {
                syserr("httpd: OPTIONS must be a list of (key value) pairs\n");
                return 0;
            }
            Node* nv = prest->Car()->Val();
            if (nk->kind() != ATOM || nv->kind() != ATOM) {
                syserr("httpd: OPTIONS keys and values must be atoms\n");
                return 0;
            }
            std::string key, val;
            ((Atom*)nk)->toString(key);
            ((Atom*)nv)->toString(val);
            long long num = 0;
            if (key == "bind") {
                cfg.bind_addr = val;
            } else if (key == "backlog") {
                if (!HttpdParseSize(val, num) || num < 1 || num > 4096) {
                    syserr("httpd: invalid backlog '%s'\n", val.c_str());
                    return 0;
                }
                cfg.backlog = (int)num;
            } else if (key == "max-headers") {
                if (!HttpdParseSize(val, num) || num < 1 || num > 10000) {
                    syserr("httpd: invalid max-headers '%s'\n", val.c_str());
                    return 0;
                }
                cfg.max_headers = (size_t)num;
            } else if (key == "max-header-bytes") {
                if (!HttpdParseSize(val, num) || num < 256 || num > 64 * 1024 * 1024) {
                    syserr("httpd: invalid max-header-bytes '%s'\n", val.c_str());
                    return 0;
                }
                cfg.max_header_bytes = (size_t)num;
            } else if (key == "max-body") {
                if (!HttpdParseSize(val, num) || num < 1 || num > 1024LL * 1024LL * 1024LL) {
                    syserr("httpd: invalid max-body '%s'\n", val.c_str());
                    return 0;
                }
                cfg.max_body = (size_t)num;
            } else if (key == "timeout") {
                if (!HttpdParseSize(val, num) || num < 1 || num > 3600) {
                    syserr("httpd: invalid timeout '%s'\n", val.c_str());
                    return 0;
                }
                cfg.io_timeout_ms = num * 1000;
            } else if (key == "workers") {
                if (!HttpdParseSize(val, num) || num < 1 || num > 64) {
                    syserr("httpd: invalid workers '%s'\n", val.c_str());
                    return 0;
                }
                cfg.workers = (int)num;
            } else if (key == "access-log") {
                cfg.access_log = val;
            } else if (key == "tls-cert") {
                cfg.tls_cert = val;
            } else if (key == "tls-key") {
                cfg.tls_key = val;
            } else {
                syserr("httpd: unknown option '%s'\n", key.c_str());
                return 0;
            }
        }
    }

#ifdef __MINGW32__
    if (cfg.workers > 1) {
        syserr("httpd: workers > 1 is not supported on Windows\n");
        return 0;
    }
#endif
    if (cfg.tls_cert.empty() != cfg.tls_key.empty()) {
        syserr("httpd: tls-cert and tls-key must be specified together\n");
        return 0;
    }
    if (!cfg.tls_cert.empty()) {
        if (!HttpdTlsLoad()) {
            syserr("httpd: TLS is not available (libssl not found)\n");
            return 0;
        }
        void* method = GTls.TLS_server_method();
        cfg.tls_ctx = GTls.SSL_CTX_new(method);
        if (cfg.tls_ctx == NULL) {
            syserr("httpd: TLS context creation failed: %s\n", HttpdTlsError().c_str());
            return 0;
        }
        if (GTls.SSL_CTX_use_certificate_file(cfg.tls_ctx, cfg.tls_cert.c_str(), 1) != 1) {
            syserr("httpd: cannot load TLS certificate '%s': %s\n",
                   cfg.tls_cert.c_str(), HttpdTlsError().c_str());
            GTls.SSL_CTX_free(cfg.tls_ctx);
            cfg.tls_ctx = NULL;
            return 0;
        }
        if (GTls.SSL_CTX_use_PrivateKey_file(cfg.tls_ctx, cfg.tls_key.c_str(), 1) != 1) {
            syserr("httpd: cannot load TLS private key '%s': %s\n",
                   cfg.tls_key.c_str(), HttpdTlsError().c_str());
            GTls.SSL_CTX_free(cfg.tls_ctx);
            cfg.tls_ctx = NULL;
            return 0;
        }
        if (GTls.SSL_CTX_check_private_key(cfg.tls_ctx) != 1) {
            syserr("httpd: TLS private key does not match the certificate: %s\n",
                   HttpdTlsError().c_str());
            GTls.SSL_CTX_free(cfg.tls_ctx);
            cfg.tls_ctx = NULL;
            return 0;
        }
    }

    struct in_addr a4;
    struct in6_addr a6;
    bool is_v4 = inet_pton(AF_INET, cfg.bind_addr.c_str(), &a4) == 1;
    bool is_v6 = false;
    if (!is_v4) {
        is_v6 = inet_pton(AF_INET6, cfg.bind_addr.c_str(), &a6) == 1;
    }
    if (!is_v4 && !is_v6) {
        syserr("httpd: invalid bind address '%s'\n", cfg.bind_addr.c_str());
        if (cfg.tls_ctx != NULL) {
            GTls.SSL_CTX_free(cfg.tls_ctx);
        }
        return 0;
    }

    int family = is_v4 ? AF_INET : AF_INET6;
#ifdef __MINGW32__
    WSADATA wsadata;
    if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
        fprintf(stderr, "httpd: WSAStartup failed\n");
        if (cfg.tls_ctx != NULL) {
            GTls.SSL_CTX_free(cfg.tls_ctx);
        }
        return -1;
    }
#endif
    HttpdFd lfd = socket(family, SOCK_STREAM, 0);
    if (lfd == HTTPD_INVALID_FD) {
        fprintf(stderr, "httpd: socket failed (port %lld)\n", port);
        if (cfg.tls_ctx != NULL) {
            GTls.SSL_CTX_free(cfg.tls_ctx);
        }
#ifdef __MINGW32__
        WSACleanup();
#endif
        return -1;
    }
    int one = 1;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, (int)sizeof(one));

    if (is_v4) {
        struct sockaddr_in sa;
        memset(&sa, 0, sizeof(sa));
        sa.sin_family = AF_INET;
        sa.sin_addr = a4;
        sa.sin_port = htons((unsigned short)port);
        if (bind(lfd, (struct sockaddr*)&sa, sizeof(sa)) < 0) {
            fprintf(stderr, "httpd: bind to %s:%lld failed: %s\n",
                    cfg.bind_addr.c_str(), port, strerror(errno));
            HttpdCloseFd(lfd);
            if (cfg.tls_ctx != NULL) {
                GTls.SSL_CTX_free(cfg.tls_ctx);
            }
#ifdef __MINGW32__
            WSACleanup();
#endif
            return -1;
        }
    } else {
        struct sockaddr_in6 sa6;
        memset(&sa6, 0, sizeof(sa6));
        sa6.sin6_family = AF_INET6;
        sa6.sin6_addr = a6;
        sa6.sin6_port = htons((unsigned short)port);
        if (bind(lfd, (struct sockaddr*)&sa6, sizeof(sa6)) < 0) {
            fprintf(stderr, "httpd: bind to %s:%lld failed: %s\n",
                    cfg.bind_addr.c_str(), port, strerror(errno));
            HttpdCloseFd(lfd);
            if (cfg.tls_ctx != NULL) {
                GTls.SSL_CTX_free(cfg.tls_ctx);
            }
#ifdef __MINGW32__
            WSACleanup();
#endif
            return -1;
        }
    }
    if (listen(lfd, cfg.backlog) < 0) {
        fprintf(stderr, "httpd: listen on port %lld failed: %s\n",
                port, strerror(errno));
        HttpdCloseFd(lfd);
        if (cfg.tls_ctx != NULL) {
            GTls.SSL_CTX_free(cfg.tls_ctx);
        }
#ifdef __MINGW32__
        WSACleanup();
#endif
        return -1;
    }
    HttpdSetNonblock(lfd);

#ifdef __MINGW32__
    static HttpdShared win_shared;
    HttpdShared* sh = &win_shared;
#else
    HttpdShared* sh = (HttpdShared*)mmap(NULL, sizeof(HttpdShared),
                                         PROT_READ | PROT_WRITE,
                                         MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (sh == MAP_FAILED) {
        fprintf(stderr, "httpd: mmap failed: %s\n", strerror(errno));
        HttpdCloseFd(lfd);
        if (cfg.tls_ctx != NULL) {
            GTls.SSL_CTX_free(cfg.tls_ctx);
        }
        return -1;
    }
#endif
    sh->stop = 0;
    sh->served = 0;
    GShared = sh;

#ifdef __MINGW32__
    void (*old_int)(int) = SIG_DFL;
    void (*old_term)(int) = SIG_DFL;
#ifdef SIGBREAK
    void (*old_break)(int) = SIG_DFL;
#endif
    HttpdStopFlag = 0;
    old_int = signal(SIGINT, HttpdHandleSignal);
    old_term = signal(SIGTERM, HttpdHandleSignal);
#ifdef SIGBREAK
    old_break = signal(SIGBREAK, HttpdHandleSignal);
#endif
    HttpdWorkerLoop(lfd, cx, module, handler, cfg, maxreq);
    HttpdCloseFd(lfd);
    signal(SIGINT, old_int);
    signal(SIGTERM, old_term);
#ifdef SIGBREAK
    signal(SIGBREAK, old_break);
#endif
    if (cfg.tls_ctx != NULL) {
        GTls.SSL_CTX_free(cfg.tls_ctx);
    }
    GShared = NULL;
    WSACleanup();
    return 1;
#else
    struct sigaction sa_old, sa_new;
    bool sig_saved = false;
    if (sigaction(SIGPIPE, NULL, &sa_old) == 0) {
        sa_new = sa_old;
        sa_new.sa_handler = SIG_IGN;
        sigemptyset(&sa_new.sa_mask);
        sa_new.sa_flags = 0;
        if (sigaction(SIGPIPE, &sa_new, NULL) == 0) {
            sig_saved = true;
        }
    }

    struct sigaction sa_oldint, sa_newint;
    bool int_saved = false;
    HttpdStopFlag = 0;
    if (sigaction(SIGINT, NULL, &sa_oldint) == 0) {
        sa_newint = sa_oldint;
        sa_newint.sa_handler = HttpdHandleSignal;
        sigemptyset(&sa_newint.sa_mask);
        sa_newint.sa_flags = 0;
        if (sigaction(SIGINT, &sa_newint, NULL) == 0) {
            int_saved = true;
        }
    }
    struct sigaction sa_oldterm, sa_newterm;
    bool term_saved = false;
    if (sigaction(SIGTERM, NULL, &sa_oldterm) == 0) {
        sa_newterm = sa_oldterm;
        sa_newterm.sa_handler = HttpdHandleSignal;
        sigemptyset(&sa_newterm.sa_mask);
        sa_newterm.sa_flags = 0;
        if (sigaction(SIGTERM, &sa_newterm, NULL) == 0) {
            term_saved = true;
        }
    }

    int result = 1;
    if (cfg.workers > 1) {
        int made = 0;
        for (int i = 0; i < cfg.workers; i++) {
            pid_t pid = fork();
            if (pid == 0) {
                HttpdWorkerLoop(lfd, cx, module, handler, cfg, maxreq);
                HttpdCloseFd(lfd);
                _exit(0);
            }
            if (pid < 0) {
                fprintf(stderr, "httpd: fork failed: %s\n", strerror(errno));
                GShared->stop = 1;
                result = -1;
                break;
            }
            made++;
        }
        if (made == 0 && result == 1) {
            result = -1;
        }
        for (;;) {
            int st = 0;
            pid_t w = waitpid(-1, &st, 0);
            if (w > 0) {
                continue;
            }
            if (w < 0 && errno == EINTR) {
                continue;
            }
            break;
        }
    } else {
        HttpdWorkerLoop(lfd, cx, module, handler, cfg, maxreq);
    }
    HttpdCloseFd(lfd);
    if (sig_saved) {
        sigaction(SIGPIPE, &sa_old, NULL);
    }
    if (int_saved) {
        sigaction(SIGINT, &sa_oldint, NULL);
    }
    if (term_saved) {
        sigaction(SIGTERM, &sa_oldterm, NULL);
    }
    if (cfg.tls_ctx != NULL) {
        GTls.SSL_CTX_free(cfg.tls_ctx);
    }
    munmap(sh, sizeof(HttpdShared));
    GShared = NULL;
    return result;
#endif
}

int DoHttpStream(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 2) {
        syserr("usage : <httpstream STATUS HEADERS>\n");
        return 0;
    }
    int rn;
    Node* nstatus = g->Car()->Val();
    if ((rn = FuncArg(cx, nstatus, goalscar, module)) <= 0) {
        syserr("httpstream: failed in the evaluation of STATUS.\n");
        return 0;
    }
    if (nstatus->kind() != ATOM) {
        syserr("usage : <httpstream STATUS HEADERS>\n");
        return 0;
    }
    long long st;
    if (!((Atom*)nstatus)->toInt(st) || st < 200 || st > 599) {
        syserr("usage : <httpstream STATUS HEADERS>\n");
        return 0;
    }
    Node* nhdrs = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nhdrs, goalscar, module)) <= 0) {
        syserr("httpstream: failed in the evaluation of HEADERS.\n");
        return 0;
    }
    if (nhdrs != Nil && nhdrs->kind() != LIST) {
        syserr("usage : <httpstream STATUS HEADERS>\n");
        return 0;
    }
    std::vector<std::string> hs;
    for (Node* n = nhdrs; n->kind() == LIST; n = n->Cdr()) {
        Node* e = n->Car()->Val();
        if (e->kind() != ATOM) {
            syserr("usage : <httpstream STATUS HEADERS>\n");
            return 0;
        }
        std::string line, norm, err;
        ((Atom*)e)->toString(line);
        if (!HttpdCheckResponseHeader(line, norm, err)) {
            fprintf(stderr, "httpstream: %s\n", err.c_str());
            return -1;
        }
        hs.push_back(norm);
    }
    std::string err;
    if (!HttpdStreamStart((int)st, hs, err)) {
        fprintf(stderr, "httpstream: %s\n", err.c_str());
        return -1;
    }
    return 1;
}

int DoHttpStreamSend(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 1) {
        syserr("usage : <httpstreamsend STRING>\n");
        return 0;
    }
    int rn;
    Node* nstr = g->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("httpstreamsend: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM) {
        syserr("usage : <httpstreamsend STRING>\n");
        return 0;
    }
    std::string data;
    ((Atom*)nstr)->toString(data);
    std::string err;
    if (!HttpdStreamSend(data, err)) {
        fprintf(stderr, "httpstreamsend: %s\n", err.c_str());
        return -1;
    }
    return 1;
}

int DoHttpStreamEnd(Context* cx, Node* goalscar, List* module)
{
    (void)cx;
    (void)module;
    if (goalscar->Cdr()->Val() != Nil) {
        syserr("usage : <httpstreamend>\n");
        return 0;
    }
    std::string err;
    if (!HttpdStreamEnd(err)) {
        fprintf(stderr, "httpstreamend: %s\n", err.c_str());
        return -1;
    }
    return 1;
}

int DoWsAccept(Context* cx, Node* goalscar, List* module)
{
    (void)cx;
    (void)module;
    if (goalscar->Cdr()->Val() != Nil) {
        syserr("usage : <wsaccept>\n");
        return 0;
    }
    std::string err;
    if (!HttpdWsAccept(err)) {
        fprintf(stderr, "wsaccept: %s\n", err.c_str());
        return -1;
    }
    return 1;
}

int DoWsSend(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 1) {
        syserr("usage : <wssend STRING>\n");
        return 0;
    }
    int rn;
    Node* nstr = g->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("wssend: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM) {
        syserr("usage : <wssend STRING>\n");
        return 0;
    }
    std::string data;
    ((Atom*)nstr)->toString(data);
    std::string err;
    if (!HttpdWsSendFrame(1, data, err)) {
        fprintf(stderr, "wssend: %s\n", err.c_str());
        return -1;
    }
    return 1;
}

int DoWsRecv(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 1) {
        syserr("usage : <wsrecv VAR>\n");
        return 0;
    }
    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("wsrecv: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <wsrecv VAR>\n");
        return 0;
    }
    std::string data, err;
    if (!HttpdWsRecv(data, err)) {
        fprintf(stderr, "wsrecv: %s\n", err.c_str());
        return -1;
    }
    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(mka(data.c_str()));
    PushStack(cx, Nil, Nil, env);
    return 1;
}
/* ------------------------------------------------------------------ */
/* Static files, cookies and HMAC-SHA256                               */
/* ------------------------------------------------------------------ */

namespace {

static void HttpSha256Block(const unsigned char* p, unsigned int h[8])
{
    static const unsigned int k[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
        0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
        0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
        0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
        0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
        0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
        0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
        0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
        0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
    };
    unsigned int w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = ((unsigned int)p[i * 4] << 24)
             | ((unsigned int)p[i * 4 + 1] << 16)
             | ((unsigned int)p[i * 4 + 2] << 8)
             | (unsigned int)p[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        unsigned int s0 = ((w[i - 15] >> 7) | (w[i - 15] << 25))
                        ^ ((w[i - 15] >> 18) | (w[i - 15] << 14))
                        ^ (w[i - 15] >> 3);
        unsigned int s1 = ((w[i - 2] >> 17) | (w[i - 2] << 15))
                        ^ ((w[i - 2] >> 19) | (w[i - 2] << 13))
                        ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    unsigned int a = h[0], b = h[1], c = h[2], d = h[3];
    unsigned int e = h[4], f = h[5], g = h[6], hh = h[7];
    for (int i = 0; i < 64; i++) {
        unsigned int S1 = ((e >> 6) | (e << 26)) ^ ((e >> 11) | (e << 21))
                        ^ ((e >> 25) | (e << 7));
        unsigned int ch = (e & f) ^ ((~e) & g);
        unsigned int t1 = hh + S1 + ch + k[i] + w[i];
        unsigned int S0 = ((a >> 2) | (a << 30)) ^ ((a >> 13) | (a << 19))
                        ^ ((a >> 22) | (a << 10));
        unsigned int maj = (a & b) ^ (a & c) ^ (b & c);
        unsigned int t2 = S0 + maj;
        hh = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d;
    h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
}

static void HttpSha256(const std::string& data, unsigned char out[32])
{
    unsigned int h[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
                         0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
    std::vector<unsigned char> msg(data.begin(), data.end());
    unsigned long long bitlen = (unsigned long long)data.size() * 8;
    msg.push_back(0x80);
    while ((msg.size() % 64) != 56) {
        msg.push_back(0);
    }
    for (int i = 7; i >= 0; i--) {
        msg.push_back((unsigned char)(bitlen >> (i * 8)));
    }
    for (size_t off = 0; off < msg.size(); off += 64) {
        HttpSha256Block(&msg[off], h);
    }
    for (int i = 0; i < 8; i++) {
        out[i * 4] = (unsigned char)(h[i] >> 24);
        out[i * 4 + 1] = (unsigned char)(h[i] >> 16);
        out[i * 4 + 2] = (unsigned char)(h[i] >> 8);
        out[i * 4 + 3] = (unsigned char)h[i];
    }
}

static std::string HttpHex(const unsigned char* p, size_t n)
{
    static const char hex[] = "0123456789abcdef";
    std::string out;
    for (size_t i = 0; i < n; i++) {
        out += hex[(p[i] >> 4) & 15];
        out += hex[p[i] & 15];
    }
    return out;
}

static std::string HttpHmacSha256(const std::string& key, const std::string& data)
{
    unsigned char k[32];
    std::string keyblock(64, '\0');
    if (key.size() > 64) {
        HttpSha256(key, k);
        memcpy(&keyblock[0], k, 32);
    } else {
        memcpy(&keyblock[0], key.data(), key.size());
    }
    std::string inner(64, '\0'), outer(64, '\0');
    for (int i = 0; i < 64; i++) {
        inner[i] = (char)((unsigned char)keyblock[i] ^ 0x36);
        outer[i] = (char)((unsigned char)keyblock[i] ^ 0x5c);
    }
    unsigned char ih[32], oh[32];
    HttpSha256(inner + data, ih);
    HttpSha256(outer + std::string((const char*)ih, 32), oh);
    return HttpHex(oh, 32);
}

static std::string WebTrim(const std::string& s)
{
    size_t b = 0, e = s.size();
    while (b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) {
        b++;
    }
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t'
                     || s[e - 1] == '\r' || s[e - 1] == '\n')) {
        e--;
    }
    return s.substr(b, e - b);
}

static bool HttpPercentDecode(const std::string& in, std::string& out)
{
    out.clear();
    for (size_t i = 0; i < in.size(); i++) {
        if (in[i] == '%' && i + 2 < in.size()) {
            char h1 = in[i + 1], h2 = in[i + 2];
            int v1 = (h1 >= '0' && h1 <= '9') ? h1 - '0'
                   : (h1 >= 'a' && h1 <= 'f') ? h1 - 'a' + 10
                   : (h1 >= 'A' && h1 <= 'F') ? h1 - 'A' + 10 : -1;
            int v2 = (h2 >= '0' && h2 <= '9') ? h2 - '0'
                   : (h2 >= 'a' && h2 <= 'f') ? h2 - 'a' + 10
                   : (h2 >= 'A' && h2 <= 'F') ? h2 - 'A' + 10 : -1;
            if (v1 >= 0 && v2 >= 0) {
                int v = v1 * 16 + v2;
                if (v == 0) {
                    return false;
                }
                out += (char)v;
                i += 2;
                continue;
            }
        }
        out += in[i];
    }
    return true;
}

static std::string HttpMimeType(const std::string& path)
{
    size_t slash = path.find_last_of('/');
    size_t dot = path.find_last_of('.');
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash)) {
        return "application/octet-stream";
    }
    std::string ext = path.substr(dot + 1);
    for (size_t i = 0; i < ext.size(); i++) {
        if (ext[i] >= 'A' && ext[i] <= 'Z') ext[i] = (char)(ext[i] + 32);
    }
    if (ext == "html" || ext == "htm") return "text/html; charset=utf-8";
    if (ext == "css") return "text/css; charset=utf-8";
    if (ext == "js") return "text/javascript; charset=utf-8";
    if (ext == "json") return "application/json";
    if (ext == "txt") return "text/plain; charset=utf-8";
    if (ext == "xml") return "application/xml";
    if (ext == "svg") return "image/svg+xml";
    if (ext == "png") return "image/png";
    if (ext == "jpg" || ext == "jpeg") return "image/jpeg";
    if (ext == "gif") return "image/gif";
    if (ext == "ico") return "image/x-icon";
    if (ext == "webp") return "image/webp";
    if (ext == "wasm") return "application/wasm";
    if (ext == "pdf") return "application/pdf";
    return "application/octet-stream";
}

static Node* HttpStaticResp(int status, const std::string& ctype, const std::string& body)
{
    Node* headers = Nil;
    if (!ctype.empty()) {
        headers = Cons(mka(("Content-Type: " + ctype).c_str()), headers);
        headers = Cons(mka("X-Content-Type-Options: nosniff"), headers);
    }
    return Cons(mka((long long)status), Cons(headers, Cons(mka(body.c_str()), Nil)));
}

} /* namespace */

#ifndef __MINGW32__
int DoStaticFile(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 3) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    Node* nroot = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nroot, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    Node* npath = g->Cdr()->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nroot->kind() != ATOM || npath->kind() != ATOM) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    std::string root, rawpath;
    ((Atom*)nroot)->toString(root);
    ((Atom*)npath)->toString(rawpath);

    Node* result = NULL;
    std::string dec;
    if (!HttpPercentDecode(rawpath, dec) || dec.find('\\') != std::string::npos) {
        result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
    }
    if (result == NULL) {
        std::vector<std::string> parts;
        bool bad = false;
        size_t p = 0;
        while (p <= dec.size()) {
            size_t e = dec.find('/', p);
            std::string comp = (e == std::string::npos) ? dec.substr(p)
                                                        : dec.substr(p, e - p);
            if (!comp.empty()) {
                if (comp == "." || comp == "..") {
                    bad = true;
                    break;
                }
                parts.push_back(comp);
            }
            if (e == std::string::npos) break;
            p = e + 1;
        }
        if (bad) {
            result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
        } else {
            std::string rel;
            for (size_t i = 0; i < parts.size(); i++) {
                if (!rel.empty()) rel += '/';
                rel += parts[i];
            }
            if (rel.empty()) rel = "index.html";
            char* rootreal = realpath(root.c_str(), NULL);
            if (rootreal == NULL) {
                result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
            } else {
                std::string rootstr = rootreal;
                free(rootreal);
                std::string full = rootstr + "/" + rel;
                char* canon = realpath(full.c_str(), NULL);
                if (canon == NULL) {
                    result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                } else {
                    std::string canonstr = canon;
                    free(canon);
                    bool inside = false;
                    if (rootstr == "/") {
                        inside = !canonstr.empty() && canonstr[0] == '/';
                    } else {
                        inside = canonstr.size() > rootstr.size()
                                 && canonstr.compare(0, rootstr.size(), rootstr) == 0
                                 && canonstr[rootstr.size()] == '/';
                    }
                    if (!inside) {
                        result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                    } else {
                        struct stat st;
                        if (stat(canonstr.c_str(), &st) != 0) {
                            result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                        } else if (S_ISDIR(st.st_mode)) {
                            canonstr += "/index.html";
                            struct stat st2;
                            if (stat(canonstr.c_str(), &st2) != 0 || !S_ISREG(st2.st_mode)) {
                                result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                            } else {
                                st = st2;
                            }
                        }
                        if (result == NULL && !S_ISREG(st.st_mode)) {
                            result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                        }
                        if (result == NULL && (unsigned long long)st.st_size > 16ULL * 1024ULL * 1024ULL) {
                            result = HttpStaticResp(413, "text/plain; charset=utf-8", "Payload Too Large");
                        }
                        if (result == NULL) {
                            FILE* fp = fopen(canonstr.c_str(), "rb");
                            if (fp == NULL) {
                                result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                            } else {
                                std::string body;
                                body.resize((size_t)st.st_size);
                                size_t got = 0;
                                if (st.st_size > 0) {
                                    got = fread(&body[0], 1, (size_t)st.st_size, fp);
                                }
                                bool err = ferror(fp) != 0;
                                fclose(fp);
                                if (err || got != (size_t)st.st_size) {
                                    result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                                } else if (body.find('\0') != std::string::npos) {
                                    result = HttpStaticResp(415, "text/plain; charset=utf-8",
                                                            "Unsupported Media Type (contains NUL)");
                                } else {
                                    result = HttpStaticResp(200, HttpMimeType(canonstr), body);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(result);
    PushStack(cx, Nil, Nil, env);
    return 1;
}

#else
static std::wstring HttpWinWidenRaw(const std::string& s, UINT cp)
{
    if (s.empty()) {
        return std::wstring();
    }
    int n = MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), NULL, 0);
    if (n <= 0) {
        return std::wstring();
    }
    std::wstring w(n, L'\0');
    MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

static std::wstring HttpWinWidenCode(const std::string& s)
{
    extern std::string code;
    UINT cp = (code == "UTF8") ? CP_UTF8 : CP_ACP;
    std::wstring w = HttpWinWidenRaw(s, cp);
    if (w.empty() && !s.empty()) {
        w = HttpWinWidenRaw(s, (cp == CP_UTF8) ? CP_ACP : CP_UTF8);
    }
    return w;
}

static std::string HttpWinNarrowUtf8(const std::wstring& w)
{
    if (w.empty()) {
        return "";
    }
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(),
                                NULL, 0, NULL, NULL);
    if (n <= 0) {
        return "";
    }
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n,
                        NULL, NULL);
    return s;
}

static std::wstring HttpWinFullPathW(const std::wstring& p)
{
    wchar_t buf[4096];
    DWORD n = GetFullPathNameW(p.c_str(),
        (DWORD)(sizeof(buf) / sizeof(buf[0])), buf, NULL);
    if (n == 0 || n >= sizeof(buf) / sizeof(buf[0])) {
        return std::wstring();
    }
    return std::wstring(buf, n);
}

static std::wstring HttpWinFinalPathW(const std::wstring& p, bool isdir)
{
    HANDLE h = CreateFileW(p.c_str(), 0,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
        OPEN_EXISTING, isdir ? FILE_FLAG_BACKUP_SEMANTICS : 0, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return std::wstring();
    }
    wchar_t buf[4096];
    DWORD n = GetFinalPathNameByHandleW(h, buf,
        (DWORD)(sizeof(buf) / sizeof(buf[0])), FILE_NAME_NORMALIZED);
    CloseHandle(h);
    if (n == 0 || n >= sizeof(buf) / sizeof(buf[0])) {
        return std::wstring();
    }
    std::wstring s(buf, n);
    if (s.compare(0, 4, L"\\\\?\\") == 0) {
        s = s.substr(4);
    }
    return s;
}

static bool HttpWinInsideW(const std::wstring& root, const std::wstring& path)
{
    if (root.empty() || path.size() <= root.size()) {
        return false;
    }
    if (_wcsnicmp(root.c_str(), path.c_str(), root.size()) != 0) {
        return false;
    }
    wchar_t c = path[root.size()];
    return c == L'\\' || c == L'/';
}

int DoStaticFile(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 3) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    Node* nroot = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nroot, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    Node* npath = g->Cdr()->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
        syserr("staticfile: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nroot->kind() != ATOM || npath->kind() != ATOM) {
        syserr("usage : <staticfile VAR ROOT PATH>\n");
        return 0;
    }
    std::string root, rawpath;
    ((Atom*)nroot)->toString(root);
    ((Atom*)npath)->toString(rawpath);

    Node* result = NULL;
    std::string dec;
    if (!HttpPercentDecode(rawpath, dec) || dec.find('\\') != std::string::npos) {
        result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
    }
    if (result == NULL) {
        std::vector<std::wstring> parts;
        bool bad = false;
        size_t p = 0;
        while (p <= dec.size()) {
            size_t e = dec.find('/', p);
            std::string comp = (e == std::string::npos) ? dec.substr(p)
                                                        : dec.substr(p, e - p);
            if (!comp.empty()) {
                if (comp == "." || comp == "..") {
                    bad = true;
                    break;
                }
                std::wstring wcomp = HttpWinWidenRaw(comp, CP_UTF8);
                if (wcomp.empty()) {
                    wcomp = HttpWinWidenRaw(comp, CP_ACP);
                }
                if (!wcomp.empty()) {
                    parts.push_back(wcomp);
                }
            }
            if (e == std::string::npos) break;
            p = e + 1;
        }
        if (bad) {
            result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
        } else {
            std::wstring rel;
            for (size_t i = 0; i < parts.size(); i++) {
                if (!rel.empty()) rel += L'\\';
                rel += parts[i];
            }
            if (rel.empty()) rel = L"index.html";
            std::wstring rootw = HttpWinWidenCode(root);
            std::wstring rootfull = HttpWinFullPathW(rootw);
            DWORD rootattr = rootfull.empty() ? INVALID_FILE_ATTRIBUTES
                                              : GetFileAttributesW(rootfull.c_str());
            if (rootfull.empty() || rootattr == INVALID_FILE_ATTRIBUTES
                || !(rootattr & FILE_ATTRIBUTE_DIRECTORY)) {
                result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
            } else {
                std::wstring rootfinal = HttpWinFinalPathW(rootfull, true);
                std::wstring full = rootfull + L"\\" + rel;
                DWORD attr = GetFileAttributesW(full.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES
                    && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
                    full += L"\\index.html";
                    attr = GetFileAttributesW(full.c_str());
                }
                if (attr == INVALID_FILE_ATTRIBUTES) {
                    result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                } else if (attr & FILE_ATTRIBUTE_DIRECTORY) {
                    result = HttpStaticResp(404, "text/plain; charset=utf-8", "Not Found");
                } else {
                    std::wstring canon = HttpWinFullPathW(full);
                    std::wstring finalpath = HttpWinFinalPathW(canon, false);
                    if (rootfinal.empty() || finalpath.empty()
                        || !HttpWinInsideW(rootfinal, finalpath)) {
                        result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                    } else {
                        HANDLE h = CreateFileW(finalpath.c_str(), GENERIC_READ,
                            FILE_SHARE_READ, NULL, OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL, NULL);
                        if (h == INVALID_HANDLE_VALUE) {
                            result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                        } else {
                            LARGE_INTEGER size;
                            if (!GetFileSizeEx(h, &size)) {
                                CloseHandle(h);
                                result = HttpStaticResp(403, "text/plain; charset=utf-8", "Forbidden");
                            } else if (size.QuadPart > 16LL * 1024LL * 1024LL) {
                                CloseHandle(h);
                                result = HttpStaticResp(413, "text/plain; charset=utf-8",
                                                        "Payload Too Large");
                            } else {
                                std::string body;
                                body.resize((size_t)size.QuadPart);
                                DWORD total = 0;
                                bool rerr = false;
                                while (total < (DWORD)body.size()) {
                                    DWORD got = 0;
                                    if (!ReadFile(h, &body[total],
                                                  (DWORD)body.size() - total,
                                                  &got, NULL) || got == 0) {
                                        rerr = true;
                                        break;
                                    }
                                    total += got;
                                }
                                CloseHandle(h);
                                if (rerr) {
                                    result = HttpStaticResp(403, "text/plain; charset=utf-8",
                                                            "Forbidden");
                                } else if (body.find('\0') != std::string::npos) {
                                    result = HttpStaticResp(415, "text/plain; charset=utf-8",
                                        "Unsupported Media Type (contains NUL)");
                                } else {
                                    std::string finalutf8 = HttpWinNarrowUtf8(finalpath);
                                    result = HttpStaticResp(200, HttpMimeType(finalutf8), body);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(result);
    PushStack(cx, Nil, Nil, env);
    return 1;
}

#endif

int DoCookieParse(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 2) {
        syserr("usage : <cookieparse VAR STRING>\n");
        return 0;
    }
    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("cookieparse: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <cookieparse VAR STRING>\n");
        return 0;
    }
    Node* nstr = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("cookieparse: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM) {
        syserr("usage : <cookieparse VAR STRING>\n");
        return 0;
    }
    std::string s;
    ((Atom*)nstr)->toString(s);
    Node* list = Nil;
    size_t p = 0;
    while (p <= s.size()) {
        size_t e = s.find(';', p);
        std::string part = (e == std::string::npos) ? s.substr(p) : s.substr(p, e - p);
        part = WebTrim(part);
        if (!part.empty()) {
            size_t eq = part.find('=');
            if (eq != std::string::npos) {
                std::string name = WebTrim(part.substr(0, eq));
                std::string val = WebTrim(part.substr(eq + 1));
                if (val.size() >= 2 && val[0] == '"' && val[val.size() - 1] == '"') {
                    val = val.substr(1, val.size() - 2);
                }
                if (!name.empty()) {
                    list = Append(list, MkList(MkList(mka(name.c_str()), mka(val.c_str()))));
                }
            }
        }
        if (e == std::string::npos) break;
        p = e + 1;
    }
    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(list);
    PushStack(cx, Nil, Nil, env);
    return 1;
}

int DoHmacSha256(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 3) {
        syserr("usage : <hmacsha256 VAR STRING KEY>\n");
        return 0;
    }
    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("hmacsha256: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <hmacsha256 VAR STRING KEY>\n");
        return 0;
    }
    Node* nstr = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("hmacsha256: failed in the evaluation of the argument.\n");
        return 0;
    }
    Node* nkey = g->Cdr()->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nkey, goalscar, module)) <= 0) {
        syserr("hmacsha256: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM || nkey->kind() != ATOM) {
        syserr("usage : <hmacsha256 VAR STRING KEY>\n");
        return 0;
    }
    std::string data, key;
    ((Atom*)nstr)->toString(data);
    ((Atom*)nkey)->toString(key);
    std::string hex = HttpHmacSha256(key, data);
    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(mka(hex.c_str()));
    PushStack(cx, Nil, Nil, env);
    return 1;
}

int DoUrlDecode(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 2) {
        syserr("usage : <urldecode VAR STRING>\n");
        return 0;
    }

    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("urldecode: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <urldecode VAR STRING>\n");
        return 0;
    }

    Node* nstr = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("urldecode: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM) {
        syserr("usage : <urldecode VAR STRING>\n");
        return 0;
    }
    std::string s;
    ((Atom*)nstr)->toString(s);

    std::string dec;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 2 < s.size()) {
            char h1 = s[i+1], h2 = s[i+2];
            int v1 = -1, v2 = -1;
            if (h1 >= '0' && h1 <= '9') v1 = h1 - '0';
            else if (h1 >= 'a' && h1 <= 'f') v1 = h1 - 'a' + 10;
            else if (h1 >= 'A' && h1 <= 'F') v1 = h1 - 'A' + 10;
            if (h2 >= '0' && h2 <= '9') v2 = h2 - '0';
            else if (h2 >= 'a' && h2 <= 'f') v2 = h2 - 'a' + 10;
            else if (h2 >= 'A' && h2 <= 'F') v2 = h2 - 'A' + 10;
            if (v1 >= 0 && v2 >= 0) {
                int c = v1 * 16 + v2;
                if (c == 0) {
                    fprintf(stderr, "urldecode: NUL byte is not supported\n");
                    return -1;
                }
                dec += (char)c;
                i += 2;
                continue;
            }
        }
        dec += s[i];
    }

    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(mka(dec.c_str()));
    PushStack(cx, Nil, Nil, env);
    return 1;
}

/* -------------------------------------------------------------- */
/* HTML escape and JSON encoder                                    */
/* -------------------------------------------------------------- */

int DoHtmlEscape(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 2) {
        syserr("usage : <htmlescape VAR STRING>\n");
        return 0;
    }

    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("htmlescape: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <htmlescape VAR STRING>\n");
        return 0;
    }

    Node* nstr = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
        syserr("htmlescape: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nstr->kind() != ATOM) {
        syserr("usage : <htmlescape VAR STRING>\n");
        return 0;
    }
    std::string s;
    ((Atom*)nstr)->toString(s);

    std::string out;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == 38) {
            out += "&amp;";
        } else if (c == 60) {
            out += "&lt;";
        } else if (c == 62) {
            out += "&gt;";
        } else if (c == 34) {
            out += "&quot;";
        } else if (c == 39) {
            out += "&#39;";
        } else {
            out += (char)c;
        }
    }

    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(mka(out.c_str()));
    PushStack(cx, Nil, Nil, env);
    return 1;
}

static bool JsonIsNumberLexeme(const std::string& s)
{
    size_t i = 0, n = s.size();
    if (i < n && s[i] == '-') {
        i++;
    }
    if (i >= n) {
        return false;
    }
    if (s[i] == '0') {
        i++;
        if (i < n && s[i] >= '0' && s[i] <= '9') {
            return false;
        }
    } else if (s[i] >= '1' && s[i] <= '9') {
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            i++;
        }
    } else {
        return false;
    }
    if (i < n && s[i] == '.') {
        i++;
        if (i >= n || s[i] < '0' || s[i] > '9') {
            return false;
        }
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            i++;
        }
    }
    if (i < n && (s[i] == 'e' || s[i] == 'E')) {
        i++;
        if (i < n && (s[i] == '+' || s[i] == '-')) {
            i++;
        }
        if (i >= n || s[i] < '0' || s[i] > '9') {
            return false;
        }
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            i++;
        }
    }
    return i == n;
}

static void JsonAppendEscaped(std::string& out, const std::string& s)
{
    out += '"';
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == 34) {
            out += "\\\"";
        } else if (c == 92) {
            out += "\\\\";
        } else if (c == 8) {
            out += "\\b";
        } else if (c == 12) {
            out += "\\f";
        } else if (c == 10) {
            out += "\\n";
        } else if (c == 13) {
            out += "\\r";
        } else if (c == 9) {
            out += "\\t";
        } else if (c < 0x20) {
            char buf[8];
            snprintf(buf, sizeof(buf), "\\u%04x", (unsigned int)c);
            out += buf;
        } else {
            out += (char)c;
        }
    }
    out += '"';
}

static bool JsonEncodeNode(Node* nd, std::string& out, int depth, std::string& err);

static bool JsonEncodeList(Node* nd, std::string& out, int depth, std::string& err)
{
    bool isObj = true;
    for (Node* n = nd; n->kind() == LIST; n = n->Cdr()) {
        Node* e = n->Car()->Val();
        if (e->kind() != LIST) {
            isObj = false;
            break;
        }
        Node* rest = e->Cdr();
        if (rest->kind() != LIST || rest->Cdr()->kind() == LIST) {
            isObj = false;
            break;
        }
        if (e->Car()->Val()->kind() != ATOM) {
            isObj = false;
            break;
        }
    }
    if (isObj) {
        out += '{';
        bool first = true;
        for (Node* n = nd; n->kind() == LIST; n = n->Cdr()) {
            Node* e = n->Car()->Val();
            std::string key;
            ((Atom*)e->Car()->Val())->toString(key);
            if (!first) {
                out += ',';
            }
            first = false;
            JsonAppendEscaped(out, key);
            out += ':';
            if (!JsonEncodeNode(e->Cdr()->Car(), out, depth + 1, err)) {
                return false;
            }
        }
        out += '}';
        return true;
    }
    Node* tail = nd;
    while (tail->kind() == LIST) {
        tail = tail->Cdr();
    }
    if (tail != Nil) {
        err = "improper list";
        return false;
    }
    out += '[';
    bool first = true;
    for (Node* n = nd; n->kind() == LIST; n = n->Cdr()) {
        if (!first) {
            out += ',';
        }
        first = false;
        if (!JsonEncodeNode(n->Car(), out, depth + 1, err)) {
            return false;
        }
    }
    out += ']';
    return true;
}

static bool JsonEncodeNode(Node* nd, std::string& out, int depth, std::string& err)
{
    if (depth > 256) {
        err = "nesting too deep";
        return false;
    }
    nd = nd->Val();
    if (nd == NULL) {
        err = "invalid value";
        return false;
    }
    if (nd == Nil) {
        out += "[]";
        return true;
    }
    if (nd->kind() == ATOM) {
        std::string s;
        ((Atom*)nd)->toString(s);
        if (s == "true" || s == "false" || s == "null") {
            out += s;
            return true;
        }
        if (JsonIsNumberLexeme(s)) {
            out += s;
            return true;
        }
        JsonAppendEscaped(out, s);
        return true;
    }
    if (nd->kind() == LIST) {
        return JsonEncodeList(nd, out, depth, err);
    }
    err = "cannot encode an unbound variable or predicate";
    return false;
}

int DoJsonEncode(Context* cx, Node* goalscar, List* module)
{
    Node* g = goalscar->Cdr()->Val();
    if (ListLength(g) != 2) {
        syserr("usage : <jsonencode VAR TERM>\n");
        return 0;
    }

    int rn;
    Node* nvar = g->Car()->Val();
    if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
        syserr("jsonencode: failed in the evaluation of the argument.\n");
        return 0;
    }
    if (nvar->kind() != UNDEF) {
        syserr("usage : <jsonencode VAR TERM>\n");
        return 0;
    }

    Node* nterm = g->Cdr()->Car()->Val();
    if ((rn = FuncArg(cx, nterm, goalscar, module)) <= 0) {
        syserr("jsonencode: failed in the evaluation of the argument.\n");
        return 0;
    }

    std::string out;
    std::string err;
    if (!JsonEncodeNode(nterm, out, 0, err)) {
        fprintf(stderr, "jsonencode: %s\n", err.c_str());
        return -1;
    }

    Node* env = Nil->Cons(Nil);
    SetEnv(env, nvar);
    ((Undef*)nvar)->Set(mka(out.c_str()));
    PushStack(cx, Nil, Nil, env);
    return 1;
}

int DoUrlEncode(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	if (ListLength(g) != 2) {
		syserr("usage : <urlencode VAR STRING>\n");
		return 0;
	}

	int rn;
	Node* nvar = g->Car()->Val();
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("urlencode: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (nvar->kind() != UNDEF) {
		syserr("usage : <urlencode VAR STRING>\n");
		return 0;
	}

	Node* nstr = g->Cdr()->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("urlencode: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (nstr->kind() != ATOM) {
		syserr("usage : <urlencode VAR STRING>\n");
		return 0;
	}
	std::string s;
	((Atom*)nstr)->toString(s);

	static const char* hex = "0123456789ABCDEF";
	std::string enc;
	for (size_t i = 0; i < s.size(); i++) {
		unsigned char c = (unsigned char)s[i];
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
		    || (c >= '0' && c <= '9')
		    || c == '-' || c == '_' || c == '.' || c == '~') {
			enc += (char)c;
		} else {
			enc += '%';
			enc += hex[c >> 4];
			enc += hex[c & 15];
		}
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(enc.c_str()));
	PushStack(cx, Nil, Nil, env);
	return 1;
}

/* -------------------------------------------------------------- */
/* JSON parser: <json VAR STRING> / <jsonpath VAR JSON PATH>       */
/* -------------------------------------------------------------- */

#define JSON_MAX_DEPTH 256

static void JsonUtf8Append(std::string& out, unsigned long cp)
{
	if (cp <= 0x7F) {
		out += (char)cp;
	} else if (cp <= 0x7FF) {
		out += (char)(0xC0 | (cp >> 6));
		out += (char)(0x80 | (cp & 0x3F));
	} else if (cp <= 0xFFFF) {
		out += (char)(0xE0 | (cp >> 12));
		out += (char)(0x80 | ((cp >> 6) & 0x3F));
		out += (char)(0x80 | (cp & 0x3F));
	} else if (cp <= 0x10FFFF) {
		out += (char)(0xF0 | (cp >> 18));
		out += (char)(0x80 | ((cp >> 12) & 0x3F));
		out += (char)(0x80 | ((cp >> 6) & 0x3F));
		out += (char)(0x80 | (cp & 0x3F));
	}
}

struct JsonCursor {
	const std::string& s;
	size_t pos;
	int depth;
	std::string err;

	JsonCursor(const std::string& src) : s(src), pos(0), depth(0) {}

	void skipws()
	{
		while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' ||
						s[pos] == '\n' || s[pos] == '\r')) {
			pos++;
		}
	}

	void fail(const char* msg)
	{
		if (err.empty()) {
			err = msg;
		}
	}

	bool hex4(unsigned long& out)
	{
		if (pos + 4 > s.size()) {
			fail("incomplete unicode escape");
			return false;
		}
		out = 0;
		for (int i = 0; i < 4; i++) {
			char c = s[pos++];
			out <<= 4;
			if (c >= '0' && c <= '9') {
				out |= (unsigned long)(c - '0');
			} else if (c >= 'a' && c <= 'f') {
				out |= (unsigned long)(c - 'a' + 10);
			} else if (c >= 'A' && c <= 'F') {
				out |= (unsigned long)(c - 'A' + 10);
			} else {
				fail("invalid unicode escape");
				return false;
			}
		}
		return true;
	}

	bool parseString(std::string& out)
	{
		// the opening '"' is already consumed
		while (pos < s.size()) {
			unsigned char c = (unsigned char)s[pos++];
			if (c == '"') {
				return true;
			}
			if (c < 0x20) {
				fail("control character in string");
				return false;
			}
			if (c != '\\') {
				out += (char)c;
				continue;
			}
			if (pos >= s.size()) {
				break;
			}
			char e = s[pos++];
			switch (e) {
			case '"': out += '"'; break;
			case '\\': out += '\\'; break;
			case '/': out += '/'; break;
			case 'b': out += '\b'; break;
			case 'f': out += '\f'; break;
			case 'n': out += '\n'; break;
			case 'r': out += '\r'; break;
			case 't': out += '\t'; break;
			case 'u': {
				unsigned long cp;
				if (!hex4(cp)) {
					return false;
				}
				if (cp >= 0xD800 && cp <= 0xDBFF) {
					if (pos + 1 < s.size() && s[pos] == '\\' && s[pos+1] == 'u') {
						size_t save = pos;
						pos += 2;
						unsigned long lo;
						if (!hex4(lo)) {
							return false;
						}
						if (lo >= 0xDC00 && lo <= 0xDFFF) {
							cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
						} else {
							pos = save;
							cp = 0xFFFD;
						}
					} else {
						cp = 0xFFFD;
					}
				} else if (cp >= 0xDC00 && cp <= 0xDFFF) {
					cp = 0xFFFD;
				}
				if (cp == 0) {
					fail("NUL character is not supported in a string");
					return false;
				}
				JsonUtf8Append(out, cp);
				break;
			}
			default:
				fail("invalid escape sequence in string");
				return false;
			}
		}
		fail("unterminated string");
		return false;
	}

	Node* parseNumber()
	{
		size_t start = pos;
		if (pos < s.size() && s[pos] == '-') {
			pos++;
		}
		if (pos >= s.size()) {
			fail("invalid number");
			return NULL;
		}
		if (s[pos] == '0') {
			pos++;
			if (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
				fail("leading zero in number");
				return NULL;
			}
		} else if (s[pos] >= '1' && s[pos] <= '9') {
			while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
				pos++;
			}
		} else {
			fail("invalid number");
			return NULL;
		}
		bool isint = true;
		if (pos < s.size() && s[pos] == '.') {
			isint = false;
			pos++;
			if (pos >= s.size() || s[pos] < '0' || s[pos] > '9') {
				fail("missing digits after decimal point");
				return NULL;
			}
			while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
				pos++;
			}
		}
		if (pos < s.size() && (s[pos] == 'e' || s[pos] == 'E')) {
			isint = false;
			pos++;
			if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
				pos++;
			}
			if (pos >= s.size() || s[pos] < '0' || s[pos] > '9') {
				fail("missing digits in exponent");
				return NULL;
			}
			while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
				pos++;
			}
		}
		std::string lex = s.substr(start, pos - start);
		if (isint) {
			errno = 0;
			char* ep = NULL;
			long long v = strtoll(lex.c_str(), &ep, 10);
			if (errno != ERANGE && ep != NULL && *ep == 0) {
				return mka(v);
			}
		}
		errno = 0;
		char* ep = NULL;
		long double d = strtold(lex.c_str(), &ep);
		if (errno != ERANGE && ep != NULL && *ep == 0) {
			return mka(d);
		}
		return mka(lex.c_str());
	}

	Node* parseArray()
	{
		if (depth >= JSON_MAX_DEPTH) {
			fail("nesting too deep");
			return NULL;
		}
		depth++;
		std::vector<Node*> vals;
		bool ok = true;
		skipws();
		if (pos < s.size() && s[pos] == ']') {
			pos++;
		} else {
			for (;;) {
				Node* v = parseValue();
				if (v == NULL) {
					ok = false;
					break;
				}
				vals.push_back(v);
				skipws();
				if (pos >= s.size()) {
					fail("unterminated array");
					ok = false;
					break;
				}
				if (s[pos] == ',') {
					pos++;
					continue;
				}
				if (s[pos] == ']') {
					pos++;
					break;
				}
				fail("expected ',' or ']' in array");
				ok = false;
				break;
			}
		}
		depth--;
		if (!ok) {
			return NULL;
		}
		Node* list = Nil;
		for (size_t i = vals.size(); i > 0; i--) {
			list = Cons(vals[i-1], list);
		}
		return list;
	}

	Node* parseObject()
	{
		if (depth >= JSON_MAX_DEPTH) {
			fail("nesting too deep");
			return NULL;
		}
		depth++;
		std::vector<Node*> pairs;
		bool ok = true;
		skipws();
		if (pos < s.size() && s[pos] == '}') {
			pos++;
		} else {
			for (;;) {
				skipws();
				if (pos >= s.size() || s[pos] != '"') {
					fail("expected string key in object");
					ok = false;
					break;
				}
				pos++;
				std::string key;
				if (!parseString(key)) {
					ok = false;
					break;
				}
				skipws();
				if (pos >= s.size() || s[pos] != ':') {
					fail("expected ':' after object key");
					ok = false;
					break;
				}
				pos++;
				Node* v = parseValue();
				if (v == NULL) {
					ok = false;
					break;
				}
				pairs.push_back(MkList(mka(key.c_str()), v));
				skipws();
				if (pos >= s.size()) {
					fail("unterminated object");
					ok = false;
					break;
				}
				if (s[pos] == ',') {
					pos++;
					continue;
				}
				if (s[pos] == '}') {
					pos++;
					break;
				}
				fail("expected ',' or '}' in object");
				ok = false;
				break;
			}
		}
		depth--;
		if (!ok) {
			return NULL;
		}
		Node* list = Nil;
		for (size_t i = pairs.size(); i > 0; i--) {
			list = Cons(pairs[i-1], list);
		}
		return list;
	}

	Node* parseValue()
	{
		skipws();
		if (pos >= s.size()) {
			fail("unexpected end of input");
			return NULL;
		}
		char c = s[pos];
		if (c == '{') {
			pos++;
			return parseObject();
		}
		if (c == '[') {
			pos++;
			return parseArray();
		}
		if (c == '"') {
			pos++;
			std::string out;
			if (!parseString(out)) {
				return NULL;
			}
			return mka(out.c_str());
		}
		if (c == 't' && s.compare(pos, 4, "true") == 0) {
			pos += 4;
			return mka("true");
		}
		if (c == 'f' && s.compare(pos, 5, "false") == 0) {
			pos += 5;
			return mka("false");
		}
		if (c == 'n' && s.compare(pos, 4, "null") == 0) {
			pos += 4;
			return mka("null");
		}
		if (c == '-' || (c >= '0' && c <= '9')) {
			return parseNumber();
		}
		fail("unexpected character");
		return NULL;
	}
};

static Node* JsonParse(const std::string& src, std::string& err, size_t& epos)
{
	JsonCursor jc(src);
	Node* v = jc.parseValue();
	if (v == NULL) {
		err = jc.err.empty() ? "parse error" : jc.err;
		epos = jc.pos;
		return NULL;
	}
	jc.skipws();
	if (jc.pos != src.size()) {
		err = "unexpected characters after JSON value";
		epos = jc.pos;
		return NULL;
	}
	return v;
}

int DoJson(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	if (ListLength(g) != 2) {
		syserr("usage : <json VAR STRING>\n");
		return 0;
	}

	int rn;
	Node* nvar = g->Car()->Val();
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("json: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (nvar->kind() != UNDEF) {
		syserr("usage : <json VAR STRING>\n");
		return 0;
	}

	Node* nstr = g->Cdr()->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("json: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (nstr->kind() != ATOM) {
		syserr("usage : <json VAR STRING>\n");
		return 0;
	}
	std::string src;
	((Atom*)nstr)->toString(src);

	std::string err;
	size_t epos = 0;
	Node* v = JsonParse(src, err, epos);
	if (v == NULL) {
		fprintf(stderr, "json: parse error at byte %lu: %s\n",
				(unsigned long)epos, err.c_str());
		return -1;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(v);
	PushStack(cx, Nil, Nil, env);
	return 1;
}

static int JsonIndexAtom(Node* step, long long& idx)
{
	if (step == NULL || step->kind() != ATOM) {
		return 0;
	}
	std::string s;
	((Atom*)step)->toString(s);
	if (s.empty()) {
		return 0;
	}
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] < '0' || s[i] > '9') {
			return 0;
		}
	}
	errno = 0;
	char* ep = NULL;
	long long v = strtoll(s.c_str(), &ep, 10);
	if (errno == ERANGE || ep == NULL || *ep != 0 || v < 0) {
		idx = 9223372036854775807LL;
	} else {
		idx = v;
	}
	return 1;
}

static Node* JsonObjectGet(Node* obj, Node* key)
{
	for (Node* n = obj; n->kind() == LIST; n = n->Cdr()) {
		Node* entry = n->Car()->Val();
		if (entry->kind() != LIST) {
			continue;
		}
		Node* k = entry->Car()->Val();
		if (k->kind() != ATOM) {
			continue;
		}
		if (k->Eq(key->Val())) {
			Node* rest = entry->Cdr();
			if (rest->kind() != LIST) {
				return NULL;
			}
			return rest->Car()->Val();
		}
	}
	return NULL;
}

static Node* JsonArrayGet(Node* arr, long long idx)
{
	Node* n = arr;
	for (long long i = 0; i < idx; i++) {
		if (n->kind() != LIST) {
			return NULL;
		}
		n = n->Cdr();
	}
	if (n->kind() != LIST) {
		return NULL;
	}
	return n->Car()->Val();
}

int DoJsonPath(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	if (ListLength(g) != 3) {
		syserr("usage : <jsonpath VAR JSON PATH>\n");
		return 0;
	}

	int rn;
	Node* nvar = g->Car()->Val();
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("jsonpath: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (nvar->kind() != UNDEF) {
		syserr("usage : <jsonpath VAR JSON PATH>\n");
		return 0;
	}

	Node* njson = g->Cdr()->Car()->Val();
	if ((rn = FuncArg(cx, njson, goalscar, module)) <= 0) {
		syserr("jsonpath: failed in the evaluation of the argument.\n");
		return 0;
	}

	Node* npath = g->Cdr()->Cdr()->Car()->Val();
	if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
		syserr("jsonpath: failed in the evaluation of the argument.\n");
		return 0;
	}
	if (npath->kind() == ATOM) {
		if (npath != Nil) {
			syserr("usage : <jsonpath VAR JSON PATH>\n");
			return 0;
		}
	} else if (npath->kind() != LIST) {
		syserr("usage : <jsonpath VAR JSON PATH>\n");
		return 0;
	}

	Node* cur = njson->Val();
	Node* p = npath;
	while (p->kind() == LIST) {
		Node* step = p->Car()->Val();
		if (step->kind() != ATOM) {
			syserr("usage : <jsonpath VAR JSON PATH>\n");
			return 0;
		}
		Node* next = NULL;
		if (cur->kind() == LIST) {
			long long idx;
			if (JsonIndexAtom(step, idx)) {
				next = JsonArrayGet(cur, idx);
			} else {
				next = JsonObjectGet(cur, step);
			}
		}
		if (next == NULL) {
			return -1;
		}
		cur = next->Val();
		p = p->Cdr();
	}
	if (p->kind() != ATOM) {
		syserr("usage : <jsonpath VAR JSON PATH>\n");
		return 0;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(cur);
	PushStack(cx, Nil, Nil, env);
	return 1;
}

int DoGetc(Context* cx, Node* goalscar, List* module)
{

	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <getc VAR> \n");
		return 0;
	}

	if (goalscar->Cdr()->Cdr() != Nil) {
		syserr("usage : <getc VAR> \n");
		return 0;
	}
	
	if (cx->ioin == stdin) {
		syserr("File is not opened");
		return 0;
	}

	Node* v = goalscar->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, v, goalscar, module)) <= 0) {
		syserr("getc: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (v->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		int c = fgetc(cx->ioin);

		if (c == EOF) {
			return -1;
		}

		char ca[2];
		ca[0] = c;
		ca[1] = 0;		
		SetEnv(env, v);
		((Undef*)v)->Set(mka(ca));
		PushStack(cx, Nil, Nil, env);
		
		return 1;
	} else if (v->kind() == ATOM) {
		int c = fgetc(cx->ioin);

		if (c == EOF) {
			return -1;
		}

		std::string s;
		((Atom*)v)->toString(s);
		
		return ((s.c_str())[0] == c);
	} else {
		syserr("usage : <getc VAR> \n");
		return 0;
	}
			
	syserr("usage : <getc VAR> \n");
	return 0;
}

int DoPutc(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <putc STRINGS>\n");
		return 0;
	}

	Node* g = goalscar->Cdr()->Val();

	int rn;

	if ((rn = FuncArg(cx, g, goalscar, module)) <= 0) {
		syserr("putc: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (g->kind() == LIST) {
		if (g->Car()->kind() == ATOM) {
			std::string s;
			((Atom*)g->Car())->toString(s);
			putc(s.c_str()[0], cx->ioout);
			return 1;
		}
	}
	syserr("usage : <putc STRINGS>\n");
	return 0;
				
}

#define MAXCLINE	4096

int GetLine(Context* cx, Node* goalscar, List* module)
{
	char*	cline;
	
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 1) {
		syserr("usage : <getline VAR [PRED]>\n");
		return 0;
	}
	Node* nvar = g->Car();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("getline: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("getline : the first argument is not a variable.");
		return 0;
	}

	Node* npred;
	if (ll >= 2) {
		npred = g->Cdr();
	}

#if HAVE_LIBREADLINE && !defined(__MINGW32__)
	if ((cx->ioin == stdin) && isatty(0)) {
		cline = readline(NULL);
		if (cline != 0) {
			add_history(cline);
		} else {
			cline = (char*)malloc(2);
			cline[0] = 0;
		}
	} else {
		cline = (char*)malloc(MAXCLINE);
		if (fgets(cline, MAXCLINE, cx->ioin) == NULL) {
			free(cline);
			return 0;
		}
		cline[MAXCLINE-1] = 0;
	}
#else
	cline = (char*)malloc(MAXCLINE);
	if (fgets(cline, MAXCLINE-1, cx->ioin) == NULL) {
		free(cline);
		return 0;
	}
	cline[MAXCLINE-1] = 0;
#endif /* __MINGW32__ */

	int n = strlen(cline);
	for (int i = n-1; i >= 0; i--) {
		int c = cline[i];
		if ((c == '\n') || (c == '\r')) {
			cline[i] = 0;
		} else {
			break;
		}
	}
	
	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(cline));

	PushStack(cx, Nil, Nil, env);

	if (ll >= 2) {
		static char tmpfilename[MAXPATHLEN];
		snprintf(tmpfilename, sizeof(tmpfilename), "%s/descXXXXXX", tmppath);
		FILE* fd = MksTemp(tmpfilename);
		if (fd == NULL) {
			free(cline);
			printf("tmpfile : cannot open tmp file \n");
			return 0;
		}
		
		int rn;
		Context* cx2 = new Context(cx->module, cx->modulename);
		cx2->inherit = cx->inherit;
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;

		cx2->ioin = fd;

		fprintf(cx2->ioin, "%s", cline);
		free(cline);

		rewind(cx2->ioin);

		cxpush(cx2, goalscar);
		cxpush(cx2, nvar);
		cxpush(cx2, npred);
		cxpush(cx2, env);
//PrintNode("getline npred ", npred);
		jmp_buf savejb;
		memcpy(&savejb, &program_jb, sizeof(jmp_buf));
		if (setjmp(program_jb) != 0) {
			memcpy(&program_jb, &savejb, sizeof(jmp_buf));
			FILE* tmpfd = cx2->ioin;
			PopContext(cx);
			fclose(tmpfd);
			unlink(tmpfilename);
			longjmp(program_jb, -1);
			return 0;
		}
		rn = Unify(cx2, npred, cx->module);
		memcpy(&program_jb, &savejb, sizeof(jmp_buf));
		if (rn > 0) {
			cx->Merge(cx2);

			fclose(cx2->ioin);
			cxpop(cx2);
			cxpop(cx2);
			cxpop(cx2);
			cxpop(cx2);
			delete cx2;
			cx2 = 0;

			PushStack(cx, Nil, Nil, env);

			unlink(tmpfilename);
//printf("getline trace 0 : %d \n", rn);
			return rn;
		} else {
			fclose(cx2->ioin);
			cxpop(cx2);
			cxpop(cx2);
			cxpop(cx2);
			cxpop(cx2);
			delete cx2;
			cx2 = 0;

			unlink(tmpfilename);
//printf("getline trace 1 : %d \n", rn);
			return rn;
		}

	}

	free(cline);
	return 1;
}

int SyntaxLine(Context* cx, Node* goalscar, List* module)
{
	std::string	sline;
	
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <syntax VAR PRED>\n");
		return 0;
	}
	Node* nval = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("syntax: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* npred;

	npred = g->Cdr();
	
	{
		static char tmpfilename[MAXPATHLEN];
		snprintf(tmpfilename, sizeof(tmpfilename), "%s/descXXXXXX", tmppath);
		FILE* fd = MksTemp(tmpfilename);
		if (fd == NULL) {
			syserr("tmpfile : cannot open tmp file \n");
			return 0;
		}
		
		int rn;
		Context* cx2 = new Context(cx->module, cx->modulename);
		cx2->inherit = cx->inherit;
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;

		cx2->ioin = fd;

//		fprintf(cx2->ioin, "%s", sline.c_str());
		nval->print(cx2->ioin);		

		rewind(cx2->ioin);

		cxpush(cx2, goalscar);
		cxpush(cx2, npred);
//PrintNode("syntax npred 1 ", npred);

		jmp_buf savejb;
		memcpy(&savejb, &program_jb, sizeof(jmp_buf));
		if (setjmp(program_jb) != 0) {
			memcpy(&program_jb, &savejb, sizeof(jmp_buf));
			FILE* tmpfd = cx2->ioin;
			PopContext(cx);
			fclose(tmpfd);
			unlink(tmpfilename);
			longjmp(program_jb, -1);
			return 0;
		}
		rn = Unify(cx2, npred, cx->module);
		memcpy(&program_jb, &savejb, sizeof(jmp_buf));
		if (rn > 0) {

//PrintNode("syntax npred 2 ", npred->Val());
			cx->Merge(cx2);

			fclose(cx2->ioin);
			cxpop(cx2);
			cxpop(cx2);
			delete cx2;
			cx2 = 0;

			unlink(tmpfilename);
//printf("syntax trace 0 : %d \n", rn);
			return rn;
		} else {
			fclose(cx2->ioin);
			cxpop(cx2);
			cxpop(cx2);
			delete cx2;
			cx2 = 0;

			unlink(tmpfilename);
//printf("syntax trace 1 : %d \n", rn);
			return rn;
		}

	}

	return 1;
}


int TmpFile(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <tmpfile VAR>\n");
		return 0;
	}
	Node* nvar = g->Car();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("tmpfile: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("tmpfile : the first argument is not a variable.");
		return 0;
	}

	static char tmpfilename[MAXPATHLEN];
	snprintf(tmpfilename, sizeof(tmpfilename), "%s/descXXXXXX", tmppath);
	FILE* fd = MksTemp(tmpfilename);
	if (fd == NULL) {
		printf("tmpfile : cannot open tmp file \n");
		return 0;
	}

	fclose(fd);
	
	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)tmpfilename));

	unlink(tmpfilename);

	return 1;
}

int Line(Context* cx, Node* goalscar, List* module)
{
	long long	LineNo = 1;
	long	TelSav;
	int	c;

	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <line VAR>\n");
		return 0;
	}
	Node* nvar = g->Car();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("line: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		// syserr("usage : <line VAR>\n");
		return 1;
	}


	TelSav = ftell(cx->ioin);
	rewind(cx->ioin);
	while(TelSav != ftell(cx->ioin)){
		c = fgetc(cx->ioin);
		if(c == '\n') {
			LineNo++;
		}
		if (c == EOF) break;
	}
	fseek(cx->ioin, TelSav, 0);

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(LineNo));

	return 1;

}

int GetlineEval()
{
	char*	cline;
	std::string scline;
	int 	i;
	
	for(;;) {
		int assertflg = 0;
		
#if HAVE_LIBREADLINE && !defined(__MINGW32__)
		cline = readline("? ");
		if (cline != 0) {
			add_history(cline);
		} else {
			return 0;
		}
#else
		printf("? ");
		cline = (char*)malloc(MAXCLINE);
		if (fgets(cline, MAXCLINE-1, stdin) == NULL) {
			free(cline);
			return 0;
		}
		cline[MAXCLINE-1] = 0;
#endif /* HAVE_LIBREADLINE && !defined(__MINGW32__) */

		for (i = 0; i < strlen(cline); i++) {
			int rc = 1;
			if (cline[i] == ' ') {
				continue;
			}
			char* spc = CharSpace();
			if (cline[i] == spc[0]) {
				int j;
				for (j = 1; j < strlen(spc); j++) {
					if ((i+j < strlen(cline)) &&
							(cline[i+j] != spc[j])) {
						break;
					}
				}
				if (j == strlen(spc)) {
					i = i+j;
					continue;
				}
				rc = 1;
			}
			if (rc) {
				break;
			}
		}
		if (cline[i] == '/') {
			assertflg = 1;
			cline[i] = ' ';
		}
				
		// save tmpline
		static char tmpfilename[MAXPATHLEN];
		snprintf(tmpfilename, sizeof(tmpfilename), "%s/descXXXXXX", tmppath);
		FILE* fd = MksTemp((char*)tmpfilename);
		if (fd == NULL) {
			printf("getline : cannot open tmp file \n");
			free(cline);
			return 0;
		}

#ifndef __MINGW32__
		if (tmpfilename[0] != 0) {
			unlink(tmpfilename);
		}
#endif
		extern FILE* RdFp;
		FILE* fdsave = RdFp;
		RdFp = fd;

		// if '<>' is none in cline, added it.
		std::string sline = cline;

		sline += " ;";

//printf("getlieneval %s \n", sline.c_str());

		std::string sline2 = "";

		for (i = 0; i < sline.length()-1; i++) {
			if (sline[i] == ' ') {
				continue;
			}
			if ((sline[i] == '<') || (sline[i] == ';')) {
				break;
			}
			if ((sline[i] == ':') && (sline[i+1] == ':')) {
				i++;
				char* spc = CharSpace();
				int nspc = strlen(spc);
				for ( ; i < sline.length(); i++) {
					if (isspace(sline[i])) {
						continue;
					}
					if (strncmp(&sline[i], spc, nspc) == 0) {
						i += nspc - 1;
						continue;
					}
					break;
				}
				sline2 = "::";
				for (i++; i < sline.length(); i++) {
					if (isspace(sline[i])) {
						i++;
						break;
					}
					if (sline[i] == '<') {
						break;
					}
					if (strncmp(&sline[i], spc, nspc) == 0) {
						i = i+nspc;
						break;
					}
					sline2 += sline[i];
				}

				if (sline[i] == '<') {
					break;
				}
			}
					

			sline2 += "<";
			sline2 = sline2 + sline.substr(i);

			for (int j = sline2.length(); j >= 0; j--) {
				if (sline2[j] == ';') {
					sline2[j] = '>';
					sline2 = sline2 + ";";
					break;
				}
			}
			sline = sline2;
			break;
		}

		if (assertflg) {
			fprintf(RdFp, "%s\n", sline.c_str());
		} else {
			fprintf(RdFp, "?%s\n", sline.c_str());
		}
		
		// eval
		// save tmpline
		rewind(RdFp);

		jmp_buf savejb;
		memcpy(&savejb, &program_jb, sizeof(jmp_buf));

		extern  int     NwccMain();	
		NwccMain();

		memcpy(&program_jb, &savejb, sizeof(jmp_buf));

		fclose(RdFp);
		RdFp = fdsave;
		
		free(cline);
#ifdef __MINGW32__
		extern char lasttemp[];
		extern FILE* lastfd;
		if (lasttemp[0] != 0) {
			if (lastfd != NULL) {
				fclose(lastfd);
			}
			unlink(lasttemp);
		}
		lasttemp[0] = 0;
		lastfd = NULL;
#endif

	}
}


/* check whether str[i..] starts with the delimiter starting at delm[j].
   slen/dlen are the string lengths: strlen(str) inside this per-character
   helper made <split> quadratic in the input length (a 1MB value took
   seconds), so the lengths are passed in instead. */
static int CheckDelimiterOne(char* str, int slen, int i, char* delm, int dlen, int j)
{
	int k, ns, nd;

	ns = CharLen(str[i]);
	nd = CharLen(delm[j]);
	if (i+ns > slen) {
		return 0;
	}
	if (j+nd > dlen) {
		return 0;
	}
	
	if (ns == nd) {
		for (k = 0; k < nd; k++) {
			if (str[i+k] != delm[j+k]) {
				return 0;
			}
		}
		return 1;
	} else {
		return 0;
	}				
}

static int CheckDelimiter(char* str, int slen, int i, char* delm, int dlen)
{
	int j, nd;

	for (j = 0; j < dlen; j += nd) {
		nd = CharLen(delm[j]);
		if (j+nd > dlen) {
			return 0;
		}

		if (CheckDelimiterOne(str, slen, i, delm, dlen, j)) {
			return 1;
		}
	}
	return 0;
}


int Split(Context* cx, Node* goalscar, List* module)
{
	std::string Delimiters = " \t";

	Delimiters = Delimiters + CharSpace();

	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if ((ll != 2) && (ll != 3)) {
		syserr("usage : <split VAR STRINGS> or <split VAR STRINGS DELIMITERS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("split: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <split VAR STRINGS> or <split VAR STRINGS DELIMITERS>\n");
		return 0;
	}

	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("split: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <split VAR STRINGS> or <split VAR STRINGS DELIMITERS>\n");
		return 0;
	}
	std::string str;
	((Atom*)nstr)->toString(str);

	if (g->Cdr()->Cdr() != Nil) {
		Node* ndelim = g->Cdr()->Cdr()->Car()->Val();
		if (ndelim->kind() != ATOM) {
			syserr("usage : <split VAR STRINGS> or <split VAR STRINGS DELIMITERS>\n");
			return 0;
		}
		((Atom*)ndelim)->toString(Delimiters);
	}

	// skip space
	std::string tmpstr = "";
	int i, j, ns;
	int slen = (int)str.length();
	int dlen = (int)Delimiters.length();
	Node* arg = Nil;
	for (i=0; i < slen; i += ns) {
		ns = CharLen(str[i]);
		if (i+ns > slen) {
			break;
		}
		if (!CheckDelimiter((char*)str.c_str(), slen, i,
				(char*)Delimiters.c_str(), dlen)) {
			break;
		}
	}

	// appended terms
	// (the result list is built with a tail pointer and the token
	//  string is appended in place: Append() per token would be
	//  quadratic in the number of tokens, which matters for large
	//  form bodies)
	Node* tail = Nil;
	for (; i < slen; i += ns) {
		ns = CharLen(str[i]);
		if (i+ns > slen) {
			break;
		}
		if (CheckDelimiter((char*)str.c_str(), slen, i,
					(char*)Delimiters.c_str(), dlen)) {
			if (tmpstr != "") {
				Node* item = MkList(mka((char*)tmpstr.c_str()));
				if (arg == Nil) {
					arg = item;
				} else {
					((List*)tail)->SetCdr(item);
				}
				tail = item;
				tmpstr = "";
			}
		} else {
			for (j = 0; j < ns; j++) {
				tmpstr += str[i+j];
			}
		}
	}
	if (tmpstr != "") {
		Node* item = MkList(mka((char*)tmpstr.c_str()));
		if (arg == Nil) {
			arg = item;
		} else {
			((List*)tail)->SetCdr(item);
		}
		tail = item;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(arg);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
				
}

int Toupper(Context* cx, Node* goalscar, List* module)
{
	char* output;
	
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll != 2) {
		syserr("usage : <toupper VAR STRINGS> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("toupper: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <toupper VAR STRINGS> \n");
		return 0;
	}

	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("toupper: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <toupper VAR STRINGS> \n");
		return 0;
	}
	std::string str;
	((Atom*)nstr)->toString(str);

	output = (char*)malloc(str.length()+1);

	CodeToupper((char*)str.c_str(), output);

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(output));

	free(output);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
				
}


int Tolower(Context* cx, Node* goalscar, List* module)
{
	char* output;
	
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll != 2) {
		syserr("usage : <tolower VAR STRINGS> \n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("tolower: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <tolower VAR STRINGS> \n");
		return 0;
	}

	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("tolower: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <tolower VAR STRINGS> \n");
		return 0;
	}
	std::string str;
	((Atom*)nstr)->toString(str);

	output = (char*)malloc(str.length()+1);

	CodeTolower((char*)str.c_str(), output);

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(output));

	free(output);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
				
}

int Length(Context* cx, Node* goalscar, List* module)
{
	long long n;
	Node* g = goalscar->Cdr()->Val();
	int ll = ListLength(g);
	if (ll != 2) {
		syserr("usage : <length VAR STRINGS>\n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("length: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <length VAR STRINGS>\n");
		return 0;
	}
	
	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("length: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() == LIST) {
		n = ListLength(nstr);
	} else if (nstr == Nil) {
		n = 0;
	} else {
		n = 1;
	}

	Node* env = Nil->Cons(Nil);
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(n));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
				
}


int Random(Context* cx, Node* goalscar, List* module)
{
	long long five31=5^31;
	
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <random VAR>\n");
		return 0;
	}

	Node* v = goalscar->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, v, goalscar, module)) <= 0) {
		syserr("random: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (v->kind() == UNDEF) {
		long long rd;
		Node* env = Nil->Cons(Nil);
#ifndef __MINGW32__
		rd = (long long)random();
		rd = (rd * five31 + (long long)random()) & 0x7fffffffffffffffLL;
#else
		rd = (long long)rand();
		rd = (rd * five31 + (long long)rand()) & 0x7fffffffffffffffLL;
#endif /* __MINGW32__ */

		SetEnv(env, v);
		((Undef*)v)->Set(mka(rd));
		PushStack(cx, Nil, Nil, env);
		
		return 1;
	} else {
		syserr("usage : <random VAR>\n");
		return 0;
	}
			
	syserr("usage : <random VAR>\n");
	return 0;
}


int Char(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("char: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("char: failed in the evaluation of the argument. \n");
		return 0;
	}

	
	if (nstr->kind() != ATOM) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}

	std::string s;
	((Atom*)nstr)->toString(s);
	Node*	n=Nil;

	int i;
	for (i = 0; i < s.length(); ) {
		std::string sc = "";
		int l = CharLen(s[i]);
		int j;
		for (j = 0; j < l; j++) {
			sc = sc + s[i];
		}
		n = Append(n, MkList(mka((const char*)sc.c_str())));
		i = i + l;
	}

	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(n);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int Concat(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <concat VAR STRING-LIST>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nlist = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("concat: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <concat VAR STRING-LIST>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("concat: failed in the evaluation of the argument. \n");
		return 0;
	}


	if (nlist->kind() == ATOM) {
		env = Nil->Cons(Nil);

		SetEnv(env, nvar);
		((Undef*)nvar)->Set(nlist);
		PushStack(cx, Nil, Nil, env);
		
		return 1;
	}
		
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <concat VAR STRING-LIST>\n");
		return 0;
	}


	std::string s="";
	std::string sl="";
	Node*	n;
	for (n = nlist; n->kind() != ATOM; n=n->Cdr()) {
		// evaluate the element only: n->Val() on the whole remaining
		// list made <concat> quadratic in the list length
		Node* el = n->Car()->Val();
		if (el->kind() == ATOM) {
			if (!((Atom*)el)->toString(sl)) {
				syserr("usage : <concat VAR STRING-LIST>\n");
				return 0;
			}
			s += sl;
		} else if (el->kind() == LIST) {
			Node* n2;
			for (n2 = el; n2->kind() != ATOM; n2=n2->Cdr()) {
				Node* el2 = n2->Car()->Val();
				if (el2->kind() != ATOM) {
					return 0;
				}
				if (!((Atom*)el2)->toString(sl)) {
					syserr("usage : <concat VAR STRING-LIST>\n");
					return 0;
				}
				s += sl;
			}			
		} else {
			syserr("usage : <concat VAR STRING-LIST>\n");
			return 0;
		}
	}

	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int ConcatCode(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <concatcode VAR CODE-LIST>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nlist = goalscar->Cdr()->Cdr()->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("concatcode: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <concatcode VAR CODE-LIST>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("concatcode: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <concatcode VAR CODE-LIST>\n");
		return 0;
	}


	std::string s="";
	Node*	n;
	long long nn;
	for (n = nlist; n->kind() != ATOM; n=n->Cdr()) {
		n=n->Val();
		if (n->Car()->kind() == ATOM) {
			if (!((Atom*)(n->Car()))->toInt(nn)) {
				syserr("usage : <concatcode VAR CODE-LIST>\n");
				return 0;
			}
			s = s+char(nn);
		} else if (n->Car()->kind() == LIST) {
			Node* n2;
			for (n2 = n->Car(); n2->kind() != ATOM; n2=n2->Cdr()) {
				if (n2->Car()->kind() != ATOM) {
					syserr("usage : <concatcode VAR CODE-LIST>\n");
					return 0;
				}
				if (!((Atom*)(n2->Car()))->toInt(nn)) {
					syserr("usage : <concatcode VAR CODE-LIST>\n");
					return 0;
				}
				s = s+char(nn);
			}			
		} else {
			syserr("usage : <concatcode VAR CODE-LIST>\n");
			return 0;
		}
	}

	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int LeftStr(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <leftstr VAR STRING NUM>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();
	Node* nn   = goalscar->Cdr()->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("leftstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <leftstr VAR STRING NUM>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("leftstr: failed in the evaluation of the argument. \n");
		return 0;
	}


	if (nstr->kind() != ATOM) {
		syserr("usage : <leftstr VAR STRING NUM>\n");
		return 0;
	}
	std::string s;
	((Atom*)nstr)->toString(s);
	
	if ((rn = FuncArg(cx, nn, goalscar, module)) <= 0) {
		syserr("leftstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nn->kind() != ATOM) {
		syserr("usage : <leftstr VAR STRING NUM>\n");
		return 0;
	}
	long long n;
	if (!((Atom*)nn)->toInt(n)) {
		syserr("usage : <leftstr VAR STRING NUM>\n");
		return 0;
	}

	if (n < 0) {
		n = 0;
	}
	if (n > s.length()) {
		n = s.length();
	}

	int i, j;
	for (i=j=0; i < s.length(); ) {
		if (j >= n) {
			break;
		}
		int l = CharLen(s[i]);
		i = i + l;
		j++;
		if (i > s.length()) {
			i = s.length();
			break;
		}
	}
		
	s = s.substr(0, i);
	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int RightStr(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <rightstr VAR STRING NUM>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();
	Node* nn   = goalscar->Cdr()->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("rightstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <rightstr VAR STRING NUM>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("rightstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <rightstr VAR STRING NUM>\n");
		return 0;
	}
	std::string s;
	((Atom*)nstr)->toString(s);
	
	if ((rn = FuncArg(cx, nn, goalscar, module)) <= 0) {
		syserr("rightstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nn->kind() != ATOM) {
		syserr("usage : <rightstr VAR STRING NUM>\n");
		return 0;
	}
	long long n;
	if (!((Atom*)nn)->toInt(n)) {
		syserr("usage : <rightstr VAR STRING NUM>\n");
		return 0;
	}

	if (n < 0) {
		n = 0;
	}

	int len = CodeLen((char*)s.c_str()) - n;
	if (len < 0) {
		len = 0;
	}
	int i, j;
	for (i=j=0; i < s.length(); ) {
		if (j >= len) {
			break;
		}
		int l = CharLen(s[i]);
		i = i + l;
		j++;
		if (i > s.length()) {
			i = s.length();
			break;
		}
	}

	s = s.substr(i, s.length()-i);
	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int SubStr(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 4) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();
	Node* nn1  = goalscar->Cdr()->Cdr()->Cdr()->Car()->Val();
	Node* nn2  = goalscar->Cdr()->Cdr()->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("substr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("substr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}
	std::string s;
	((Atom*)nstr)->toString(s);
	
	if ((rn = FuncArg(cx, nn1, goalscar, module)) <= 0) {
		syserr("substr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nn1->kind() != ATOM) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}
	long long n1;
	if (!((Atom*)nn1)->toInt(n1)) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}
	if (n1 < 0) {
		n1 = 0;
	}

	if ((rn = FuncArg(cx, nn2, goalscar, module)) <= 0) {
		syserr("substr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nn2->kind() != ATOM) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}
	long long n2;
	if (!((Atom*)nn2)->toInt(n2)) {
		syserr("usage : <substr VAR STRING NUM LEN>\n");
		return 0;
	}
	if (n2 < 0) {
		n2 = 0;
	}

	int len = CodeLen((char*)s.c_str());	
	if (n1 > len) {
		n1 = len;
	}
	if (n2 > (long long)len - n1) {
		n2 = len-n1;
	}

	int np1=0, np2=0;
	int j;
	for (np1=j=0; np1 < s.length(); ) {
		if (j >= n1) {
			break;
		}
		int l = CharLen(s[np1]);
		np1 = np1 + l;
		j++;
		if (np1 > s.length()) {
			np1 = s.length();
			break;
		}
	}

	for (np2=np1,j=0; np2 < s.length(); ) {
		if (j >= n2) {
			break;
		}
		int l = CharLen(s[np2]);
		np2 = np2 + l;
		j++;
		if (np2 > s.length()) {
			np2 = s.length();
			break;
		}
	}
	np2 = np2-np1;

	s = s.substr(np1, np2);
	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int InsertStr(Context* cx, Node* goalscar, List* module)
{
	Node* env;
	
	if (ListLength(goalscar->Cdr()) != 4) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}

	Node* nvar  = goalscar->Cdr()->Car()->Val();
	Node* nstr1 = goalscar->Cdr()->Cdr()->Car()->Val();
	Node* nn    = goalscar->Cdr()->Cdr()->Cdr()->Car()->Val();
	Node* nstr2 = goalscar->Cdr()->Cdr()->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("insertstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, nstr1, goalscar, module)) <= 0) {
		syserr("insertstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr1->kind() != ATOM) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}
	std::string s1;
	((Atom*)nstr1)->toString(s1);

	if ((rn = FuncArg(cx, nn, goalscar, module)) <= 0) {
		syserr("insertstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	
	if (nn->kind() != ATOM) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}
	long long n;
	if (!((Atom*)nn)->toInt(n)) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}

	if (n < 0) {
		n = 0;
	}
	
	int len = CodeLen((char*)s1.c_str());
	if (n > len) {
		n = len;
	}
	
	if ((rn = FuncArg(cx, nstr2, goalscar, module)) <= 0) {
		syserr("insertstr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr2->kind() != ATOM) {
		syserr("usage : <insertstr VAR STRING NUM INS-STR>\n");
		return 0;
	}
	std::string s2;
	((Atom*)nstr2)->toString(s2);

	int i, j;
	for (i=j=0; i < (int)s1.length(); ) {
		if (j >= n) {
			break;
		}
		int l = CharLen(s1[i]);
		if (l <= 0) l = 1;
		if (i + l > (int)s1.length()) {
			i = s1.length();
			break;
		}
		i = i + l;
		j++;
	}

	s1 = s1.insert(i, s2);
	
	env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka((char*)s1.c_str()));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}




int SetCode(Context* cx, Node* goalscar, List* module)
{
	extern std::string code;
	
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <code VAR> or <code CODE>\n");
		return 0;
	}

	Node* ncode = goalscar->Cdr()->Car()->Val();
	std::string scode;
	int rn;

	if ((rn = FuncArg(cx, ncode, goalscar, module)) <= 0) {
		syserr("code: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (ncode->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, ncode);
		((Undef*)ncode)->Set(mka((char*)code.c_str()));
		PushStack(cx, Nil, Nil, env);

		return 1;
	}
	if (ncode->kind() != ATOM) {
		syserr("usage : <code VAR> or <code CODE>\n");
		return 0;
	}
	
	((Atom*)ncode)->toString(scode);
	if ((scode == "EUCJP") || (scode == "EUC-JP")|| (scode == "EUC")) {
		code = "EUC";
	} else if ((scode == "SJIS") || (scode == "SHIFT-JIS")) {
		code = "SJIS";
	} else if ((scode == "UTF8") || (scode == "UTF-8")) {
		code = "UTF8";
	}
	return 1;	
}


int CodeCharPrd(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("char: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("char: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <char VAR STRING>\n");
		return 0;
	}

	std::string s;
	((Atom*)nstr)->toString(s);
	Node*	n=Nil;

	n = CodeChar((char*)s.c_str());
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(n);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}


int UTF8CharPrd(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <utf8char VAR STRING>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("utf8char: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <utf8char VAR STRING>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("utf8char: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <utf8char VAR STRING>\n");
		return 0;
	}

	std::string s;
	((Atom*)nstr)->toString(s);
	Node*	n=Nil;

	n = UTF8Char((char*)s.c_str());
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(n);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int EUCCharPrd(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <eucchar VAR STRING>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("eucchar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <eucchar VAR STRING>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("eucchar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <eucchar VAR STRING>\n");
		return 0;
	}

	std::string s;
	((Atom*)nstr)->toString(s);
	Node*	n=Nil;

	n = EUCChar((char*)s.c_str());
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(n);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int SJISCharPrd(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <sjischar VAR STRING>\n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car()->Val();
	Node* nstr = goalscar->Cdr()->Cdr()->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("sjischar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <sjischar VAR STRING>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("sjischar: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <sjischar VAR STRING>\n");
		return 0;
	}

	std::string s;
	((Atom*)nstr)->toString(s);
	Node*	n=Nil;

	n = SJISChar((char*)s.c_str());
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(n);
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int And(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car()->Val();
	Node* n1   = g->Cdr()->Car()->Val();
	Node* n2   = g->Cdr()->Cdr()->Car()->Val();
	long long nn1, nn2;

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("bitand: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("bitand: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, n2, goalscar, module)) <= 0) {
		syserr("bitand: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n2->kind() != ATOM) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n2)->toInt(nn2)) {
		syserr("usage : <bitand VAR NUM1 NUM2>\n");
		return 0;
	}
	
	Node* env = Nil->Cons(Nil);

	long long nn3;
	if (nn1 != 1) {
		nn3 = -1;
	} else if (nn2 != 1) {
		nn3 = -1;
	} else {
		nn3 = 1;
	}
	
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(nn3));
	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int Or(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car()->Val();
	Node* n1   = g->Cdr()->Car()->Val();
	Node* n2   = g->Cdr()->Cdr()->Car()->Val();
	long long nn1, nn2;
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("bitor: failed in the evaluation of the argument. \n");
		return 0;
	}
	
	if (nvar->kind() != UNDEF) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}


	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("bitor: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, n2, goalscar, module)) <= 0) {
		syserr("bitor: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n2->kind() != ATOM) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n2)->toInt(nn2)) {
		syserr("usage : <bitor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	long long nn3;
	if (nn1 == 1) {
		nn3 = 1;
	} else if (nn2 == 1) {
		nn3 = 1;
	} else {
		nn3 = -1;
	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(nn3));
	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int Xor(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car()->Val();
	Node* n1   = g->Cdr()->Car()->Val();
	Node* n2   = g->Cdr()->Cdr()->Car()->Val();
	long long nn1, nn2, nn3;

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("bitxor: failed in the evaluation of the argument. \n");
		return 0;
	}
	
	if (nvar->kind() != UNDEF) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("bitxor: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, n2, goalscar, module)) <= 0) {
		syserr("bitxor: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n2->kind() != ATOM) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if (!((Atom*)n2)->toInt(nn2)) {
		syserr("usage : <bitxor VAR NUM1 NUM2>\n");
		return 0;
	}
	
	if ((nn1 == 1) && (nn2 == 1)){
		nn3 = -1;
	} else if (nn1 == 1) {
		nn3 = 1;
	} else if (nn2 == 1) {
		nn3 = 1;
	} else {
		nn3 = -1;
	}

	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(nn3));
	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int BitNot(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <bitnot VAR NUM>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	Node* n1   = g->Cdr()->Car();
	long long nn1;

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("bitnot: failed in the evaluation of the argument. \n");
		return 0;
	}
	
	if (nvar->kind() != UNDEF) {
		syserr("usage : <bitnot VAR NUM>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("bitnot: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <bitnot VAR NUM>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <bitnot VAR NUM>\n");
		return 0;
	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(~nn1));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int ShiftL(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car()->Val();
	Node* n1   = g->Cdr()->Car()->Val();
	Node* nsft = g->Cdr()->Cdr()->Car()->Val();
	long long nn1, nnsft;

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("shiftl: failed in the evaluation of the argument. \n");
		return 0;
	}
	
	if (nvar->kind() != UNDEF) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("shiftl: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nsft, goalscar, module)) <= 0) {
		syserr("shiftl: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nsft->kind() != ATOM) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}
	
	if (!((Atom*)nsft)->toInt(nnsft)) {
		syserr("usage : <shiftl VAR NUM SHIFT>\n");
		return 0;
	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(nn1<<nnsft));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int ShiftR(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car()->Val();
	Node* n1   = g->Cdr()->Car()->Val();
	Node* nsft   = g->Cdr()->Cdr()->Car()->Val();
	long long nn1, nnsft;
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("shiftr: failed in the evaluation of the argument. \n");
		return 0;
	}


	if (nvar->kind() != UNDEF) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}

	if ((rn = FuncArg(cx, n1, goalscar, module)) <= 0) {
		syserr("shiftr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (n1->kind() != ATOM) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}
	
	if (!((Atom*)n1)->toInt(nn1)) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}
	
	if ((rn = FuncArg(cx, nsft, goalscar, module)) <= 0) {
		syserr("shiftr: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nsft->kind() != ATOM) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}
	
	if (!((Atom*)nsft)->toInt(nnsft)) {
		syserr("usage : <shiftr VAR NUM SHIFT>\n");
		return 0;
	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(nn1>>nnsft));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}


int DoRegex(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 5) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}

	Node* nptn = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nptn, goalscar, module)) <= 0) {
		syserr("regex: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nptn->kind() != ATOM) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}
	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("regex: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}
	Node* nfore = g->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nfore, goalscar, module)) <= 0) {
		syserr("regex: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nfore->kind() != UNDEF) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}
	Node* nmatch = g->Cdr()->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nmatch, goalscar, module)) <= 0) {
		syserr("regex: failed in the evaluation of the argument. \n");
		return 0;
	}
	
	if (nmatch->kind() != UNDEF) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}

	Node* nrest = g->Cdr()->Cdr()->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nrest, goalscar, module)) <= 0) {
		syserr("regex: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nrest->kind() != UNDEF) {
		syserr("usage : <regex pattern strings forestr matchstr reststr> \n");
		return 0;
	}

	extern int Regex(std::string ptn, std::string str,
	                std::string& forestr, std::string& matchstr, 
	                	std::string& reststr);
	std::string	str, ptn,  fore, match, rest;

	((Atom*)nstr)->toString(str);
	((Atom*)nptn)->toString(ptn);

	Node* env = Nil->Cons(Nil);

	if (!Regex(ptn, str, fore, match, rest)) {
		return -1;
	}
	 
	SetEnv(env, nfore);
	((Undef*)nfore)->Set(mka((char*)fore.c_str()));

	SetEnv(env, nmatch);
	((Undef*)nmatch)->Set(mka((char*)match.c_str()));

	SetEnv(env, nrest);
	((Undef*)nrest)->Set(mka((char*)rest.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int DoSub(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 4) {
		syserr("usage : <sub pattern strings replacestr outputstr>\n");
		return 0;
	}

	Node* nptn = g->Car()->Val();

	int rn;
	
	if ((rn = FuncArg(cx, nptn, goalscar, module)) <= 0) {
		syserr("sub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nptn->kind() != ATOM) {
		syserr("usage : <sub pattern strings replacestr outputstr>\n");
		return 0;
	}
	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("sub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <sub pattern strings replacestr outputstr>\n");
		return 0;
	}
	Node* nreplace = g->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nreplace, goalscar, module)) <= 0) {
		syserr("sub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nreplace->kind() != ATOM) {
		syserr("usage : <sub pattern strings replacestr outputstr>\n");
		return 0;
	}
	Node* noutput = g->Cdr()->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, noutput, goalscar, module)) <= 0) {
		syserr("sub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (noutput->kind() != UNDEF) {
		syserr("usage : <sub pattern strings replacestr outputstr>\n");
		return 0;
	}

	extern int Sub(std::string ptn, std::string str,
	                std::string replacestr, std::string& outputstr);
	std::string	str, ptn,  replace, output;

	((Atom*)nptn)->toString(ptn);
	((Atom*)nstr)->toString(str);
	((Atom*)nreplace)->toString(replace);

	Node* env = Nil->Cons(Nil);

	if (!Sub(ptn, str, replace, output)) {
		return -1;
	}
	 
	SetEnv(env, noutput);
	((Undef*)noutput)->Set(mka((char*)output.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int DoGSub(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 4) {
		syserr("usage : <gsub pattern strings replacestr outputstr>\n");
		return 0;
	}

	Node* nptn = g->Car()->Val();

	int rn;
	
	if ((rn = FuncArg(cx, nptn, goalscar, module)) <= 0) {
		syserr("gsub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nptn->kind() != ATOM) {
		syserr("usage : <gsub pattern strings replacestr outputstr>\n");
		return 0;
	}
	Node* nstr = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("gsub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <gsub pattern strings replacestr outputstr>\n");
		return 0;
	}
	Node* nreplace = g->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nreplace, goalscar, module)) <= 0) {
		syserr("gsub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nreplace->kind() != ATOM) {
		syserr("usage : <gsub pattern strings replacestr outputstr>\n");
		return 0;
	}
	
	Node* noutput = g->Cdr()->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, noutput, goalscar, module)) <= 0) {
		syserr("gsub: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (noutput->kind() != UNDEF) {
		syserr("usage : <gsub pattern strings replacestr outputstr>\n");
		return 0;
	}

	extern int GSub(std::string ptn, std::string str,
	                std::string replacestr, std::string& outputstr);
	std::string	str, ptn,  replace, output;

	((Atom*)nptn)->toString(ptn);
	((Atom*)nstr)->toString(str);
	((Atom*)nreplace)->toString(replace);

	Node* env = Nil->Cons(Nil);

	if (!GSub(ptn, str, replace, output)) {
		return -1;
	}
	 
	SetEnv(env, noutput);
	((Undef*)noutput)->Set(mka((char*)output.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int DoCountNode(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <countnode VAR>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("countnode: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <countnode VAR>\n");
		return 0;
	}

	Node* env = Nil->Cons(Nil);

	long long n = CountNode();
	
	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(n));
	PushStack(cx, Nil, Nil, env);
		
	return 1;
}

int GetTime(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <gettime VAR>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("gettime: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <gettime VAR>\n");
		return 0;
	}

	struct timeval tv;
	gettimeofday (&tv, NULL);
	long long val = tv.tv_sec*1000000+tv.tv_usec;
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(mka(val));
	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int Time(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <time VAR>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("time: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <time VAR>\n");
		return 0;
	}

	struct timeval tv;
	gettimeofday (&tv, NULL);
	long long val = tv.tv_sec*1000000+tv.tv_usec - progtime.start_time;
	long double fval = (long double)val / 1000000.0;
	Node* env = Nil->Cons(Nil);

#ifndef __MINGW32__
	long clk_tck = sysconf(_SC_CLK_TCK);
	struct tms tmsbuf;
	times(&tmsbuf);
	long double fuval = (long double)(tmsbuf.tms_utime - progtime.start_utime)
				/ clk_tck;
	fuval += (long double)(tmsbuf.tms_cutime - progtime.start_cutime)
				/ clk_tck;
	long double fsval = (long double)(tmsbuf.tms_stime - progtime.start_stime)
				/ clk_tck;
	fsval += (long double)(tmsbuf.tms_cstime - progtime.start_cstime)
				/ clk_tck;

	Node* l = MkList(mka(fuval), mka(fsval), mka(fval));
#else
	Node* l = MkList(mka(fval));
#endif

	SetEnv(env, nvar);
	((Undef*)nvar)->Set(l);
	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int Date(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <date VAR>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nvar = g->Car();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("date: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <date VAR>\n");
		return 0;
	}

	struct timeval tv;
	gettimeofday (&tv, NULL);
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	char* t = strdup(ctime((const time_t*)&tv.tv_sec));
	t[strlen(t)-1] = 0;
	
	((Undef*)nvar)->Set(mka(t));

	free(t);

	PushStack(cx, Nil, Nil, env);
		
	return 1;

}

int Sleep(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <sleep SEC>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nval = g->Car();

	int rn;
	
	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("sleep: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nval->kind() != ATOM) {
		syserr("usage : <sleep SEC>\n");
		return 0;
	}

	long long t;
	if (!((Atom*)nval)->toInt(t)) {
		syserr("usage : <sleep SEC>\n");
		return 0;
	}
		

	CallSleep(t);
			
	return 1;

}

int USleep(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <usleep SEC>\n");
		return 0;
	}

	Node* g    = goalscar->Cdr()->Val();
	Node* nval = g->Car();

	int rn;
	
	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("usleep: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nval->kind() != ATOM) {
		syserr("usage : <usleep SEC>\n");
		return 0;
	}

	long long t;
	if (!((Atom*)nval)->toInt(t)) {
		syserr("usage : <usleep SEC>\n");
		return 0;
	}
		

	CalluSleep(t);
			
	return 1;

}


int DoFlush(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 0) {
		syserr("usage : <flush>\n");
		return 0;
	}

	fflush(stdin);
	
	fflush(cx->ioin);
	fflush(cx->ioout);

	return 1;

}

int Pause(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 0) {
		syserr("usage : <pause>\n");
		return 0;
	}

	fflush(stdin);
	
	char* buf = (char*)malloc(4096);

	char* rsc = fgets(buf, 4096-1, stdin);
	buf[4096-1] = 0;
	
	free(buf);

	return 1;

}

int BaseName(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <basename VAR PATH>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("basename: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <basename VAR PATH>\n");
		return 0;
	}
	Node* npath = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
		syserr("basename: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (npath->kind() != ATOM) {
		syserr("usage : <basename VAR PATH>\n");
		return 0;
	}

	std::string spath;
	
	((Atom*)npath)->toString(spath);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	char* cpath = strdup(spath.c_str());
	((Undef*)nvar)->Set(mka(basename(cpath)));
	free(cpath);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int DirName(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <dirname VAR PATH>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("dirname: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <dirname VAR PATH>\n");
		return 0;
	}
	Node* npath = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
		syserr("dirname: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (npath->kind() != ATOM) {
		syserr("usage : <dirname VAR PATH>\n");
		return 0;
	}

	std::string spath;
	
	((Atom*)npath)->toString(spath);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	char* cpath = strdup(spath.c_str());
	((Undef*)nvar)->Set(mka(dirname(cpath)));
	free(cpath);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Suffix(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 3) {
		syserr("usage : <suffix VAR PATH>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("suffix: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <suffix VAR PATH>\n");
		return 0;
	}
	Node* npath = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
		syserr("suffix: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (npath->kind() != ATOM) {
		syserr("usage : <suffix VAR PATH>\n");
		return 0;
	}
	Node* nsuffix = g->Cdr()->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nsuffix, goalscar, module)) <= 0) {
		syserr("suffix: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nsuffix->kind() != ATOM) {
		syserr("usage : <suffix VAR PATH>\n");
		return 0;
	}

	std::string spath, ssuffix;
	
	((Atom*)npath)->toString(spath);
	((Atom*)nsuffix)->toString(ssuffix);

	int i, l = spath.length()-1;
	for (i = l; i >= 0; i--) {
		if (spath[i] == '.') {
			spath = spath.substr(0, i+1) + ssuffix;
			break;
		}
	}
	if (i == 0) {
		spath = spath + '.';
		spath = spath + ssuffix;
	}


	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)spath.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

#ifndef __MINGW32__
int ClearScreen(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 0) {
		syserr("usage : <clear>\n");
		return 0;
	}

	printf("\x1b[2J");

	return 1;
}

int Uname(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 1) {
		syserr("usage : <uname VAR>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("uname: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <uname VAR>\n");
		return 0;
	}

	struct utsname u;
	uname(&u);
	
	Node* n = MkList(mka(u.sysname), mka(u.nodename),
			 mka(u.release), mka(u.version),
			 mka(u.machine));
	
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(n);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

#endif


void sortascending_sub(Node*& nmap, Node* nlist)
{
	int	len = ListLength(nlist);
	std::vector<Node*> nl(len);
	int	i, j;

	for (i = 0; i < len; i++) {
		nl[i] = nlist->Car();
		nlist = nlist->Cdr();
	}

	for (i = 0; i < len-1; i++) {
		for (j = i+1; j < len; j++) {
			if (ModuleCompare(nl[i], nl[j]) > 0) {
				Node* tmp = nl[i];
				nl[i] = nl[j];
				nl[j] = tmp;
			}
		}
	}

	nmap = Nil;
	for (i = len-1; i >= 0; i--) {
		nmap = Cons(nl[i], nmap);
	}

}

void sortdescending_sub(Node*& nmap, Node* nlist)
{
	int	len = ListLength(nlist);
	std::vector<Node*> nl(len);
	int	i, j;

	for (i = 0; i < len; i++) {
		nl[i] = nlist->Car();
		nlist = nlist->Cdr();
	}

	for (i = 0; i < len-1; i++) {
		for (j = i+1; j < len; j++) {
			if (ModuleCompare(nl[i], nl[j]) < 0) {
				Node* tmp = nl[i];
				nl[i] = nl[j];
				nl[j] = tmp;
			}
		}
	}

	nmap = Nil;
	for (i = len-1; i >= 0; i--) {
		nmap = Cons(nl[i], nmap);
	}

}

int SortAscending(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <sortascend VAR LIST>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();

	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("sort: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <sortascend VAR LIST>\n");
		return 0;
	}

	Node* nlist = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("sort: failed in the evaluation of the argument. \n");
		return 0;
	}


	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <sortascend VAR LIST>\n");
		return 0;
	}

	Node* nmap = Nil;
	sortascending_sub(nmap, nlist);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(nmap);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}


int SortDescending(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <sortdescend VAR LIST>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();

	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("sort: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <sortdescend VAR LIST>\n");
		return 0;
	}

	Node* nlist = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("sort: failed in the evaluation of the argument. \n");
		return 0;
	}


	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <sortdescend VAR LIST>\n");
		return 0;
	}

	Node* nmap = Nil;
	sortdescending_sub(nmap, nlist);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(nmap);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}


int FindList(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 3) {
		syserr("usage : <findlist VAR KEYVAL LIST>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("findlist: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <findlist VAR KEYVAL LIST>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nkeyval = g->Car()->Val();
	if ((rn = FuncArg(cx, nkeyval, goalscar, module)) <= 0) {
		syserr("findlist: failed in the evaluation of the argument. \n");
		return 0;
	}

	g = g->Cdr();
	Node* nlist = g->Car()->Val();
	if ((rn = FuncArg(cx, nlist, goalscar, module)) <= 0) {
		syserr("findlist: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* n;
	Node* nc = Nil;
	int r = -1;
	for (n = nlist; n->kind() != ATOM; n = n->Cdr()) {
		nc = n->Car()->Val();
		if (nc->kind() != LIST) {
			continue;
		}
		if (nc->Car()->Eq(nkeyval)) {
			r = 1;
			break;
		}
	}

	if (r == -1) {
		return -1;
	}
		
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(nc);

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int isObj(Context* cx, Node* goalscar, List* module)
{
	Node* n = goalscar->Cdr()->Val();

	if (ListLength(n) != 1) {
		return -1;
	}

	Node* nobj = n->Car();
	
	int rn;

	if ((rn = FuncArg(cx, nobj, goalscar, module)) <= 0) {
		syserr("isObj: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nobj->kind() != ATOM) {
		return -1;
	}

	Node* np = Nil;
	for (np = module->Car(); np->kind() != ATOM; np = np->Cdr()) {
		Node* nl = np->Car();

		if ((nl->Car()->kind() != PRED) || 
				(nl->Car()->Car()->kind() != PRED)) {
			continue;
		}
		if (nl->Car()->Car()->Car()->Eq(nobj)) {
			return 1;
		}
	}

	return -1;
}


int Trim(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <trim VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("trim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <trim VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("trim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <trim VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr;

	((Atom*)nstr)->toString(str);

	rstr = "";
	int i, j;
	for (i = 0; i < str.length(); i++) {
		if (isspace(str[i])) {
			continue;
		}

		char* spc = CharSpace();
		int  nspc = strlen(spc);
		if (spc[0] != str[i]) {
			break;
		} else {
			int k;
			if (i+nspc >= str.length()) {
				break;
			}
			if (strncmp(spc, str.c_str()+i, nspc) != 0) {
				break;
			}
			i = i + nspc - 1;
		}


	}	

	for (j = str.length()-1; j >= 0; j--) {
		if (isspace(str[j])) {
			continue;
		}

		char* spc = CharSpace();
		int  nspc = strlen(spc);
		if (j+1-nspc < 0) {
			break;
		} else {
			if (strncmp(spc, str.c_str()+j+1-nspc, nspc) != 0) {
				break;
			}
			j = j + 1 - nspc;
		}
	}

	rstr = str.substr(i, j-i+1);		
	
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}


int LeftTrim(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <lefttrim VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("lefttrim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <lefttrim VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("lefttrim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <lefttrim VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr;

	((Atom*)nstr)->toString(str);

	rstr = "";
	int i, j;
	for (i = 0; i < str.length(); i++) {
		if (isspace(str[i])) {
			continue;
		}

		char* spc = CharSpace();
		int  nspc = strlen(spc);
		if (spc[0] != str[i]) {
			break;
		} else {
			int k;
			if (i+nspc >= str.length()) {
				break;
			}
			if (strncmp(spc, str.c_str()+i, nspc) != 0) {
				break;
			}
			i = i + nspc - 1;
		}


	}	

	rstr = str.substr(i);		
	
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int RightTrim(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	
	if (ListLength(g) != 2) {
		syserr("usage : <righttrim VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("righttrim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <righttrim VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("righttrim: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <righttrim VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr;

	((Atom*)nstr)->toString(str);

	rstr = "";
	int j;
	for (j = str.length()-1; j >= 0; j--) {
		if (isspace(str[j])) {
			continue;
		}

		char* spc = CharSpace();
		int  nspc = strlen(spc);
		if (j+1-nspc < 0) {
			break;
		} else {
			if (strncmp(spc, str.c_str()+j+1-nspc, nspc) != 0) {
				break;
			}
			j = j + 1 - nspc;
		}
	}

	rstr = str.substr(0, j+1);		
	
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);
	
	return 1;
}

int Chop(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <chop VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("chop: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <chop VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("chop: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <chop VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr;

	((Atom*)nstr)->toString(str);

	int i, j=0;
	for (i = 0; i < str.length(); i++) {
		j = i;

		int len = CharLen(str[i]);
		if (len == 1) {
			continue;
		}
		if (i+len > str.length()) {
			break;
		}

		i = i + len - 1;
	}		

	rstr = str.substr(0, j);		

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int Chomp(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <chomp VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("chomp: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <chomp VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("chomp: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <chomp VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr;

	((Atom*)nstr)->toString(str);

	int i;
	for (i = str.length()-1; i >= 0; i--) {
		if ((str[i] != 0x0a) && (str[i] != 0x0d)) {
			break;
		}
	}

	rstr = str.substr(0, i+1);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}


int StrReverse(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strreverse VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strreverse: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strreverse VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strreverse: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strreverse VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int i;
	int len = str.length();
	for (i = 0; i < len; i++) {
		int l = CharLen(str[i]);
		if (i+l > len) {
			break;
		}
		
		int j;
		for (j = l-1; j >= 0; j--) {
			rstr = str[i+j] + rstr;
		}
		i = i + l - 1;
	}

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrRepeat(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 3) {
		syserr("usage : <strrepeat VAR STRINGS NUM>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strrepeat: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strrepeat VAR STRINGS NUM>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strrepeat: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strrepeat VAR STRINGS NUM>\n");
		return 0;
	}
	
	g = g->Cdr();
	Node* nnum = g->Car()->Val();
	if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
		syserr("strrepeat: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nnum->kind() != ATOM) {
		syserr("usage : <strrepeat VAR STRINGS NUM>\n");
		return 0;
	}

	long long num;
	if (!((Atom*)nnum)->toInt(num)) {
		syserr("usage : <strrepeat VAR STRINGS NUM>\n");
		return 0;
	}
	if (num < 0) {
		return -1;
	}
				
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	if ((str.length() > 0) && (num > 10000000LL / (long long)str.length())) {
		syserr("strrepeat: the result is too long\n");
		return 0;
	}

	long long i;
	for (i = 0; i < num; i++) {
		rstr += str;
	}

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}


int StrShiftRight(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if ((arglen != 2) && (arglen != 3)) {
		syserr("usage : <strshiftright VAR STRINGS [NUM]>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strshiftright: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strshiftright VAR STRINGS [NUM]>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strshiftright: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strshiftright VAR STRINGS [NUM]>\n");
		return 0;
	}

	long long num = 1;
	if (arglen == 3) {
		g = g->Cdr();
		Node* nnum = g->Car()->Val();
		if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
			syserr("strshiftright: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nstr->kind() != ATOM) {
			syserr("usage : <strshiftright VAR STRINGS [NUM]>\n");
			return 0;
		}

		if (!((Atom*)nnum)->toInt(num)) {
			syserr("usage : <strshiftright VAR STRINGS [NUM]>\n");
			return 0;
		}
		if (num < 0) {
			return -1;
		}
	}			

	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int i;
	int len = CodeLen((char*)str.c_str());
	if (len < num) {
		for (i = 0; i < len; i++) {
			rstr = " " + rstr;
		}
	} else {
		for (i = 0; i < num; i++) {
			str = " " + str;
		}
		int j, l, p;
		for (j = 0, p = 0; j < len; j++) {
			l = CharLen(str[p]);
			if (p+l > str.length()) {
				break;
			}
			int k;
			for (k = 0; k < l; k++) {
				rstr = rstr + str[p+k];
			}
			p += l;
		}
	}
			
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrShiftLeft(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if ((arglen != 2) && (arglen != 3)) {
		syserr("usage : <strshiftleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strshiftleft: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strshiftleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strshiftleft: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strshiftleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	long long num = 1;
	if (arglen == 3) {
		g = g->Cdr();
		Node* nnum = g->Car()->Val();
		if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
			syserr("strshiftleft: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nstr->kind() != ATOM) {
			syserr("usage : <strshiftleft VAR STRINGS [NUM]>\n");
			return 0;
		}

		if (!((Atom*)nnum)->toInt(num)) {
			syserr("usage : <strshiftleft VAR STRINGS [NUM]>\n");
			return 0;
		}
		if (num < 0) {
			return -1;
		}
	}			

	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int i;
	int len = CodeLen((char*)str.c_str());
	if (len < num) {
		for (i = 0; i < len; i++) {
			rstr = " " + rstr;
		}
	} else {
		for (i = 0; i < num; i++) {
			str = str + " ";
		}
		int j, l, p;
		for (j = 0, p = 0; j < num; j++) {
			l = CharLen(str[p]);
			if (p+l > str.length()) {
				break;
			}
			p += l;
		}
		rstr = str.substr(p);
	}
			
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrRotateRight(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if ((arglen != 2) && (arglen != 3)) {
		syserr("usage : <strrotateright VAR STRINGS [NUM]>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strrotateright: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strrotateright VAR STRINGS [NUM]>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strrotateright: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strrotateright VAR STRINGS [NUM]>\n");
		return 0;
	}

	long long num = 1;
	if (arglen == 3) {
		g = g->Cdr();
		Node* nnum = g->Car()->Val();
		if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
			syserr("strrotateright: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nstr->kind() != ATOM) {
			syserr("usage : <strrotateright VAR STRINGS [NUM]>\n");
			return 0;
		}

		if (!((Atom*)nnum)->toInt(num)) {
			syserr("usage : <strrotateright VAR STRINGS [NUM]>\n");
			return 0;
		}
		if (num < 0) {
			return -1;
		}
	}			

	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int i;
	int len = CodeLen((char*)str.c_str());
	if (len <= 0) {
		Node* env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(mka(""));
		PushStack(cx, Nil, Nil, env);
		return 1;
	}
	if (len < num) {
		num = num % len;
	}
	num = len - num;
	
	int j, l, p;
	for (j = 0, p = 0; j < num; j++) {
		l = CharLen(str[p]);
		if (p+l > str.length()) {
			break;
		}
		p += l;
	}
	rstr = str.substr(p) + str.substr(0, p);
			
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}


int StrRotateLeft(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if ((arglen != 2) && (arglen != 3)) {
		syserr("usage : <strrotateleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strrotateleft: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strrotateleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strrotateleft: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strrotateleft VAR STRINGS [NUM]>\n");
		return 0;
	}

	long long num = 1;
	if (arglen == 3) {
		g = g->Cdr();
		Node* nnum = g->Car()->Val();
		if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
			syserr("strrotateleft: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nstr->kind() != ATOM) {
			syserr("usage : <strrotateleft VAR STRINGS [NUM]>\n");
			return 0;
		}

		if (!((Atom*)nnum)->toInt(num)) {
			syserr("usage : <strrotateleft VAR STRINGS [NUM]>\n");
			return 0;
		}
		if (num < 0) {
			return -1;
		}
	}			

	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int i;
	int len = CodeLen((char*)str.c_str());
	if (len <= 0) {
		Node* env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(mka(""));
		PushStack(cx, Nil, Nil, env);
		return 1;
	}
	if (len < num) {
		num = num % len;
	}

	int j, l, p;
	for (j = 0, p = 0; j < num; j++) {
		l = CharLen(str[p]);
		if (p+l > str.length()) {
			break;
		}
		p += l;
	}
	rstr = str.substr(p) + str.substr(0, p);
			
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrSort(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strsort VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strsort: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strsort VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strsort: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strsort VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int len = CodeLen((char*)str.c_str());
	unsigned long long* lls = new unsigned long long[len]();

	int i, j, p;
	for (i = 0, p = 0; i < len; i++) {
		if (p >= (int)str.length()) {
			break;
		}
		int n = CharLen(str[p]);
		if (n <= 0) n = 1;
		if (p + n > (int)str.length()) {
			n = (int)str.length() - p;
		}
		lls[i] = 0;
		int k;
		for (k = 0; k < n; k++) {
			lls[i] <<= 8;
			lls[i] += (unsigned long long)(str[p+k] & 0xff);
		}
		p = p + n;
	}

	for (i = 0; i < len-1; i++) {
		for (j = i+1; j < len; j++) {
			if (lls[i] > lls[j]) {
				unsigned long long c = lls[i];
				lls[i] = lls[j];
				lls[j] = c;
			}
		}
	}

	for (i = 0; i < len; i++) {
		std::string nstr = "";
		for (j = 0; j < sizeof(unsigned long long); j++) {
			unsigned long long c = lls[i] % 256;
			if (c == 0) {
				break;
			}
			nstr = (char)c + nstr;
			lls[i] /= 256;
		}
		rstr += nstr;
	}

	delete [] lls;

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrSortReverse(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strsortreverse VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strsortreverse: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strsortreverse VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strsortreverse: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strsortreverse VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int len = CodeLen((char*)str.c_str());
	unsigned long long* lls = new unsigned long long[len]();

	int i, j, p;
	for (i = 0, p = 0; i < len; i++) {
		if (p >= (int)str.length()) {
			break;
		}
		int n = CharLen(str[p]);
		if (n <= 0) n = 1;
		if (p + n > (int)str.length()) {
			n = (int)str.length() - p;
		}
		lls[i] = 0;
		int k;
		for (k = 0; k < n; k++) {
			lls[i] <<= 8;
			lls[i] += (unsigned long long)(str[p+k] & 0xff);
		}
		p = p + n;
	}

	for (i = 0; i < len-1; i++) {
		for (j = i+1; j < len; j++) {
			if (lls[i] < lls[j]) {
				unsigned long long c = lls[i];
				lls[i] = lls[j];
				lls[j] = c;
			}
		}
	}

	for (i = 0; i < len; i++) {
		std::string nstr = "";
		for (j = 0; j < sizeof(unsigned long long); j++) {
			unsigned long long c = lls[i] % 256;
			if (c == 0) {
				break;
			}
			nstr = (char)c + nstr;
			lls[i] /= 256;
		}
		rstr += nstr;
	}

	delete [] lls;

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka((char*)rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}


int StrLen(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strlen VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strlen: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strlen VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strlen: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strlen VAR STRINGS>\n");
		return 0;
	}
	
	std::string str;

	((Atom*)nstr)->toString(str);

	long long len = CodeLen((char*)str.c_str());

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka(len));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrByte(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strbyte VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strbyte: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strbyte VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strbyte: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strbyte VAR STRINGS>\n");
		return 0;
	}
	
	std::string str;

	((Atom*)nstr)->toString(str);

	long long len = strlen((char*)str.c_str());

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka(len));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int StrFry(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strfry VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strfry: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strfry VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strfry: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strfry VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int len = CodeLen((char*)str.c_str());
	int slen = strlen((char*)str.c_str());

	if (len <= 0) {
		Node* env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(mka(""));
		PushStack(cx, Nil, Nil, env);
		return 1;
	}
	std::vector<long long> buf(len);
	
	int i, j, rd;
	for (i = j = 0; i < len; i++) {
		if (j >= slen) {
			break;
		}
		
		int l = CharLen(str[j]);
		int k;
		long long shift = 1;
		buf[i] = 0;
		for (k=0; (k < l) && (j+k < slen); k++) {
			buf[i] = buf[i] + ((int)str[j+k] & 0xff) * shift;
			shift = shift * 256;
		}
		j = j + l;
	}

	for (i = 0; i < len; i++) {
#ifndef __MINGW32__
		rd = random();
#else
		rd = rand();
#endif /* __MINGW32__ */
		rd = rd % len;

		long long tmp = buf[i];
		buf[i] = buf[rd];
		buf[rd] = tmp;
	}

	for (i = 0; i < len; i++) {
		int k;
		while(buf[i] != 0) {
			rstr += (char)(buf[i] & 0xff);
			buf[i] = buf[i] / 256;
		}
	}
	
	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka(rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}


int StrDelcntl(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 2) {
		syserr("usage : <strdelcntl VAR STRINGS>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("strdelcntl: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <strdelcntl VAR STRINGS>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nstr = g->Car()->Val();
	if ((rn = FuncArg(cx, nstr, goalscar, module)) <= 0) {
		syserr("strdelcntl: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nstr->kind() != ATOM) {
		syserr("usage : <strdelcntl VAR STRINGS>\n");
		return 0;
	}
	
	std::string str, rstr="";

	((Atom*)nstr)->toString(str);

	int len = CodeLen((char*)str.c_str());
	int slen = strlen((char*)str.c_str());

	int i, j, rd;
	for (i = j = 0; i < len; i++) {
		if (j >= slen) {
			break;
		}
		
		int l = CharLen(str[j]);
		if (l <= 0) l = 1;
		if (j + l > slen) l = slen - j;
		if ((l != 1) || (str[j] >= ' ')) {
			int k;
			for (k=0; k < l; k++) {
				rstr += str[j+k];
			}
		}
		j = j + l;
	}

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(mka(rstr.c_str()));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int Seq(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 3) {
		syserr("usage : <seq VAR INIT LAST>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("seq: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <seq VAR INIT LAST>\n");
		return 0;
	}

	g = g->Cdr();
	Node* ninit = g->Car()->Val();
	if ((rn = FuncArg(cx, ninit, goalscar, module)) <= 0) {
		syserr("seq: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (ninit->kind() != ATOM) {
		syserr("usage : <seq VAR INIT LAST>\n");
		return 0;
	}
	
	g = g->Cdr();
	Node* nlast = g->Car()->Val();
	if ((rn = FuncArg(cx, nlast, goalscar, module)) <= 0) {
		syserr("seq: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nlast->kind() != ATOM) {
		syserr("usage : <seq VAR INIT LAST>\n");
		return 0;
	}
	
	long long init, last;

	if (!((Atom*)ninit)->toInt(init) || !((Atom*)nlast)->toInt(last)) {
		syserr("usage : <seq VAR INIT LAST>\n");
		return 0;
	}
	unsigned long long span;
	if (init < last) {
		span = (unsigned long long)last - (unsigned long long)init;
	} else {
		span = (unsigned long long)init - (unsigned long long)last;
	}
	if (span > 1000000ULL) {
		syserr("seq : range is too large\n");
		return 0;
	}

	Node* n = MkList(mka(last));
	long long count = (long long)span;
	long long i;
	for (i = 1; i <= count; i++) {
		if (init < last) {
			n = Cons(mka(last - i), n);
		} else {
			n = Cons(mka(last + i), n);
		}
	}

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(n);

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int Padding(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 3) {
		syserr("usage : <padding VAR NUM ITEM>\n");

		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("padding: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <padding VAR NUM ITEM>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nnum = g->Car()->Val();
	if ((rn = FuncArg(cx, nnum, goalscar, module)) <= 0) {
		syserr("padding: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nnum->kind() != ATOM) {
		syserr("usage : <padding VAR NUM ITEM>\n");

		return 0;
	}

	long long num;
	if (!((Atom*)(nnum->Car()))->toInt(num)) {
		syserr("usage : <padding VAR NUM ITEM>\n");

		return 0;
	}

	g = g->Cdr();
	Node* nitem = g->Car()->Val();
	if ((rn = FuncArg(cx, nitem, goalscar, module)) <= 0) {
		syserr("padding: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* n = Nil;
	long long i;

	for (i = 0; i < num; i++) {
		n = Cons(nitem, n);
	}

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(n);

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int EqOR(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 1) {
		syserr("usage : <EqOr COMPARISON_VAL VAL1 VAL2 ...>\n");
		return 0;
	}
	
	Node* g    = goalscar->Cdr()->Val();
	Node* nval = g->Car()->Val();
	Node* nvals= g->Cdr()->Val();

	int rn;

	Node* np;
	for (np = nvals->Car(); nvals->kind() != ATOM; 
				nvals = nvals->Cdr(), np = nvals->Car()) {
		Node* env = Nil->Cons(Nil);
		if (Unification(nval, np, env, cx)) {
			PushStack(cx, Nil, Nil, env);
			return 1;
		}
	} 
	return -1;
}

int Switch(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 1) {
		syserr("usage : <switch COMPARISON_VAL VAL1 PRED1 VAL2 PRED2 ...>\n");
		return 0;
	}
	
	Node* g    = goalscar->Cdr()->Val();
	Node* nval = g->Car()->Val();
	Node* nvals= g->Cdr()->Val();

	int rn;

	Node* np;
	Node* npred;
	for (np = nvals->Car(); nvals->kind() != ATOM; 
			nvals = nvals->Cdr()->Cdr(), np = nvals->Car()) {
		Node* env = Nil->Cons(Nil);
		if (Unification(nval, np, env, cx)) {
			PushStack(cx, Nil, Nil, env);

			npred = nvals->Cdr()->Car();

			Context* cx2 = new Context(cx->module, cx->modulename);
			cx2->inherit = cx->inherit;
			cx2->ioin = cx->ioin;
			cx2->ioout = cx->ioout;
			cx2->tokenflag = cx->tokenflag;

			cxpush(cx2, goalscar);
			cxpush(cx2, npred);

			if ((rn=Unify(cx2, npred, cx->module))>0) {
				cx->Merge(cx2);

				cxpop(cx2);
				cxpop(cx2);
				delete cx2;
				cx2 = 0;

				return rn;
			} else {
				cxpop(cx2);
				cxpop(cx2);
				delete cx2;
				cx2 = 0;

				return rn;
			}
		}
	} 
	return -1;
}

int DoAppend(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 3) {
		syserr("usage : <append VAR LIST1 LIST2>\n");
		return 0;
	}

	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("append: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <append VAR LIST1 LIST2>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nlist1 = g->Car()->Val();
	if ((rn = FuncArg(cx, nlist1, goalscar, module)) <= 0) {
		syserr("append: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((nlist1->kind() != LIST) && (nlist1 != Nil)) {
		syserr("usage : <append VAR LIST1 LIST2>\n");
		return 0;
	}

	g = g->Cdr();
	Node* nlist2 = g->Car()->Val();
	if ((rn = FuncArg(cx, nlist2, goalscar, module)) <= 0) {
		syserr("append: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((nlist2->kind() != LIST) && (nlist2 != Nil)) {
		syserr("usage : <append VAR LIST1 LIST2>\n");
		return 0;
	}

	Node* n = Append(nlist1, nlist2);

	Node* env = Nil->Cons(Nil);
	 
	SetEnv(env, nvar);

	((Undef*)nvar)->Set(n);

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int CheckObj(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr()->Val();
	int	arglen = ListLength(g);

	if (arglen != 1) {
		syserr("usage : <checkObj OBJECTNAME>\n");
		return 0;
	}

	Node* nobj = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nobj, goalscar, module)) <= 0) {
		syserr("checkObj: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nobj->kind() != ATOM) {
		return -1;
	}

	Node* md;
	Node* nvar = MkPred(nobj);
	for (md = Module->Car(); md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			return 1;
		}
	}

	return -1;
}

