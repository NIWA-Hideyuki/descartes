/*
 * built-in program copyright (C) 2009 - 2026 H.Niwa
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

#include <errno.h>
#include <setjmp.h>
#include <sys/time.h>
#include <math.h>
#include <libgen.h>
#include <setjmp.h>
#include <string.h>

#ifndef __CYGWIN__
#ifndef __MINGW32__ 
#include <wait.h>
#endif /* __MINGW32__ */
#endif /* __CYGWIN__ */
#ifndef __MINGW32__
#include <sys/wait.h>
#else
#include <process.h>
#endif /* __MINGW32__ */


#ifndef __MINGW32__ 

#ifdef HAVE_LIBREADLINE
#include <readline/readline.h>
#include <readline/history.h>
#endif /* HAVE_LIBREADLINE */

#endif /* __MINGW32__ */

#include <string>
#include <complex>

#include "syserr.h"

#include "checkreserved.h"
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
#include "ncurlib.h"
#include "compiler.h"
#include "lib_include.h"
#include "opcall.h"
#include "server.h"
#include "client.h"
#include "proc.h"

#define MAXPATHLEN 4096


extern int TraceFlag;
extern jmp_buf program_jb;

int incflag = 0;

extern void PushStack(Context* cx, Node* goals, Node* md, Node* env);
extern int PopStack(Context* cx, Node* &goals, Node* &md, Node* &env);

extern FILE* MksTemp(char* templ);

extern int BreakFlag;
extern int ThrowFlag;

int ListLength(Node* n);

int Eval(Context* cx, Node* goalscar, List* module);
int x(Context* cx, Node* goalscar, List* module);
int xex(Context* cx, Node* goalscar, List* module);
int Nop(Context* cx, Node* goalscar, List* module);
int IncludeSub(Context* cx, Node* goalscar, List* module, char* libname);
int Include(Context* cx, Node* goalscar, List* module);
int Load(Context* cx, Node* goalscar, List* module);
int Save(Context* cx, Node* goalscar, List* module);
int Editor(Context* cx, Node* goalscar, List* module);
int ChDir(Context* cx, Node* goalscar, List* module);
int GetPwd(Context* cx, Node* goalscar, List* module);
int Dir(Context* cx, Node* goalscar, List* module);
int Plist(Context* cx, Node* goalscar, List* module);
int Quit(Context* cx, Node* goalscar, List* module);
int Exit(Context* cx, Node* goalscar, List* module);
int DoNew(Context* cx, Node* goalscar, List* module);

int Quote(Context* cx, Node* goalscar, List* module);

extern int Format(Context* cx, Node* goalscar, List* module);
int EscSeq(Context* cx, Node* goalscar, List* module);
int Printf(Context* cx, Node* goalscar, List* module);
int PrintList(Context* cx, Node* goalscar, List* module);
int PrintListNL(Context* cx, Node* goalscar, List* module);
int Warn(Context* cx, Node* goalscar, List* module);

int GetModule(Context* cx, Node* goalscar, List* module);
int DoUnify(Context* cx, Node* goalscar, List* module);
int Catch(Context* cx, Node* goalscar, List* module);
int Catch_SIGINT(Context* cx, Node* goalscar, List* module);
int EventThrow(Node* ev);
int Throw(Context* cx, Node* goalscar, List* module);
int TimeOut(Context* cx, Node* goalscar, List* module);
int DoLoop(Context* cx, Node* goalscar, List* module);
int DoOrPred(Context* cx, Node* goalscar, List* module);
int DoAlt(Context* cx, Node* goalscar, List* module);
int DoNot(Context* cx, Node* goalscar, List* module);
int DoFor(Context* cx, Node* goalscar, List* module);
int DoForeach(Context* cx, Node* goalscar, List* module);
int DoFirstFor(Context* cx, Node* goalscar, List* module);
int DoFirstForeach(Context* cx, Node* goalscar, List* module);
int DoFindAll(Context* cx, Node* goalscar, List* module);

int DoAsserta(Context* cx, Node* goalscar, List* module);
int DoAssertz(Context* cx, Node* goalscar, List* module);
int DoRetract(Context* cx, Node* goalscar, List* module);
int DoRetractPred(Context* cx, Node* goalscar, List* module);


int ObjCloneObj(Node* nobj, Node* nbase, Node* module);
int ObjSetMethoda(Node* nobj, Node* npred, Node* module);
int ObjSetMethodz(Node* nobj, Node* npred, Node* module);
int ObjDelMethoda(Node* nobj, Node* npred, Node* module);
int ObjDelMethodz(Node* nobj, Node* npred, Node* module);


int DoNewObj(Context* cx, Node* goalscar, List* module);
int DoCloneObj(Context* cx, Node* goalscar, List* module);
int DoDelObj(Context* cx, Node* goalscar, List* module);
int DoSetMethoda(Context* cx, Node* goalscar, List* module);
int DoSetMethodz(Context* cx, Node* goalscar, List* module);
int DoDelMethoda(Context* cx, Node* goalscar, List* module);
int DoDelMethodz(Context* cx, Node* goalscar, List* module);
int Self(Context* cx, Node* goalscar, List* module);
int Super(Context* cx, Node* goalscar, List* module);

int DoSetVar(Context* cx, Node* goalscar, List* module);
int DoSetArray(Context* cx, Node* goalscar, List* module);
int DoDelVar(Context* cx, Node* goalscar, List* module);
int DoDelArray(Context* cx, Node* goalscar, List* module);

int ObjSetVar(Node* nobj, Node* nvar, Node* val, List* module);
int ObjDelVar(Node* nobj, Node* nvar, List* module);
int ObjSetArray(Node* nobj, Node* nvar, Node* val, Node* index, List* module);
int ObjDelArray(Node* nobj, Node* nvar, Node* index, List* module);

extern int dois(Context* cx, Node* n, List* module);
extern int eq(Context* cx, Node* n, List* module);
extern int noteq(Context* cx, Node* n, List* module);

int Tron();
int Troff();

#ifndef __MINGW32__ 
int CmdExec(const char* arg0, const char* arg1)
{
	int rc;
	int st = 0;
	
	rc = fork();
	if (rc < 0) {
		syserr("CmdExec : %s %s \n", arg0, arg1);
		return 0;
	} else if (rc > 0) {
		wait(&st);
		return WEXITSTATUS(st) == 0;
	} else {
		execlp(arg0, arg0, arg1, NULL);
		return 0;
	}
}

int CmdExec(const char* arg0)
{
	int rc;
	int st = 0;
	
	rc = fork();
	if (rc < 0) {
		syserr("CmdExec : %s \n", arg0);
		return 0;
	} else if (rc > 0) {
		wait(&st);
		return WEXITSTATUS(st) == 0;
	} else {
		execlp(arg0, arg0, NULL);
		return 0;
	}
}
#endif

#ifdef __CYGWIN__
int FNameCheck(char* buf)
{
	int	i;
	for (i = 0; buf[i] != 0; i++) {
		unsigned char c = (unsigned char)buf[i];
		if ((c >= 0x80) ||
		    ((c >= 'a') && (c <= 'z')) ||
		    ((c >= 'A') && (c <= 'Z')) ||
		    ((c >= '0') && (c <= '9')) ||
		    (c == '.') || (c == '_') || (c == '-') ||
		    (c == '/') || (c == '\\') || (c == ':')) {
			continue;
		}
		return 0;
	}
	return 1;
}

#endif

#ifdef __MINGW32__
int FNameCheck(char* buf)
{
	int	i;
	for (i = 0; buf[i] != 0; i++) {
		unsigned char c = (unsigned char)buf[i];
		if ((c >= 0x80) ||
		    ((c >= 'a') && (c <= 'z')) ||
		    ((c >= 'A') && (c <= 'Z')) ||
		    ((c >= '0') && (c <= '9')) ||
		    (c == '.') || (c == '_') || (c == '-') ||
		    (c == '/') || (c == '\\') || (c == ':')) {
			continue;
		}
		return 0;
	}
	return 1;
}

int CmdExec(const char* arg0, const char* arg1)
{
	intptr_t r = _spawnlp(_P_WAIT, arg0, arg0, arg1, (const char*)NULL);

	return r == 0;
}

int CmdExec(const char* arg0)
{
	intptr_t r = _spawnlp(_P_WAIT, arg0, arg0, (const char*)NULL);

	return r == 0;
}

#endif


const char* tmppath;

void GetTmpPath()
{
	tmppath = getenv(TMPPATH);
	if (tmppath == NULL) {
		tmppath = "/tmp";
	}
}

const char* editorpath;

void GetEditorPath()
{
	editorpath = getenv(DEDITORPATH);
	if (editorpath == NULL) {
		editorpath = getenv(EDITORPATH);
		if (editorpath == NULL) {
#ifndef __MINGW32__
			editorpath = "vi";
#else
			editorpath = "notepad";
#endif
		}
	}
}


int ListLength(Node* n)
{
	int	i;

	if ((n->kind() != LIST) && (n->kind() != PRED)) {
		return 0;
	}

	for (i = 0; n->kind() != ATOM; i++, n=n->Cdr()) 
		;

	return i;
}


