/*
 * print format program copyright (C) 2009 - 2026 H.Niwa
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

#include <string>
#include <complex>

#include "syserr.h"
#include "bin_node.h"
#include "gc.h"
#include "var.h"
#include "pred.h"
#include "context.h"
#include "unify.h"
#include "builtin.h"

#define MAXPATTERNLEN	4096

extern void PushStack(Context* cx, Node* goals, Node* md, Node* env);
extern int PopStack(Context* cx, Node* &goals, Node* &md, Node* &env);
extern int FuncArg(Context* cx, Node*& args, Node* goalscar, List* module);

void FlagStr(std::string input, int& inputp, std::string& output);
void WidthStr(std::string input, int& inputp, std::string& output);
void PrecisionStr(std::string input, int& inputp, std::string& output);
int  ConversionStr(std::string input, int& inputp, std::string& output);


int Format(Context* cx, Node* goalscar, List* module)
{
	if (ListLength(goalscar->Cdr()) != 3) {
		syserr("usage : <%_PATTERN VAL> \n");
		return 0;
	}

	Node*	n = goalscar->Cdr()->Val();
	Node*	nvar = n->Car();
	n = n->Cdr();
	Node*	npattern = n->Car();
	n = n->Cdr();
	Node*	nval = n->Car();
	
	if (nvar->Val()->kind() != UNDEF) {
		syserr("usage : <%_PATTERN VAL> \n");
		return 0;
	}

	int rn;

	if ((rn = FuncArg(cx, npattern, goalscar, module)) <= 0) {
		syserr("% : failed in the evaluation of the argument. \n");
		return 0;
	}

	if (npattern->kind() != ATOM) {
		syserr("usage : <%_PATTERN VAL> \n");
		return 0;
	}

	if ((rn = FuncArg(cx, nval, goalscar, module)) <= 0) {
		syserr("% : failed in the evaluation of the argument. \n");
		return 0;
	}

	if (nval->kind() != ATOM) {
		syserr("usage : <%_PATTERN VAL> \n");
		return 0;
	}
	
	std::string inputpattern, outputpattern;
	int	inputp = 0;
	
	((Atom*)npattern)->toString(inputpattern);
	outputpattern = "%";

	FlagStr(inputpattern, inputp, outputpattern);
	WidthStr(inputpattern, inputp, outputpattern);
	PrecisionStr(inputpattern, inputp, outputpattern);
	int f = ConversionStr(inputpattern, inputp, outputpattern);

	if ((f == 0) || (inputp != (int)inputpattern.length())) {
		syserr("% : invalid format pattern. \n");
		return 0;
	}

	char* buf = (char*)calloc(MAXPATTERNLEN, 1);
	if (buf == NULL) {
		syserr("% : can't get memory. \n");
		return 0;
	}
	if (f == 'd') {
		long long d = 0;
		if (!((Atom*)nval)->toInt(d)) {
			free(buf);
			syserr("% : value is not an integer. \n");
			return 0;
		}
		snprintf(buf, MAXPATTERNLEN, outputpattern.c_str(), d);
	} else if (f == 'f') {
		long double fv = 0.0;
		if (!((Atom*)nval)->toFloat(fv)) {
			free(buf);
			syserr("% : value is not a number. \n");
			return 0;
		}
		snprintf(buf, MAXPATTERNLEN, outputpattern.c_str(), fv);
	} else if (f == 's') {
		std::string s;
		((Atom*)nval)->toString(s);
		snprintf(buf, MAXPATTERNLEN, outputpattern.c_str(), s.c_str());
	} else {
		free(buf);
		syserr("% : invalid format pattern. \n");
		return 0;
	}
	buf[MAXPATTERNLEN-1] = 0;

	Node* env = Nil->Cons(Nil);

	SetEnv(env, nvar);
	((Undef*)(nvar->Val()))->Set(mka(buf));

	PushStack(cx, Nil, Nil, env);

	free(buf);
	
	return 1;
}

void FlagStr(std::string input, int& inputp, std::string& output)
{
	int c = input[inputp];

	switch(c) {
	case '#':
	case '0':
	case '-':
	case ' ':
	case '+':
	case '\'':
		inputp++;
		output += (char)c;
		break;
	default :
		break;
	}
}


void WidthStr(std::string input, int& inputp, std::string& output)
{
	int l = input.length();
	
	for ( ; inputp < l; inputp++) {
		int c = input[inputp];
		if ((c < '0') || (c > '9')) {
			break;
		}
		output += (char)c;
	}
}

void PrecisionStr(std::string input, int& inputp, std::string& output)
{
	if (input[inputp] == '.') {
		inputp++;
		output += '.';
	}
	
	int l = input.length();
	
	for ( ; inputp < l; inputp++) {
		int c = input[inputp];
		if ((c < '0') || (c > '9')) {
			break;
		}
		output += (char)c;
	}

}

int ConversionStr(std::string input, int& inputp, std::string& output)
{
	int c = input[inputp];

	switch(c) {
	case 'd':
		inputp++;
		output += "lld";
		return 'd';
		break;
	case 'i':
		inputp++;
		output += "lli";
		return 'd';
		break;
	case 'o':
		inputp++;
		output += "llo";
		return 'd';
		break;
	case 'u':
		inputp++;
		output += "llu";
		return 'd';
		break;
	case 'x':
		inputp++;
		output += "llx";
		return 'd';
		break;
	case 'X':
		inputp++;
		output += "llX";
		return 'd';
		break;
	case 'e':
		inputp++;
		output += "Le";
		return 'f';
		break;
	case 'E':
		inputp++;
		output += "LE";
		return 'f';
		break;
	case 'f':
		inputp++;
		output += "Lf";
		return 'f';
		break;
	case 'F':
		inputp++;
		output += "LF";
		return 'f';
		break;
	case 'g':
		inputp++;
		output += "Lg";
		return 'f';
		break;
	case 'G':
		inputp++;
		output += "LG";
		return 'f';
		break;
	case 's':
		inputp++;
		output += "s";
		return 's';
		break;
	default :
		break;
	}
	return 0;
}

