/*
 * context class program copyright (C) 2009 - 2026 H.Niwa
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
#include <errno.h>

#include <string>
#include <complex>

#include "syserr.h"

#include "bin_node.h"
#include "gc.h"
#include "var.h"
#include "pred.h"
#include "context.h"
#include "builtin.h"
#include "sysmodule.h"
#include "unify.h"
#include "context.h"

Context* CXNode = NULL;

void PrintContext()
{
	Context* cx;

	printf("--\nContext que \n");
	for (cx = CXNode; cx != NULL; cx=cx->Next()) {
//		printf("cx %x\n", cx);
		PrintNode("env_stack ", cx->env_stack);
		PrintNode("env ", cx->env);
		printf("-\n");
	}
	
}

void Context::Clear()
{
	Node* gdummy;
	Node* mdummy;
	Node* edummy;
	extern int PopStack(Context* cx, Node* &goals, Node* &md, Node* &env);

//PrintNode("context Clear env ", env);
	UnsetEnv(env);

	while(PopStack(this, gdummy, mdummy, edummy)) {
//PrintNode("context Clear edummy ", edummy);
		UnsetEnv(edummy);
	}

}


void Context::CutAll()
{
	for (Context* c = CXNode; c != NULL; c = c->next) {
		c->env = Nil->Cons(Nil);
		c->env_stack = Nil;
		c->misc_stack = Nil;
	}
}


void PopContext(Context* c)
{
	Context* cx;
	Context* cxnext;

	extern int DropStack(Context * cx);

	for (cx = CXNode; cx != NULL; cx = cxnext) {
		cxnext = cx->Next();
		if (cx == c) {
			break;
		}
		while(DropStack(cx))
			;
		delete cx;
	}
	CXNode = cx;
}

void ClearAllContext()
{
	Context* cx;
	Context* cxnext;

	extern int DropStack(Context* cx);

	for (cx = CXNode; cx != NULL; cx = cxnext) {
		cxnext = cx->Next();
		while(DropStack(cx))
			;
		delete cx;
	}
	CXNode = NULL;
}