int builtin(Context* cx, Node* goalscar, Node* &goalscdr, 
				Node* &goals, List* module, int& r)
{
	if (goalscar->Val()->Car()->kind() == ATOM) {
		std::string	s;
		((Atom*)(goalscar->Val()->Car()))->toString(s);
		if (s == "help") {
			r = Help(cx, goalscar, module);
			return 1;
		} else if (s == "opcall") {
			r = OpCall(cx, goalscar, module);
			return 1;
		} else if (s == "module") {
			r = GetModule(cx, goalscar, module);
			return 1;
		} else if (s == "list") {
			r = Plist(cx, goalscar, module);
			return 1;
		} else if (s == "bye") {
			r = Quit(cx, goalscar, module);
			return 1;
		} else if (s == "quit") {
			r = Quit(cx, goalscar, module);
			return 1;
		} else if (s == "exit") {
			r = Exit(cx, goalscar, module);
			return 1;
		} else if (s == "new") {
			r = DoNew(cx, goalscar, module);
			return 1;
		} else if (s == "eval") {
			r = Eval(cx, goalscar, module);
			return 1;
		} else if (s == "x") {
			r = x(cx, goalscar, module);
			return 1;
		} else if (s == "nop") {
			r = Nop(cx, goalscar, module);
			return 1;
		} else if (s == "print") {
			WriteNl(cx, goalscar, module);
			r = 1;
			return 1;
		} else if (s == "printf") {
			r = Printf(cx, goalscar, module);
			return 1;
		} else if (s == "printlist") {
			r = PrintList(cx, goalscar, module);
			return 1;
		} else if (s == "printlistnl") {
			r = PrintListNL(cx, goalscar, module);
			return 1;
		} else if (s == "is") {
			r = dois(cx, goalscar, module);
			return 1;
		} else if (s == "eq") {
			r = eq(cx, goalscar, module);
			return 1;
		} else if (s == "noteq") {
			r = noteq(cx, goalscar, module);
			return 1;
		} else if (s == "warn") {
			r = Warn(cx, goalscar, module);
			return 1;
		} else if (s == "include") {
			r = Include(cx, goalscar, module);
			return 1;
		} else if (s == "load") {
			r = Load(cx, goalscar, module);
			return 1;
		} else if (s == "save") {
			r = Save(cx, goalscar, module);
			return 1;
		} else if (s == "edit") {
			r = Editor(cx, goalscar, module);
			return 1;
		} else if (s == "cd") {
			r = ChDir(cx, goalscar, module);
			return 1;
		} else if (s == "pwd") {
			r = GetPwd(cx, goalscar, module);
			return 1;
		} else if (s == "dir") {
			r = Dir(cx, goalscar, module);
			return 1;
		} else if (s == "ls") {
			r = Dir(cx, goalscar, module);
			return 1;
		} else if (s == "quote") {
			r = Quote(cx, goalscar, module);
			return 1;
		} else if (s == "%") {
			r = Format(cx, goalscar, module);
			return 1;
		} else if (s == "\\") {
			r = EscSeq(cx, goalscar, module);
			return 1;
		} else if (s == "obj") {
			r = DoUnify(cx, goalscar, module);
			return 1;
		} else if (s == "unify") {
			r = DoUnify(cx, goalscar, module);
			return 1;
		} else if (s == "catch") {
			r = Catch(cx, goalscar, module);
			return 1;
		} else if (s == "catch_sigint") {
			r = Catch_SIGINT(cx, goalscar, module);
			return 1;
		} else if (s == "throw") {
			r = Throw(cx, goalscar, module);
			return 1;
		} else if (s == "timeout") {
			r = TimeOut(cx, goalscar, module);
			return 1;
		} else if (s == "loop") {
			r = DoLoop(cx, goalscar, module);
			return 1;
		} else if (s == "alt") {
			r = DoAlt(cx, goalscar, module);
			return 1;
		} else if (s == "for") {
			r = DoFor(cx, goalscar, module);
			return 1;
		} else if (s == "foreach") {
			r = DoForeach(cx, goalscar, module);
			return 1;
		} else if (s == "firstfor") {
			r = DoFirstFor(cx, goalscar, module);
			return 1;
		} else if (s == "firstforeach") {
			r = DoFirstForeach(cx, goalscar, module);
			return 1;
		} else if (s == "map") {
			r = DoForeach(cx, goalscar, module);
			return 1;
		} else if (s == "findall") {
			r = DoFindAll(cx, goalscar, module);
			return 1;
		} else if (s == "or") {
			r = DoOrPred(cx, goalscar, module);
			return 1;
		} else if (s == "not") {
			r = DoNot(cx, goalscar, module);
			return 1;
		} else if (s == "tron") {
			r = Tron();
			return 1;
		} else if (s == "troff") {
			r = Troff();
			return 1;
		} else if (s == "let") {
			r = int_let(cx, goalscar, module);
			return 1;
		} else if (s == "letf") {
			r = float_let(cx, goalscar, module);
			return 1;
		} else if (s == "letc") {
			r = complex_let(cx, goalscar, module);
			return 1;
		} else if (s == "rpnf") {
			r = float_rpn(cx, goalscar, module);
			return 1;
		} else if (s == "rpnc") {
			r = complex_rpn(cx, goalscar, module);
			return 1;
		} else if (s == "rpn") {
			r = int_rpn(cx, goalscar, module);
			return 1;
		} else if (s == "func") {
			r = Func(cx, goalscar, module);
			return 1;
		} else if (s == "f") {
			r = Func(cx, goalscar, module);
			return 1;
		} else if (s == "comparef") {
			r = float_compare(cx, goalscar, module);
			return 1;
		} else if (s == "compare") {
			r = int_compare(cx, goalscar, module);
			return 1;
		} else if (s == "TOKEN") {
			r = token(cx, goalscar, goalscdr, goals, module);
			return 1;
		} else if (s == "SKIPSPACE") {
			tokenSkipSpace(cx);
			r = 1;
			return 1;
		} else if (s == "C") {
			r = tokenC(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "N") {
			r = tokenN(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "A") {
			r = tokenA(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "AN") {
			r = tokenAN(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "^") {
			r = tokenLineHead(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "$") {
			r = tokenLineEnd(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "CR") {
			r = tokenCR(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "CNTL") {
			r = tokenCNTL(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "EOF") {
			r = tokenEof(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "SPACE") {
			r = tokenSpace(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "PUNCT") {
			r = tokenPunct(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "STRINGS") {
			r = tokenStrings(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "WORD") {
			r = tokenWORD(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NUM") {
			r = tokenNum(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "SNUM") {
			r = tokenSNum(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "FNUM") {
			r = tokenFNum(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "SFNUM") {
			r = tokenSFNum(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "ID") {
			r = tokenID(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "RANGE") {
			r = tokenRange(cx, goalscar, goalscdr, goals, module);
			return 1;
		} else if (s == "NONRANGE") {
			r = tokenNonRange(cx, goalscar, goalscdr, goals, module);
			return 1;
		} else if (s == "GETTOKEN") {
			r = tokenGettoken(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "SKIP") {
			r = tokenSkip(cx, goalscar, goalscdr, goals, module);
			return 1;
		} else if (s == "SKIPCR") {
			r = tokenSkipCR(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NULLLINE") {
			r = tokenNullLine(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NEXTCHAR") {
			r = tokenNextChar(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NEXTSTR") {
			r = tokenNextStr(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NOTNEXTSTR") {
			r = tokenNotNextStr(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NEXTSYNTAX") {
			r = tokenNextSyntax(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NOTNEXTSYNTAX") {
			r = tokenNotNextSyntax(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "INDENT") {
			r = tokenCountIndent(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "NEXTINDENT") {
			r = tokenNextIndent(cx, goalscar, goalscdr, goals);
			return 1;
		} else if (s == "asserta") {
			r = DoAsserta(cx, goalscar, module);
			return 1;
		} else if (s == "assertz") {
			r = DoAssertz(cx, goalscar, module);
			return 1;
		} else if (s == "assert") {
			r = DoAsserta(cx, goalscar, module);
			return 1;
		} else if (s == "erase") {
			r = DoRetract(cx, goalscar, module);
			return 1;
		} else if (s == "retract") {
			r = DoRetract(cx, goalscar, module);
			return 1;
		} else if (s == "retractpred") {
			r = DoRetractPred(cx, goalscar, module);
			return 1;
		} else if (s == "newObj") {
			r = DoNewObj(cx, goalscar, module);
			return 1;
		} else if (s == "cloneObj") {
			r = DoCloneObj(cx, goalscar, module);
			return 1;
		} else if (s == "delObj") {
			r = DoDelObj(cx, goalscar, module);
			return 1;
		} else if (s == "objName") {
			r = Self(cx, goalscar, module);
			return 1;
		} else if (s == "self") {
			r = Self(cx, goalscar, module);
			return 1;
		} else if (s == "super") {
			r = Super(cx, goalscar, module);
			return 1;
		} else if (s == "setVar") {
			r = DoSetVar(cx, goalscar, module);
			return 1;
		} else if (s == "setArray") {
			r = DoSetArray(cx, goalscar, module);
			return 1;
		} else if (s == "delVar") {
			r = DoDelVar(cx, goalscar, module);
			return 1;
		} else if (s == "delArray") {
			r = DoDelArray(cx, goalscar, module);
			return 1;
		} else if (s == "newproc") {
			r = NewProc(cx, goalscar, module);
			return 1;
		} else if (s == "eachproc") {
			r = EachProc(cx, goalscar, module);
			return 1;
		} else if (s == "firstnewproc") {
			r = FirstNewProc(cx, goalscar, module);
			return 1;
		} else if (s == "firsteachproc") {
			r = FirstEachProc(cx, goalscar, module);
			return 1;
		}
	}
	r = -1;
	return 0;
}


int Eval(Context* cx, Node* goalscar, List* module)
{
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <eval> \n");
		return 0;
	}
	
	extern FILE* RdFp;
	FILE* fdsave = RdFp;
	RdFp = cx->ioin;

	cxpush(cx, Module);

	jmp_buf savejb;
	memcpy(&savejb, &program_jb, sizeof(jmp_buf));
	
	extern  int     NwccMain();	
	NwccMain();

	memcpy(&program_jb, &savejb, sizeof(jmp_buf));
	
	cxpop(cx);

	RdFp = fdsave;
	return 1;
}

int x(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) < 1) {
		syserr("usage : <x <PRED> ...> \n");
		return 0;
	}

	Node* env = Nil->Cons(Nil);

	PushStack(cx, goalscar, module, env);
	
	return 1;
}

int xex(Context* cx, Node* goalscar, List* module)
{
	if (TraceFlag) {
		PrintNode("x : ", goalscar);
	}
	
	Context* cx2 = new Context(module, cx->modulename);
	cx2->inherit = cx->inherit;
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;

	cxpush(cx2, goalscar);
	cxpush(cx2, module);
	int rn=Unify(cx2, goalscar, module);

	cxpop(cx2);
	cxpop(cx2);
	delete cx2;
	cx2 = 0;

	if (rn == 0) {
		return 0;
	}
				
	return -1;
}

int Nop(Context* cx, Node* goalscar, List* module)
{
	return 1;
}

int IncludeSub(Context* cx, Node* goalscar, List* module, char* libname)
{
	std::string sfile = libname;
	FILE* fd;

	GetLibPath();

	char* dfile = strdup((char*)sfile.c_str());
	char* bfile = strdup((char*)sfile.c_str());
	char* dname = dirname(dfile);
	char* bname = basename(bfile);
	int dircur = ((dname[0] == '.') && (dname[1] == 0));
	int shortfile = (sfile.length() < 2) || (sfile.c_str()[1] != '/');
	free(dfile);
	free(bfile);

	if (dircur && shortfile) {
		Node* nd;
		fd = NULL;

		if (dlibpathnode == Nil) {
			fd = fopen(sfile.c_str(), "rb");
		} else {			
			for (nd = dlibpathnode; nd != Nil; nd=nd->Cdr()) {
				std::string s = "";

				if (nd->Car()->kind() != ATOM) {
					continue;
				}

				((Atom*)(nd->Car()))->toString(s);
#ifndef __MINGW32__
				s = s + "/" + sfile;
#else
				s = s + "\\" + sfile;
#endif

				fd = fopen(s.c_str(), "rb");
				if (fd != NULL) {
					break;
				}
			}
		}
	} else {
		fd = fopen(sfile.c_str(), "rb");
	}

	char* fname = NULL;
	if (fd == NULL) {
		fd = lib_include((char*)sfile.c_str(), fname);
		if (fd == NULL) {
			printf("include : file name : %s \n", libname);
			printf("include : Can not open include file \n");
			return 0;
		}
	}

	extern FILE* RdFp;
	FILE* fdsave = RdFp;
	RdFp = fd;

	List* modulesave = Module;
	Module = (List*)Nil->Cons(Nil);

	cxpush(cx, Module);
	cxpush(cx, modulesave);

	jmp_buf savejb;
	memcpy(&savejb, &program_jb, sizeof(jmp_buf));

	extern  int     NwccMain();	
	NwccMain();

	memcpy(&program_jb, &savejb, sizeof(jmp_buf));

	cxpop(cx);
	cxpop(cx);

	Assert(modulesave, MkList(MkPred(Cons(MkPred(mka(libname)), Module->Car()))));
	Module = modulesave;
	fclose(fd);
	RdFp = fdsave;

	if (fname != NULL) {
		unlink(fname);
		free(fname);
		fname = NULL;
	}
		
	incflag = 1;
	return 1;
	
}

int Include(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <include OBJ-FILE> or <include MODULE-NAME> \n");
		return 0;
	}

	Node* nname = g->Car()->Val();

	int rn;

	if ((rn = FuncArg(cx, nname, goalscar, module)) <= 0) {
		syserr("include: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nname->kind() != ATOM) {
		syserr("include : name argument of args should be a atom. \n");
		return 0;
	}

	std::string sfile;
	((Atom*)nname)->toString(sfile);

	return IncludeSub(cx, goalscar, module, (char*)sfile.c_str());
}

int Load(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <load OBJ-FILE> or <load MODULE-NAME> \n");
		return 0;
	}

	Node* nname = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nname, goalscar, module)) <= 0) {
		syserr("load: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nname->kind() != ATOM) {
		syserr("load : name argument of args should be a atom. \n");
		return 0;
	}

	std::string sfile;
	((Atom*)nname)->toString(sfile);

	FILE* fd;

	GetLibPath();

	char* dfile = strdup((char*)sfile.c_str());
	char* bfile = strdup((char*)sfile.c_str());
	char* dname = dirname(dfile);
	char* bname = basename(bfile);
	int dircur = ((dname[0] == '.') && (dname[1] == 0));
	int shortfile = (sfile.length() < 2) || (sfile.c_str()[1] != '/');
	free(dfile);
	free(bfile);

	if (dircur && shortfile) {
		Node* nd;
		fd = NULL;

		if (dlibpathnode == Nil) {
			fd = fopen(sfile.c_str(), "rb");
		} else {			
			for (nd = dlibpathnode; nd != Nil; nd=nd->Cdr()) {
				std::string s = "";

				if (nd->Car()->kind() != ATOM) {
					continue;
				}

				((Atom*)(nd->Car()))->toString(s);
#ifndef __MINGW32__
				s = s + "/" + sfile;
#else
				s = s + "\\" + sfile;
#endif

				fd = fopen(s.c_str(), "rb");
				if (fd != NULL) {
					break;
				}
			}
		}
	} else {
		fd = fopen(sfile.c_str(), "rb");
	}
	if (fd == NULL) {
		PrintNode("load : file name : ", nname);
		printf("load : Can not open load file \n");
		return 0;
	}

	extern FILE* RdFp;
	FILE* fdsave = RdFp;
	RdFp = fd;

	cxpush(cx, Module);

	jmp_buf savejb;
	memcpy(&savejb, &program_jb, sizeof(jmp_buf));
	
	extern  int     NwccMain();	
	NwccMain();

	memcpy(&program_jb, &savejb, sizeof(jmp_buf));

	cxpop(cx);

	fclose(fd);
	RdFp = fdsave;

	incflag = 1;
	
	return 1;
	
}

int Save(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <save OBJ-FILE> or <save MODULE-NAME> \n");
		return 0;
	}

	Node* nname = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nname, goalscar, module)) <= 0) {
		syserr("save: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nname->kind() != ATOM) {
		syserr("save : name argument of args should be a atom. \n");
		return 0;
	}

	std::string sfile;
	((Atom*)nname)->toString(sfile);

	FILE* fd;

	GetLibPath();

	char* dfile = strdup((char*)sfile.c_str());
	char* bfile = strdup((char*)sfile.c_str());
	char* dname = dirname(dfile);
	char* bname = basename(bfile);
	free(dfile);
	free(bfile);

	fd = fopen(sfile.c_str(), "w");
	if (fd == NULL) {
		PrintNode("save : file name : ", nname);
		printf("save : Can not open save file \n");
		return 0;
	}

	printstrflag = 1;

	FILE* fdsave = cx->ioout;
//	cx->ioout = fd;
	
//	Module->print(fd);

	PPmodule(Module, fd);fprintf(fd, "\n");


	cx->ioout = fdsave;
	
	printstrflag = 0;

	fclose(fd);

	incflag = 1;
	
	return 1;
	
}

int Editor(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <edit FILE-NAME>  \n");
		return 0;
	}

	Node* nname = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nname, goalscar, module)) <= 0) {
		syserr("editor: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nname->kind() != ATOM) {
		syserr("editor : name argument of args should be a atom. \n");
		return 0;
	}

	std::string sfile;
	((Atom*)nname)->toString(sfile);

#if defined(__MINGW32__) || defined(__CYGWIN__)
	// file name check 
	char* sp = (char*)malloc(sfile.length()+1);
	strcpy(sp, sfile.c_str());

	int rf = FNameCheck(sp);

	sfile = sp;
	free(sp);

	if (!rf) {
		syserr("editor: error : file name check. \n");
		return 0;
	}

#endif

	// a file name starting with '-' would be taken as an editor option
	if (!sfile.empty() && (sfile[0] == '-')) {
		sfile = "./" + sfile;
	}

	if (!CmdExec(editorpath, (char*)sfile.c_str())) {
		syserr("editor: error : editor could not be execed. \n");
		return 0;
	}

#if 0	
	FILE* fd;

	GetLibPath();

	char* dfile = strdup((char*)sfile.c_str());
	char* bfile = strdup((char*)sfile.c_str());
	char* dname = dirname(dfile);
	char* bname = basename(bfile);
	int dircur = ((dname[0] == '.') && (dname[1] == 0));
	int shortfile = (sfile.length() < 2) || (sfile.c_str()[1] != '/');
	free(dfile);
	free(bfile);

	if (dircur && shortfile) {
		Node* nd;
		fd = NULL;

		if (dlibpathnode == Nil) {
			fd = fopen(sfile.c_str(), "rb");
		} else {			
			for (nd = dlibpathnode; nd != Nil; nd=nd->Cdr()) {
				std::string s = "";

				if (nd->Car()->kind() != ATOM) {
					continue;
				}

				((Atom*)(nd->Car()))->toString(s);
#ifndef __MINGW32__
				s = s + "/" + sfile;
#else
				s = s + "\\" + sfile;
#endif

				fd = fopen(s.c_str(), "rb");
				if (fd != NULL) {
					break;
				}
			}
		}
	} else {
		fd = fopen(sfile.c_str(), "rb");
	}
	if (fd == NULL) {
		PrintNode("editor : file name : ", nname);
		syserr("editor : Can not open load file \n");
		return 0;
	}

	extern FILE* RdFp;
	FILE* fdsave = RdFp;
	RdFp = fd;

	cxpush(cx, Module);

	jmp_buf savejb;
	memcpy(&savejb, &program_jb, sizeof(jmp_buf));
	
	extern  int     NwccMain();	
	NwccMain();

	memcpy(&program_jb, &savejb, sizeof(jmp_buf));

	cxpop(cx);

	fclose(fd);
	RdFp = fdsave;

	incflag = 1;
#endif
	
	return 1;
	
}

int ChDir(Context* cx, Node* goalscar, List* module)
{
	extern int	pargc;
	extern char**	pargv;

	Node* g = goalscar->Cdr();
	if (ListLength(g) != 1) {
		syserr("usage : <cd PATH> \n");
		return 0;
	}

	Node* npath = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, npath, goalscar, module)) <= 0) {
		syserr("cd: failed in the evaluation of the argument. \n");
		return 0;
	}


	if (npath->kind() != ATOM) {
		syserr("usage : <cd PATH> \n");
		return 0;
	}

	std::string spath;
	((Atom*)npath)->toString(spath);

	int r = chdir(spath.c_str());
	if (r != 0) {
		syserr("cd: could not be changed directory. \n");
		return 0;
	}
	return 1;
	
}

int GetPwd(Context* cx, Node* goalscar, List* module)
{
	extern int	pargc;
	extern char**	pargv;

	Node* g = goalscar->Cdr();
	int len = ListLength(g);
	if ((len != 0) && (len != 1)) {
		syserr("usage : <pwd [VAR]> \n");
		return 0;
	}

	Node* nvar;
	if (len == 1) {
		nvar = g->Car()->Val();

		int rn;

		if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
			syserr("pwd: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nvar->kind() != UNDEF) {
			syserr("pwd: argument of args should be a variable. ");
			return 0;
		}
	}

	Node*	npwd = Nil;

	extern char* GetCwd();
	
	char* cpwd = GetCwd();
	if (cpwd == NULL) {
		syserr("mkpred: could not be got current directory. \n");
		return 0;
	}
	
	npwd = mka(cpwd);

	free(cpwd);

	if (len == 0) {	
		PrintNode(npwd);
	} else if (len == 1) {	
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nvar);
		((Undef*)(nvar->Val()))->Set(npwd);

		PushStack(cx, Nil, Nil, env);
	}
	
	return 1;
	
}

int Dir(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <dir/ls> \n");
		return 0;
	}

#ifdef __MINGW32__
	CmdExec("dir");
#else 
	CmdExec("ls");
#endif

	return 1;
}

int Plist(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int len = ListLength(g);
	if ((len != 0) && (len != 1)) {
		syserr("usage : <list [VAR]> \n");
		return 0;
	}

	Node*	nvar;
	if (len == 1) {
		nvar = g->Car();

		int rn;

		if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
			syserr("list: failed in the evaluation of the argument. \n");
			return 0;
		}

		if (nvar->kind() != UNDEF) {
			syserr("usage : <list [VAR]> \n");
			return 0;
		}
	}
	
	if (len == 0) {
		PPmodule(cx->module);
	} else {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nvar);
		((Undef*)(nvar->Val()))->Set(cx->module);

		PushStack(cx, Nil, Nil, env);
	}
	return 1;
}


int Quit(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <quit> \n");
		return 0;
	}

#ifdef __MINGW32__
	extern char lasttemp[];
	extern FILE* lastfd;

	fclose(lastfd);
	
	unlink(lasttemp);

	lasttemp[0] = 0;
	lastfd = NULL;
#endif

	exit(0);
	return 1;
}

int Exit(Context* cx, Node* goalscar, List* module)
{

	Node* g = goalscar->Cdr();
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <exit> \n");
		return 0;
	}

	sysexit(1);
	return 1;
}


int DoNew(Context* cx, Node* goalscar, List* module)
{

	Node* g = goalscar->Cdr();
	if (goalscar->Cdr() != Nil) {
		syserr("usage : <new> \n");
		return 0;
	}

	Module = (List*)Nil->Cons(Nil);
#if 0
	IncludeSub(cx, goalscar, module, "sys");
#endif

	return 1;
}

int Quote(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <quote PRED> \n");
		return 0;
	}
	
	return 1;
}

int EscSeq(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <\\CHAR> \n");
		return 0;
	}

	Node*	n = goalscar->Cdr()->Val();
	Node*	nvar = n->Car();
	n = n->Cdr();
	Node*	nval = n->Car();

	if (nvar->kind() != UNDEF) {
		syserr("usage : <\\_ CHAR> \n");
		return 0;
	}

	if (nval->kind() != ATOM) {
		syserr("usage : <\\_ CHAR> \n");
		return 0;
	}

	std::string s;
	((Atom*)nval)->toString(s);
	
	if (s.length() != 1) {
		syserr("usage : <\\_ CHAR> \n");
		return 0;
	}

	char buf[3];

	switch(s[0]) {
	case 'a' :
		buf[0] = 0x07;
		break;
	case 'b' :
		buf[0] = 0x08;
		break;
	case 'f' :
		buf[0] = 0x0c;
		break;
	case 'n' :
		buf[0] = 0x0a;
		break;
	case 'r' :
		buf[0] = 0x0d;
		break;
	case 't' :
		buf[0] = 0x09;
		break;
	default: 
		syserr("\\ : the escape which cannot be used.\n");
		return 0;
		break;
	}
	buf[1] = 0;
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(mka(buf));

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int Printf(Context* cx, Node* goalscar, List* module)
{
	Node*	n = goalscar->Cdr()->Val();

	for ( ; n->kind() != ATOM; n=n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("printf: failed in the evaluation of the argument. \n");
			return rn;
		}

		np->print(cx->ioout);
	}
	return 1;
}

int PrintList(Context* cx, Node* goalscar, List* module)
{
	Node*	n = goalscar->Cdr()->Val();
	if (ListLength(n) != 1) {
		syserr("usage : <printlist LIST> \n");
		return 0;
	}
	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("printlist: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((n->Car()->kind() != LIST) && (n->Car() != Nil)) {
		syserr("usage : <printlist LIST> \n");
		return 0;
	}

	n->Car()->printcdr(cx->ioout);
	fprintf(cx->ioout, "\n");
	
	return 1;
}

int PrintListNL(Context* cx, Node* goalscar, List* module)
{
	Node*	n = goalscar->Cdr()->Val();
	if (ListLength(n) != 1) {
		syserr("usage : <printlistnl LIST> \n");
		return 0;
	}
	int rn;

	if ((rn = FuncArg(cx, n, goalscar, module)) <= 0) {
		syserr("printlistnl: failed in the evaluation of the argument. \n");
		return 0;
	}

	if ((n->Car()->kind() != LIST) && (n->Car() != Nil)) {
		syserr("usage : <printlistnl LIST> \n");
		return 0;
	}

	n = n->Car();

	for ( ; n->kind() != ATOM; n = n->Cdr()) {
		if (n->Car()->kind() == ATOM) {
			n->Car()->print(cx->ioout);
		} else {
			n->Car()->printcdr(cx->ioout);
		}
		fprintf(cx->ioout, "\n");
	}
	
	return 1;
}

int Warn(Context* cx, Node* goalscar, List* module)
{
	Node*	n = goalscar->Cdr()->Val();

	for ( ; n->kind() != ATOM; n=n->Cdr()) {
		int rn;
		Node* np = n->Car();
		
		if ((rn = FuncArg(cx, np, goalscar, module)) <= 0) {
			syserr("warn: failed in the evaluation of the argument. \n");
			return rn;
		}

		np->print(stderr);
	}
	fprintf(stderr, "\n");
	return 1;
}


int GetModule(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 1) {
		syserr("usage : <getmodule VAR> \n");
		return 0;
	}

	Node*	n = goalscar->Cdr()->Val();
	Node*	nvar = n->Car();
	n = n->Cdr();

	if (n != Nil) {
		syserr("usage : <getmodule VAR> \n");
		return 0;
	}

	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("getmodule: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->Val()->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nvar->Val());
		((Undef*)(nvar->Val()))->Set(cx->module);

		PushStack(cx, Nil, Nil, env);
		return 1;
	}

	syserr("usage : <getmodule VAR> \n");
	return 0;
}

int getvar(Node* var, Node* mod, Node*& val)
{
	val = Nil;

	if (mod->kind() != LIST) {
		return 0;
	}
	Node* m = (Node*)mod;

	for ( ; m->kind() != ATOM; m = m->Cdr()) {
		if (m->Car()->kind() == LIST) {
			if (m->Car()->Car()->kind() == PRED) {
				if (m->Car()->Car()->Car()->Eq(var)) {
					val = m->Car()->Car()->Cdr();
					return 1;
				}
			}
		}
	}
	return 0;
}

// <Unify module goals>
int DoUnify(Context* cx, Node* goalscar, List* module)
{
	int	rn;
	
	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <unify MODULE PRED> \nusage : <obj OBJ PRED> \n");
		return 0;
	}
	
	Node*	n = goalscar->Cdr();
	Node*	marg = n->Car()->Val();
	Node*	mname = mka("WORLD");

	if (marg->Car()->kind() == ATOM) {
		marg = MkPred(marg);
		
		if (((Atom*)marg->Car())->EqStr("self")) {
			marg = cx->modulename;
		}

		if (cx->modulename->Eq(mka("WORLD"))) {
			mname = marg;
		} else {
			mname = cx->modulename;
		}
		
		std::string argname;
		((Atom*)marg->Car())->toString(argname);

#if 1
		// sys module pred
		if (((Atom*)marg->Car())->EqStr("sys")) {
			int r = 1;
			int rt;
			Node* g = goalscar->Cdr()->Cdr();
			if (g->Car()->kind() != PRED) {
				g = g->Car();
			}
				rt = sysmodule(cx, g->Car(), Nil, Nil, 
							module, r);
				if (rt) {
					if (r>0) {
				    		if (TraceFlag) {
							PrintNode("sys module: ", goalscar->Val(), "...success");
						}
					} else {
					    if (TraceFlag) {
						if (r == 0) {
							PrintNode("sys module: ", goalscar->Val(), "...false");
						} else {	// rval == -1
							PrintNode("sys module: ", goalscar->Val(), "...unknown");
						}
					    }
					    return r;
					}
				} else {
					return -1;
				}
			return 1;
		}
#endif
		if (ListLength(goalscar->Cdr()->Cdr()->Car()) >= 4) {
			Node* g = goalscar->Cdr()->Cdr();
			if (g->Car()->Car()->kind() == ATOM) {
				std::string s;
				
				((Atom*)g->Car()->Car())->toString(s);
				
				if (s == "setArray") {
					Node* nobj = marg;
					Node* nvar = g->Car()->Cdr()->Car();
					Node* val = g->Car()->Cdr()->Cdr()->Car();
					Node* index = g->Car()->Cdr()->Cdr()->Cdr()->Car();
					int r = ObjSetArray(nobj, nvar, val, index, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <setArray ");
							nvar->print();
							printf(" ");
							val->print();
							printf(" ");
							index->print();
							printf(">...success\n");
						}
					}
					return r;
				}
			}
		}
		if (ListLength(goalscar->Cdr()->Cdr()->Car()) >= 3) {
			Node* g = goalscar->Cdr()->Cdr();
			if (g->Car()->Car()->kind() == ATOM) {
				std::string s;
				
				((Atom*)g->Car()->Car())->toString(s);
				
				if (s == "setVar") {
					Node* nobj = marg;
					Node* nvar = g->Car()->Cdr()->Car();
					Node* val  = g->Car()->Cdr()->Cdr()->Car();
					int r = ObjSetVar(nobj, nvar, val, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <setVar ");
							nvar->print();
							printf(" ");
							val->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "delArray") {
					Node* nobj = marg;
					Node* nvar  = g->Car()->Cdr()->Car();
					Node* index = g->Car()->Cdr()->Cdr()
							->Car();
					int r = ObjDelArray(nobj, nvar, index, 
								module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <delArray ");
							nvar->print();
							printf(" ");
							index->print();
							printf(">...success\n");
						}
					}
					return r;
				}
			}
		}
		if (ListLength(goalscar->Cdr()->Cdr()->Car()) >= 2) {
			Node* g = goalscar->Cdr()->Cdr();
			if (g->Car()->Car()->kind() == ATOM) {
				std::string s;

				((Atom*)g->Car()->Car())->toString(s);
				
				if (s == "addMethod") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr();
					int r = ObjSetMethoda(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <addMethod ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "addMethoda") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr();
					int r = ObjSetMethoda(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <addMethoda ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "addMethodz") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr();
					int r = ObjSetMethodz(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <addMethodz ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "delMethod") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr()->Car();
					int r = ObjDelMethoda(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <delMethod ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "delMethoda") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr()->Car();
					int r = ObjDelMethoda(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <delMethoda ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "delMethodz") {
					Node* nobj = marg;
					Node* npred = g->Car()->Cdr()->Car();
					int r = ObjDelMethodz(nobj, npred, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <delMethodz ");
							npred->print();
							printf(">...success\n");
						}
					}
					return r;
				} else if (s == "delVar") {
					Node* nobj = marg;
					Node* nvar = g->Car()->Cdr()->Car();
					int r = ObjDelVar(nobj, nvar, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <delVar ");
							nvar->print();
							printf(">...success\n");
						}
					}
					return r;
				}
			}
		}
		if (ListLength(goalscar->Cdr()->Cdr()->Car()) >= 1) {
			Node* g = goalscar->Cdr()->Cdr();
			if (g->Car()->Car()->kind() == ATOM) {
				std::string s;

				((Atom*)g->Car()->Car())->toString(s);
				
				if (s == "cloneObj") {
					Node* nobj = g->Car()->Cdr()->Car();
					Node* nbase = marg;
					int r = ObjCloneObj(nobj, nbase, module);
					if (TraceFlag) {
						if (r > 0) {
							nobj->Car()->print();
							printf(": <cloneObj ");
							nbase->print();
							printf(">...success\n");
						}
					}
					return r;
				}
			}
		}


		if (!getvar(marg, module->Car(), marg)) {
			syserr("obj/unify : cannot find obj module : %s \n", 
					argname.c_str());
			return 0;
		}

		marg = Append(Dup(marg), module->Car());
		marg = MkList(marg);
	}

	if (marg->kind() != LIST) {
		marg = MkList(marg);
	}

	List*	m = (List*)marg;
	
	n = n->Cdr();

	Node*	gl = n;

	if (gl->kind() != LIST) {
		gl = MkList(gl);
	}

	Context *cx2 = new Context(m, mname);
	cx2->inherit = cx->inherit;
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);
	cxpush(cx2, goalscar);
	cxpush(cx2, m);
	cxpush(cx2, n);
	if ((rn=Unify(cx2, gl, m))>0) {
		cx->Merge(cx2);

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		if (TraceFlag) {
			mname->Car()->print();
			printf(" : ");
			gl->Car()->print();
			printf("...success\n");
		}
	
		return rn;
	} else {
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		return rn;
	}
	return 0;
}

static Node* nthrow_val = Nil;

int Catch(Context* cx, Node* goalscar, List* module)
{
	int rn;

	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <catch VAR PRED ...> \n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car();
	if (nvar->kind() != UNDEF) {
		syserr("usage : <catch VAR PRED ...> \n");
		return 0;
	}
	
	Node* predarg = goalscar->Cdr()->Cdr();

	int save_throwflag = ThrowFlag;
	ThrowFlag = 0;

	Context* cx2 = new Context(module, cx->modulename);
	cx2->inherit = cx->inherit;
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;

	cxpush(cx2, goalscar);
	cxpush(cx2, predarg);
	cxpush(cx2, module);
	if ((rn=Unify(cx2, predarg, module))>0) {
		cx->Merge(cx2);

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		Node* env = Nil->Cons(Nil);

		SetEnv(env, nvar);
		((Undef*)(nvar->Val()))->Set(nthrow_val);

		PushStack(cx, Nil, Nil, env);
	
		nthrow_val = Nil;
		ThrowFlag = save_throwflag;
		return rn;
	} else {
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		nthrow_val = Nil;
		ThrowFlag = save_throwflag;
		return rn;
	}
}

int Catch_SIGINT(Context* cx, Node* goalscar, List* module)
{
	int rn;

	if (ListLength(goalscar->Cdr()) < 2) {
		syserr("usage : <catch_sigint VAR PRED ...> \n");
		return 0;
	}

	Node* nvar = goalscar->Cdr()->Car();
	if (nvar->kind() != UNDEF) {
		syserr("usage : <catch_sigint VAR PRED ...> \n");
		return 0;
	}
	
	Node* predarg = goalscar->Cdr()->Cdr();

	extern void set_sigint_handler_catch_sigint();
	extern void reset_sigint_handler();

	set_sigint_handler_catch_sigint();
	
	int save_throwflag = ThrowFlag;
	ThrowFlag = 0;

	Context* cx2 = new Context(module, cx->modulename);
	cx2->inherit = cx->inherit;
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;

	cxpush(cx2, goalscar);
	cxpush(cx2, predarg);
	cxpush(cx2, module);
	if ((rn=Unify(cx2, predarg, module))>0) {
		cx->Merge(cx2);

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		Node* env = Nil->Cons(Nil);

		SetEnv(env, nvar);
		((Undef*)(nvar->Val()))->Set(nthrow_val);

		PushStack(cx, Nil, Nil, env);
	
		nthrow_val = Nil;
		ThrowFlag = save_throwflag;

		//reset_sigint_handler();
		
		return rn;
	} else {
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		nthrow_val = Nil;
		ThrowFlag = save_throwflag;

		//reset_sigint_handler();
		
		return rn;
	}
}

int EventThrow(Node* ev)
{
	nthrow_val = ev;

	ThrowFlag = 1;

	return 1;
}

int Throw(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) == 2) {
		syserr("usage : <throw VAL> \n");
		return 0;
	}

	int rn;

	Node* ev = goalscar->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, ev, goalscar, module)) <= 0) {
		syserr("include: failed in the evaluation of the argument. \n");
		return 0;
	}

	return EventThrow(ev);
}

int TimeOut(Context* cx, Node* goalscar, List* module)
{
#if 1
	int	rn;
	
	if (ListLength(goalscar->Cdr()) != 2) {
		syserr("usage : <timeout TIMEOUT(usec) PRED> \n");
		return 0;
	}
	
	Node*	timearg = goalscar->Cdr()->Car();

	if ((rn = FuncArg(cx, timearg, goalscar, module)) <= 0) {
		syserr("timeout: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (timearg->kind() != ATOM) {
		syserr("usage : <timeout *TIMEOUT(usec)* PRED> \n");
		return 0;
	}
	long long tm;
	if (!((Atom*)timearg)->toInt(tm)) {
		syserr("usage : <timeout *TIMEOUT(usec)* PRED> \n");
		return 0;
	}
	if (tm < 0) {
		syserr("A negative number cannot be specified as TIMEOUT.\n");
		return 0;
	}
	
	Node*	predarg = goalscar->Cdr()->Cdr()->Car();
	if (predarg->kind() != PRED) {
		syserr("usage : <timeout TIMEOUT(usec) *PRED*> \n");
		return 0;
	}


	timeout* tim = RegistTime(tm);
	if (setjmp(tim->jbuf)) {
		PopContext(cx);

		delete tim;
		
		return -1;
	}

	Context* cx2 = new Context(module, cx->modulename);
	cx2->inherit = cx->inherit;
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;

	cxpush(cx2, goalscar);
	cxpush(cx2, predarg);
	cxpush(cx2, module);
	if ((rn=Unify(cx2, predarg, module))>0) {
		cx->Merge(cx2);

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		delete tim;
		return rn;
	} else {
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		delete cx2;
		cx2 = 0;

		delete tim;
		return rn;
	}
#endif
}

// <loop preds>
// { preds }
int DoLoop(Context* cx, Node* goalscar, List* module)
{
	int	r;

	Node* val = Nil;
	Node* valtail = Nil;
	Node* gl = goalscar->Cdr();
	Node* nresult = gl->Car()->Val();

	if (nresult->kind() == UNDEF) {
		gl = gl->Cdr();
	} else {
		nresult = Nil;
	}

	Context *cx2 = new Context(module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);
	cxpush(cx2, nresult);

	do {
		long inp = ftell(cx2->ioin);

		cxpush(cx2, val);

		r = Unify(cx2, gl, module);

		cxpop(cx2);

		if (r>0) {
			if (cx->tokenflag) cx->token = cx2->token;
			inp = ftell(cx2->ioin);
			if (nresult->kind() == UNDEF) {
				Node* res = gl->Car()->Cdr()->Car()->Val();
				Node* item = MkList(res);
				if (val == Nil) {
					val = item;
				} else {
					((List*)valtail)->SetCdr(item);
				}
				valtail = item;
			}		
		}

		cx2->Clear();

		fseek(cx2->ioin, inp, 0);

		if (BreakFlag) {
			BreakFlag = 0;
			break;
		}
		if (ThrowFlag) {
			break;
		}
	} while (r>0);

	cxpop(cx2);
	cxpop(cx2);
	
	delete cx2;
	cx2 = 0;

	if (nresult->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nresult);
		((Undef*)(nresult->Val()))->Set(val);

		PushStack(cx, Nil, Nil, env);
	}
			
	return 1;
}

// <or preds>
// [ preds ]
int DoOrPred(Context* cx, Node* goalscar, List* module)
{
	Node*	gl;
	Context *cx2;

	for (goalscar = goalscar->Cdr(); goalscar->kind() != ATOM; 
					goalscar = goalscar->Cdr()) {
		int r = 0;
		
		gl = goalscar->Car();
		cx2 = new Context(module, cx->modulename);
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;
		cx2->token = cx->token;

		cxpush(cx2, gl);

		r = Unify(cx2, gl, module);

		cxpop(cx2);

		if (r>0) {
			cx->Merge(cx2);
			delete cx2;
			cx2 = 0;
			return 1;
		} else {
			cx2->Clear();
			delete cx2;
			cx2 = 0;
		}
	}
	return -1;
}

// <alt preds>
// [ preds ]
int DoAlt(Context* cx, Node* goalscar, List* module)
{
	int	rn;
	Node*	gl = MkList(goalscar->Cdr());

	Context *cx2 = new Context(module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	if ((rn=Unify(cx2, gl, module))>0) {
		cx->Merge(cx2);
	}

	cxpop(cx2);

	delete cx2;
	cx2 = 0;
	return 1;
}

// <not preds>
int DoNot(Context* cx, Node* goalscar, List* module)
{
	Node*	gl = goalscar->Cdr();
	int	r;
	
	Context *cx2 = new Context(module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);

	r = Unify(cx2, gl, module);

	cxpop(cx2);

	delete cx2;
	cx2 = 0;

	if (r == 1) {
		return 0;
	} else if (r == -1) {
		return -1;
	} else {
		return 1;
	}
}

// <for (#var to_val) block> or <for (#var initval to_val) block>
int DoFor(Context* cx, Node* goalscar, List* module)
{
	long long i;

	if (ListLength(goalscar) < 2) {
		syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}

	Node*	nresult = goalscar->Cdr()->Car();
	
 	int rn;
	
	if ((rn = FuncArg(cx, nresult, goalscar, module)) <= 0) {
		syserr("for: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node*	gl = Nil;
	Node*	glargs = Nil;
	if (nresult->kind() == UNDEF) {
		gl = goalscar->Cdr()->Cdr()->Cdr();
		glargs = goalscar->Cdr()->Cdr()->Car();
	} else {
		gl = goalscar->Cdr()->Cdr();
		glargs = nresult;
		nresult = Nil;
	}

	if ((rn = FuncArg(cx, glargs, goalscar, module)) <= 0) {
		syserr("for: failed in the evaluation of the argument. \n");
		return 0;
	}

	int nc = ListLength(glargs);
	if (!((nc == 2) || (nc == 3)) ) {
		syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}
		
	Node* nvar = glargs->Car()->Val();

	if (nvar->kind() != UNDEF) {
		syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}

	glargs = glargs->Cdr();

	Node* nto_val;
	long long init_val = 0;
	long long to_val;
	if (nc == 2) {
		init_val = 0;
		nto_val = glargs->Car()->Val();
		if (nto_val->kind() != ATOM) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)nto_val)->toInt(to_val)) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		to_val--;
	} else {
		Node* ninitval = glargs->Car()->Val();
		if (ninitval->kind() != ATOM) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)ninitval)->toInt(init_val)) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		
		nto_val = glargs->Cdr()->Car()->Val();
		if (nto_val->kind() != ATOM) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)nto_val)->toInt(to_val)) {
			syserr("usage : <for [VAR] (VAR LOOP-COUNT) PRED> or <for [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
	}
	
	Node* val = Nil;
	Node* valtail = Nil;

	Node* env = Nil->Cons(Nil);
	Context *cx2;
	for (i = init_val; i <= to_val; i++) {
		cx2 = new Context(module, cx->modulename);
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;
		cx2->token = cx->token;

		env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(mka(i));

		cxpush(cx2, gl);
		cxpush(cx2, glargs);
		cxpush(cx2, env);
		cxpush(cx2, nvar);
		cxpush(cx2, goalscar);
		cxpush(cx2, val);
		cxpush(cx2, nresult);
				
		int r = Unify(cx2, gl, module);

		if (r == 1) {
			if (cx->tokenflag) cx->token = cx2->token;

			Node*	res;
			if (gl->Car()->Car()->Eq(mka("unify"))
					|| gl->Car()->Car()->Eq(mka("obj"))) {
				res = gl->Car()->Cdr()->Cdr()->Car()->Cdr()->Car()->Val();
			} else {
				res = gl->Car()->Cdr()->Car()->Val();
			}
			
			Node* item = MkList(res);
			if (val == Nil) {
				val = item;
			} else {
				((List*)valtail)->SetCdr(item);
			}
			valtail = item;
		}

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		
		cx2->Clear();
		
		UnsetEnv(env);
		
		delete cx2;
		cx2 = 0;

		if (r != 1) {
			BreakFlag = 0;
			return r;
		}

		if (BreakFlag) {
			BreakFlag = 0;
			break;
		}
		if (ThrowFlag) {
			break;
		}
	}		

	if (nresult->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nresult);
		((Undef*)(nresult->Val()))->Set(val);

		PushStack(cx, Nil, Nil, env);
	}
			
	return 1;
}

int DoForeach(Context* cx, Node* goalscar, List* module)
{
	int i;
	
	Node*	nresult = goalscar->Cdr()->Car();
	
 	int rn;
	
	if ((rn = FuncArg(cx, nresult, goalscar, module)) <= 0) {
		syserr("usage : <foreach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	Node*	gl = Nil;
	Node*	glargs = Nil;
	if (nresult->kind() == UNDEF) {
		gl = goalscar->Cdr()->Cdr()->Cdr();
		glargs = goalscar->Cdr()->Cdr()->Car();
	} else {
		gl = goalscar->Cdr()->Cdr();
		glargs = nresult;
		nresult = Nil;
	}

	if ((rn = FuncArg(cx, glargs, goalscar, module)) <= 0) {
		syserr("foreach: failed in the evaluation of the argument. \n");
		return 0;
	}

	int narg = ListLength(glargs);
	if (narg < 2) {
		syserr("usage : <foreach [VAR] (VAR LIST) PRED>\n");
		return 0;
	}

	Node* nvar = glargs->Car()->Val();
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("foreach: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <foreach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	glargs = glargs->Cdr();

	Node* nlist = glargs->Car()->Val();
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <foreach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	Node* val = Nil;
	Node* valtail = Nil;

	for ( ; nlist->kind() != ATOM; nlist=nlist->Cdr()) {
		Context *cx2 = new Context(module, cx->modulename);
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;
		cx2->token = cx->token;

		Node* env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(nlist->Car());

		cxpush(cx2, gl);
		cxpush(cx2, glargs);
		cxpush(cx2, val);
		cxpush(cx2, module);
		cxpush(cx2, env);
		cxpush(cx2, nvar);
		cxpush(cx2, goalscar);
		cxpush(cx2, nlist);
		cxpush(cx2, nresult);
				
		rn = Unify(cx2, gl, module);

		if (rn == 1) {
			if (cx->tokenflag) cx->token = cx2->token;

			Node*	res;
			if (gl->Car()->Car()->Eq(mka("unify"))
					|| gl->Car()->Car()->Eq(mka("obj"))) {
				res = gl->Car()->Cdr()->Cdr()->Car()->Cdr()->Car()->Val();
			} else {
				res = gl->Car()->Cdr()->Car()->Val();
			}
			
			Node* item = MkList(res);
			if (val == Nil) {
				val = item;
			} else {
				((List*)valtail)->SetCdr(item);
			}
			valtail = item;
		}
		
		cx2->Clear();

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		
		UnsetEnv(env);
		
		delete cx2;
		cx2 = 0;
/*
		if (rn != 1) {
			return rn;
		}
*/

		if (BreakFlag) {
			BreakFlag = 0;
			break;
		}
		if (ThrowFlag) {
			break;
		}
	}		

	if (nresult->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nresult);
		((Undef*)(nresult->Val()))->Set(val);

		PushStack(cx, Nil, Nil, env);
	}

	return 1;
}


int DoFirstFor(Context* cx, Node* goalscar, List* module)
{
	long long i;

	if (ListLength(goalscar) < 2) {
		syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}

	Node*	nresult = goalscar->Cdr()->Car();
	
 	int rn;
	
	if ((rn = FuncArg(cx, nresult, goalscar, module)) <= 0) {
		syserr("firstfor: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node*	gl = Nil;
	Node*	glargs = Nil;
	if (nresult->kind() == UNDEF) {
		gl = goalscar->Cdr()->Cdr()->Cdr();
		glargs = goalscar->Cdr()->Cdr()->Car();
	} else {
		gl = goalscar->Cdr()->Cdr();
		glargs = nresult;
		nresult = Nil;
	}

	if ((rn = FuncArg(cx, glargs, goalscar, module)) <= 0) {
		syserr("firstfor: failed in the evaluation of the argument. \n");
		return 0;
	}

	int nc = ListLength(glargs);
	if (!((nc == 2) || (nc == 3)) ) {
		syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}
		
	Node* nvar = glargs->Car()->Val();

	if (nvar->kind() != UNDEF) {
		syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
		return 0;
	}

	glargs = glargs->Cdr();

	Node* nto_val;
	long long init_val = 0;
	long long to_val;
	if (nc == 2) {
		init_val = 0;
		nto_val = glargs->Car()->Val();
		if (nto_val->kind() != ATOM) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)nto_val)->toInt(to_val)) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		to_val--;
	} else {
		Node* ninitval = glargs->Car()->Val();
		if (ninitval->kind() != ATOM) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)ninitval)->toInt(init_val)) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		
		nto_val = glargs->Cdr()->Car()->Val();
		if (nto_val->kind() != ATOM) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
		if (!((Atom*)nto_val)->toInt(to_val)) {
			syserr("usage : <firstfor [VAR] (VAR LOOP-COUNT) PRED> or <firstfor [VAR] (VAR FROM TO) PRED>\n");
			return 0;
		}
	}
	
	Node* val = Nil;

	Node* env = Nil->Cons(Nil);
	Context *cx2;
	for (i = init_val; i <= to_val; i++) {
		cx2 = new Context(module, cx->modulename);
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;
		cx2->token = cx->token;

		env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(mka(i));

		cxpush(cx2, gl);
		cxpush(cx2, glargs);
		cxpush(cx2, env);
		cxpush(cx2, nvar);
		cxpush(cx2, goalscar);
		cxpush(cx2, val);
		cxpush(cx2, nresult);
				
		int r = Unify(cx2, gl, module);

		if (r == 1) {
			if (cx->tokenflag) cx->token = cx2->token;

			Node*	res;
			if (gl->Car()->Car()->Eq(mka("unify"))
					|| gl->Car()->Car()->Eq(mka("obj"))) {
				res = gl->Car()->Cdr()->Cdr()->Car()->Cdr()->Car()->Val();
			} else {
				res = gl->Car()->Cdr()->Car()->Val();
			}
			
			val = res;

		}

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		
		cx2->Clear();
		
		UnsetEnv(env);
		
		delete cx2;
		cx2 = 0;

		BreakFlag = 0;

		if (r == 1) {
			break;
		}

	}		

	if (nresult->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nresult);
		((Undef*)(nresult->Val()))->Set(val);

		PushStack(cx, Nil, Nil, env);
	}
			
	return 1;
}

int DoFirstForeach(Context* cx, Node* goalscar, List* module)
{
	int i;
	
	Node*	nresult = goalscar->Cdr()->Car();
	
 	int rn;
	
	if ((rn = FuncArg(cx, nresult, goalscar, module)) <= 0) {
		syserr("usage : <firstforeach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	Node*	gl = Nil;
	Node*	glargs = Nil;
	if (nresult->kind() == UNDEF) {
		gl = goalscar->Cdr()->Cdr()->Cdr();
		glargs = goalscar->Cdr()->Cdr()->Car();
	} else {
		gl = goalscar->Cdr()->Cdr();
		glargs = nresult;
		nresult = Nil;
	}

	if ((rn = FuncArg(cx, glargs, goalscar, module)) <= 0) {
		syserr("firstforeach: failed in the evaluation of the argument. \n");
		return 0;
	}

	int narg = ListLength(glargs);
	if (narg < 2) {
		syserr("usage : <firstforeach [VAR] (VAR LIST) PRED>\n");
		return 0;
	}

	Node* nvar = glargs->Car()->Val();
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("firstforeach: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <firstforeach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	glargs = glargs->Cdr();

	Node* nlist = glargs->Car()->Val();
	if ((nlist->kind() != LIST) && (nlist != Nil)) {
		syserr("usage : <firstforeach [VAR] (VAR LIST) PRED> \n");
		return 0;
	}

	Node* val = Nil;

	for ( ; nlist->kind() != ATOM; nlist=nlist->Cdr()) {
		Context *cx2 = new Context(module, cx->modulename);
		cx2->ioin = cx->ioin;
		cx2->ioout = cx->ioout;
		cx2->tokenflag = cx->tokenflag;
		cx2->token = cx->token;

		Node* env = Nil->Cons(Nil);
		SetEnv(env, nvar);
		((Undef*)nvar)->Set(nlist->Car());

		cxpush(cx2, gl);
		cxpush(cx2, glargs);
		cxpush(cx2, val);
		cxpush(cx2, module);
		cxpush(cx2, env);
		cxpush(cx2, nvar);
		cxpush(cx2, goalscar);
		cxpush(cx2, nlist);
		cxpush(cx2, nresult);
				
		rn = Unify(cx2, gl, module);

		if (rn == 1) {
			if (cx->tokenflag) cx->token = cx2->token;

			Node*	res;
			if (gl->Car()->Car()->Eq(mka("unify"))
					|| gl->Car()->Car()->Eq(mka("obj"))) {
				res = gl->Car()->Cdr()->Cdr()->Car()->Cdr()->Car()->Val();
			} else {
				res = gl->Car()->Cdr()->Car()->Val();
			}
			
			val = res;
		}
		
		cx2->Clear();

		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		cxpop(cx2);
		
		UnsetEnv(env);
		
		delete cx2;
		cx2 = 0;

		BreakFlag = 0;

		if (rn == 1) {
			break;
		}

	}		

	if (nresult->kind() == UNDEF) {
		Node* env = Nil->Cons(Nil);

		SetEnv(env, nresult);
		((Undef*)(nresult->Val()))->Set(val);

		PushStack(cx, Nil, Nil, env);
	}

	return 1;
}


int DoFindAll(Context* cx, Node* goalscar, List* module)
{
	int i;
	Node*	gl = goalscar->Cdr();
	int	rn;

	if (gl == Nil) {
		syserr("usage : <findall PRED>\n");
		return 0;
	}

	gl = Append(gl, MkList(MkPred(mka("unknown"))));

	Context *cx2 = new Context(module, cx->modulename);
	cx2->ioin = cx->ioin;
	cx2->ioout = cx->ioout;
	cx2->tokenflag = cx->tokenflag;
	cx2->token = cx->token;

	cxpush(cx2, gl);
	cxpush(cx2, goalscar);
				
	rn = Unify(cx2, gl, module);

	if (rn == 1) {
		if (cx->tokenflag) cx->token = cx2->token;
	}
		
	cx2->Clear();

	cxpop(cx2);
	cxpop(cx2);

	delete cx2;
	cx2 = 0;

	return 1;
}

int DoAsserta(Context* cx, Node* goalscar, List* module)
{
	int i;
	Node*	gl = goalscar->Cdr();
	Node* nargs = gl->Val();

	if (nargs->Car()->kind() != PRED) {
		syserr("usage : <asserta PRED-LIST>\n");
		return 0;
	}
	
	Asserta(module, nargs);
	
//	module->SetCar(Append(MkList(nargs), module->Car()));

	return 1;
}

int DoAssertz(Context* cx, Node* goalscar, List* module)
{
	int i;
	Node*	gl = goalscar->Cdr();
	Node* nargs = gl->Val();
	
	if (nargs->Car()->kind() != PRED) {
		syserr("usage : <assert PRED-LIST>\n");
		return 0;
	}

	Assert(module, nargs);

//	module = (List*)Append(module->Car(), MkList(nargs));

	return 1;
}

int DoRetractPred(Context* cx, Node* goalscar, List* module)
{
	int i;
	Node*	gl = goalscar->Cdr()->Val();

	int l = ListLength(gl);
	if (l != 1) {
		syserr("usage : <retract PRED>\n");
		return 0;
	}
	Node* nargs = gl->Car()->Val();
	if (nargs->kind() != PRED) {
		return 0;
	}

	Node* modn = module->Car();
	if (modn->kind() != LIST) {
		return 0;
	}
	List* mod = (List*)modn;
	List* modsave;
	Node* env = Nil->Cons(Nil);

	int r = Unification(nargs, Dup(mod->Car()->Car()), env, cx);
	
	UnsetEnv(env);
	if (r) {
		module->SetCar(mod->Cdr());
		return 1;
	}

	modsave = mod;
	modn = mod->Cdr();
	while (modn->kind() == LIST) {
		List* cur = (List*)modn;
		r = Unification(nargs, Dup(cur->Car()->Car()), env, cx);
		UnsetEnv(env);
		if (r) {
			modsave->SetCdr(cur->Cdr());
			return 1;
		}
		modsave = cur;
		modn = cur->Cdr();
	}
	return 0;
}

int DoRetract(Context* cx, Node* goalscar, List* module)
{
	int i;
	Node*	gl = goalscar->Cdr()->Val();

	int l = ListLength(gl);
	if (l != 1) {
		syserr("usage : <retract PRED_NAME>\n");
		return 0;
	}
	Node* nargs = gl->Car()->Val();
	if (nargs->kind() != ATOM) {
		return 0;
	}

	Node* modn = module->Car();
	if (modn->kind() != LIST) {
		return 0;
	}
	List* mod = (List*)modn;
	List* modsave = mod;
	
	while ((modn->kind() == LIST) && ((List*)modn)->Car()->Car()->Car()->Eq(nargs)) {
		module->SetCar(modn->Cdr());
		modn = modn->Cdr();
	}

	if (modn->kind() == LIST) {
		modn = modn->Cdr();
	}
	while (modn->kind() == LIST) {
		List* cur = (List*)modn;
		if (cur->Car()->Car()->Car()->Eq(nargs)) {
			modsave->SetCdr(cur->Cdr());
		}
		modsave = cur;
		modn = cur->Cdr();
	}
	return 1;
}
int Tron()
{
	TraceFlag = 1;
	return 1;
}

int Troff()
{
	TraceFlag = 0;
	return 1;
}


int DoNewObj(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <newObj NAME> \n");
		return 0;
	}
	Node* nobj = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nobj, goalscar, module)) <= 0) {
		syserr("newObj: failed in the evaluation of the argument. \n");
		return 0;
	}

/*
	Node* md   = Module->Car();

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (nobj->Eq(md->Car()->Car()->Car()->Car())) {
			syserr("newObj: It is an object that already exists. \n");
			return 0;
		}
	}
*/

	Asserta(Module, MkList(MkPred(Cons(MkPred(nobj), Nil))));

	return 1;
}

int ObjCloneObj(Node* nobj, Node* nbase, Node* module)
{
	Node* md   = module->Car();

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (nobj->Eq(md->Car()->Car()->Car())) {
			syserr("cloneObj: It is an object that already exists. \n");
			return 0;
		}
	}

	Node* nval = Nil;
	nbase = MkPred(nbase);
	if (!getvar(nbase, module->Car(), nval)) {
		syserr("cloneObj: It is an object that doesn't exist.\n");
		return 0;
	}
		
	Asserta((List*)module, Dup(MkList(MkPred(Cons(MkPred(nobj), nval)))));

	return 1;
}

int DoCloneObj(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 2) {
		syserr("usage : <cloneObj NAME BASEOBJ> \n");
		return 0;
	}
	Node* nobj = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nobj, goalscar, module)) <= 0) {
		syserr("cloneObj: failed in the evaluation of the argument. \n");
		return 0;
	}

	g = g->Cdr();
	Node* nbase = g->Car()->Val();
	 
	if ((rn = FuncArg(cx, nbase, goalscar, module)) <= 0) {
		syserr("cloneObj: failed in the evaluation of the argument. \n");
		return 0;
	}

	return ObjCloneObj(nobj, nbase, module);
}

int DoDelObj(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <delObj NAME> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("delObj: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* md   = Module->Car();

	nvar = MkPred(nvar);
	if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
		((List*)Module)->SetCar(md->Cdr());
		return 1;
	}

	Node* mdprev = md;
	md = md->Cdr();

	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			((List*)mdprev)->SetCdr(md->Cdr());
			return 1;
		}
		mdprev = md;
	}

//	syserr("delObj: variable is not found. \n");
	return 1;
}


int Self(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <self VAR> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("self: failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nvar->kind() != UNDEF) {
		syserr("usage : <self VAR> \n");
		return 0;
	}

	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(cx->modulename->Car());

	PushStack(cx, Nil, Nil, env);

	return 1;
}

int Super(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <self VAR> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;
	
	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("super: failed in the evaluation of the argument. \n");
		return 0;
	}
	if (nvar->kind() != UNDEF) {
		syserr("usage : <self VAR> \n");
		return 0;
	}

	Node* nlist = Nil;
	Node* nself = cx->modulename->Car();
	if (!nself->Eq(mka("WORLD"))) {
		Node* val = Nil;

		if (getvar(MkPred(nself), Module->Car(), val)) {

			for ( ; val->kind() != ATOM; val = val->Cdr()) {
				if (val->Car()->Car()->Eq(mka("inherit"))) {
					nlist = Append(nlist, MkList(val->Car()->Cdr()->Car()));
				}
			}
		}
	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(nlist);

	PushStack(cx, Nil, Nil, env);

	return 1;
}



static int CheckMethod(Node* method)
{
	Node* n;

	if (method->kind() != LIST) {
		return 0;
	}
	
	if ((ListLength(method) == 2)
	     && method->Car()->Eq(mka("inherit")) 
	     && (method->Cdr()->Car()->Val()->kind() == ATOM)) {
		return 1;
	}

	if (method->Car()->kind() != PRED) {
		return 0;
	}

	return 1;
}


int DoSetMethoda(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll < 2) {
		return 0;
	}
	Node* nobj = MkPred(g->Car()->Val());
	Node* npred = g->Cdr()->Val();

	return ObjSetMethoda(nobj, npred, module);
}


int ObjSetMethoda(Node* nobj, Node* npred, Node* module)
{
	Node* md   = module->Car();
	npred = npred->Val();

	if (!CheckMethod(npred)) {
		syserr("An argument is not a method.\n");
		return 0;
	}

	if (npred->Car()->Car()->kind() == ATOM) {
		std::string s;
		((Atom*)npred->Car()->Car())->toString(s);
		if (CheckReserved(s.c_str())) {
			return 0;
		}
	}
		
	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* cdr = Cons(npred, md->Car()->Car()->Cdr());

			if (md->Car()->Car()->kind() != PRED) {
				continue;
			}
			Node* mdpred = ((Pred*)(md->Car()->Car()))->Node();
			((List*)mdpred)->SetCdr(cdr);
			
			return 1;
		}
	}

	return 0;
}

int DoSetMethodz(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll < 2) {
		return 0;
	}

	Node* nobj = MkPred(g->Car()->Val());
	Node* npred = g->Cdr()->Val();

	return ObjSetMethodz(nobj, npred, module);
}


int ObjSetMethodz(Node* nobj, Node* npred, Node* module)
{
	Node* md   = module->Car();
	npred = npred->Val();

	if (!CheckMethod(npred)) {
		syserr("An argument is not a method.\n");
		return 0;
	}
	
	if (npred->Car()->Car()->kind() == ATOM) {
		std::string s;
		((Atom*)npred->Car()->Car())->toString(s);
		if (CheckReserved(s.c_str())) {
			return 0;
		}
	}
		
	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* cdr = Append(md->Car()->Cdr(), MkList(npred));

			if (md->Car()->Car()->kind() != PRED) {
				continue;
			}
			Append(((Pred*)(md->Car()->Car()))->Node(), cdr);
			return 1;
		}
	}

	return 0;
}

int DoDelMethoda(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 2) {
		return 0;
	}
	Node* nobj = MkPred(g->Car()->Val());
	Node* npred = g->Cdr()->Car()->Val();


	return ObjDelMethoda(nobj, npred, module);
}


int ObjDelMethoda(Node* nobj, Node* npred, Node* module)
{
	Node* md   = module->Car(); 
	npred = npred->Val();

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();
			if (ModuleCompare(n->Car()->Car()->Car(), 
							npred) == 0) {
				((List*)((Pred*)(md->Car()->Car()))->Node())
							->SetCdr(n->Cdr());
				return 1;
			}
			Node* nprev = n; 
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {
				if (ModuleCompare(n->Car()->Car()->Car(), 
								npred) == 0) {
					((List*)nprev)->SetCdr(n->Cdr());
					return 1;
				}
				nprev = n;
			}

		}
	}

	return 0;
}

int DoDelMethodz(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 2) {
		return 0;
	}
	Node* nobj = MkPred(g->Car()->Val());
	Node* npred = g->Cdr()->Car()->Val();


	return ObjDelMethodz(nobj, npred, module);
}


int ObjDelMethodz(Node* nobj, Node* npred, Node* module)
{
	Node* md   = module->Car();
	npred = npred->Val();

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();
			if (ModuleCompare(n->Car()->Car()->Car(), 
							npred) == 0) {
				((List*)((Pred*)(md->Car()->Car()))->Node())
							->SetCdr(n->Cdr());
				return 1;
			}
			Node* nprev = n; 
			Node* nsave = Nil;
			Node* nprevsave = Nil;
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {
				if (ModuleCompare(n->Car()->Car()->Car(), 
								npred) == 0) {
					nsave = n;
					nprevsave = nprev;
				}
				nprev = n;
			}
			if (nsave != Nil) {
				((List*)nprevsave)->SetCdr(nsave->Cdr());
				return 1;
			}
		}
	}

	return 0;
}

int DoSetVar(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll < 2) {
		syserr("usage : <setVar NAME VAL> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("setVar: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* val  = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, val, goalscar, module)) <= 0) {
		syserr("setVar: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* md   = module->Car();

	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			((List*)md->Car())->SetCar(MkPred(Cons(nvar, MkList(val))));
			return 1;
		}
	}
	Asserta(module, MkList(MkPred(Cons(nvar, MkList(val)))));

	return 1;
}

int DoDelVar(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 1) {
		syserr("usage : <delVar NAME> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("delVar: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* md   = module->Car();

	if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
		((List*)module)->SetCar(md->Cdr());
		return 1;
	}

	Node* mdprev = md;
	md = md->Cdr();

	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			((List*)mdprev)->SetCdr(md->Cdr());
			return 1;
		}
		mdprev = md;
	}

	return 1;
}


int DoSetArray(Context* cx, Node* goalscar, List* module)
{
	Node* g = goalscar->Cdr();

	int ll = ListLength(g);
	if (ll < 3) {
		syserr("usage : <setArray NAME VAL INDEX> \n");
		return 0;
	}
	Node* nvar  = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("setArray: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* val   = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, val, goalscar, module)) <= 0) {
		syserr("setArray: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* index = g->Cdr()->Cdr()->Val();

	if ((rn = FuncArg(cx, index, goalscar, module)) <= 0) {
		syserr("setArray: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* md = module->Car();

	for ( ; md != Nil; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			if (md->Car()->Car()->Cdr()->Cdr()->Eq(index)) {
				((List*)md->Car())->SetCar(
					MkPred(Cons(nvar, Cons(val, index))));
				return 1;
			}
		}
	}
	Asserta(module, MkList(MkPred(Cons(nvar, Cons(val, index)))));

	return 1;
}

int DoDelArray(Context* cx, Node* goalscar, List* module)
{
	int flg = 0;
	
	Node* g = goalscar->Cdr();
	int ll = ListLength(g);
	if (ll != 2) {
		syserr("usage : <delArray NAME INDEX> \n");
		return 0;
	}
	Node* nvar = g->Car()->Val();
	int rn;

	if ((rn = FuncArg(cx, nvar, goalscar, module)) <= 0) {
		syserr("delArray: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* index = g->Cdr()->Car()->Val();

	if ((rn = FuncArg(cx, index, goalscar, module)) <= 0) {
		syserr("delArray: failed in the evaluation of the argument. \n");
		return 0;
	}

	Node* md   = module->Car();

	if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
		if (ModuleCompare(md->Car()->Car()->Cdr()->Cdr()->Car(), 
						index) == 0) {
			((List*)module)->SetCar(md->Cdr());
			flg++;
			md = md->Cdr();
			return 1;
		}
	}

	Node* mdprev = md;
	md = md->Cdr();

	while (md->kind() != ATOM) {
		if (ModuleCompare(md->Car()->Car()->Car(), nvar) == 0) {
			if (ModuleCompare(
					md->Car()->Car()->Cdr()->Cdr()->Car(), 
						index) == 0) {
				((List*)mdprev)->SetCdr(md->Cdr());
				flg++;
				break;
			}
		}
		mdprev = md;
		md = md->Cdr();
	}

	return 1;
}




int ObjSetVar(Node* nobj, Node* nvar, Node* val, List* module)
{
	Node* md   = module->Car(); 

	if (nvar->kind() == ATOM) {
		std::string s;
		((Atom*)nvar)->toString(s);
		if (CheckReserved(s.c_str())) {
			return 0;
		}
	}

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();
			if (ModuleCompare(n->Car()->Car()->Car(), 
							nvar) == 0) {
				((List*)((Pred*)(md->Car()->Car()))->Node())
					->SetCdr(Cons(MkList(
					  MkPred(MkList(nvar, val))), n->Cdr()));
				return 1;
			}
			Node* nprev = n; 
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {
				if (ModuleCompare(n->Car()->Car()->Car(), 
								nvar) == 0) {
					((List*)nprev)->SetCdr(
					  Cons(MkList(MkPred(
					  	MkList(nvar, val))), n->Cdr()));
					return 1;
				}
				nprev = n;
			}

			((List*)((Pred*)(md->Car()->Car()))->Node())
				->SetCdr(Cons(MkList(MkPred(MkList(nvar, val))), 
					md->Car()->Car()->Cdr()));
			return 1;
		}
	}

	return 0;
}

int ObjDelVar(Node* nobj, Node* nvar, List* module)
{
	Node* md   = module->Car(); 

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();
			if (ModuleCompare(n->Car()->Car()->Car(), 
							nvar) == 0) {
				((List*)((Pred*)(md->Car()->Car()))->Node())
					->SetCdr(n->Cdr());

				return 1;
			}
			Node* nprev = n; 
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {
				if (ModuleCompare(n->Car()->Car()->Car(), 
								nvar) == 0) {
					((List*)nprev)->SetCdr(n->Cdr());
					return 1;
				}
				nprev = n;
			}
		}
	}

	return 1;
}

int ObjSetArray(Node* nobj, Node* nvar, Node* val, Node* index, List* module)
{
	Node* md   = module->Car(); 

	if (nvar->kind() == ATOM) {
		std::string s;
		((Atom*)nvar)->toString(s);
		if (CheckReserved(s.c_str())) {
			return 0;
		}
	}

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();
			if ((ModuleCompare(n->Car()->Car()->Car(), 
							nvar) == 0) 
			  && (ModuleCompare(n->Car()->Car()->Cdr()->Cdr(), 
			  				index) == 0)) {
				((List*)((Pred*)(md->Car()->Car()))->Node())
					->SetCdr(Cons(MkList(
					  MkPred(MkList(nvar, val, index))), n->Cdr()));

				return 1;
			}
			Node* nprev = n; 
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {
				if ((ModuleCompare(n->Car()->Car()->Car(), 
								nvar) == 0) 
				  && (ModuleCompare(n->Car()->Car()->Cdr()->Cdr(),
				  			index) == 0)) {
					((List*)nprev)->SetCdr(
					  Cons(MkList(MkPred(
					  	MkList(nvar, val, index))), n->Cdr()));
					return 1;
				}
				nprev = n;
			}

			((List*)((Pred*)(md->Car()->Car()))->Node())
				->SetCdr(Cons(MkList(MkPred(MkList(nvar, val, index))), 
					md->Car()->Car()->Cdr()));
			return 1;
		}
	}

	return 0;
}


int ObjDelArray(Node* nobj, Node* nvar, Node* index, List* module)
{
	int flg = 0;

	Node* md   = module->Car(); 

	for ( ; md->kind() != ATOM; md = md->Cdr()) {
		if (ModuleCompare(md->Car()->Car()->Car(), nobj) == 0) {
			Node* n = md->Car()->Car()->Cdr();

			if (ModuleCompare(n->Car()->Car()->Car(), 
							nvar) == 0) {
				if (ModuleCompare(
					n->Car()->Car()->Cdr()->Cdr()->Car(),
							index) == 0) { 
					((List*)((Pred*)(md->Car()->Car()))
						->Node())
						->SetCdr(n->Cdr());
					flg++;
					return 1;
				}
			}

			Node* nprev = n; 
			n = n->Cdr();
			for ( ; n->kind() != ATOM; n = n->Cdr()) {

				if (ModuleCompare(n->Car()->Car()->Car(), 
								nvar) == 0) {
					if (ModuleCompare(
					  n->Car()->Car()->Cdr()->Cdr()->Car(),
							index) == 0) { 
					
						((List*)nprev)->SetCdr(
								n->Cdr());
						n = n->Cdr();
						flg++;
						return 1;
					}
				}
				nprev = n;
			}
		}
	}

	return 1;
}

