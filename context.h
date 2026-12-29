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


#ifndef __CONTEXT_H
#define __CONTEXT_H

#define	cxpush(cx, nd)	(cx->misc_stack = Cons(nd, cx->misc_stack))
#define cxpop(cx)	(cx->misc_stack = cx->misc_stack->Cdr())

class Context;

extern Context* CXNode;

class Context {
private:
	Context* next;

public:
	Node*	inherit;
	
	Node*	env_stack;	
	Node*	env;

	Node*	misc_stack;

#define MAX_INT_STACK	128
	long long int_stack[MAX_INT_STACK];
	int	int_stackp;

#define MAX_FLOAT_STACK	128
	long double	float_stack[MAX_FLOAT_STACK];
	int	float_stackp;

#define MAX_COMPLEX_STACK	128
	std::complex<long double> complex_stack[MAX_COMPLEX_STACK];
	int	complex_stackp;

	std::string token;
	int	tokenflag;
	
	List*	module;
	Node*	modulename;

	FILE*	ioin;
	FILE*	ioout;

	Context(List* m, Node* mname){ 
		inherit = Nil;
		
		env_stack = Nil; 
		int_stackp = 0; 
		float_stackp = 0; 
		complex_stackp = 0; 
		misc_stack = Nil;
		env = Nil->Cons(Nil);

		next = CXNode;
		CXNode = this;
		token = "";
		tokenflag = 0;
		
		module = m;
		modulename = mname;

		ioin = stdin;
		ioout = stdout;
	}
	
	~Context(){
		Context* cxp;
		if (CXNode == this) {
			CXNode = CXNode->next;
			return;
		}
		for (cxp = CXNode; cxp != NULL; cxp = cxp->next) {
			if (cxp->next == this) {
				cxp->next = next;
				return;
			}
		}
	}

	Context* Next() { return next; }

	void Merge(Context* cx2) {
		env_stack = Append(env_stack, cx2->env_stack);
		if (tokenflag) token = cx2->token;
//printf("context merge "); env_stack->print(); printf("\n");
//printf("context merge cx2 "); cx2->env_stack->print(); printf("\n");
	}

	void Clear();

	void CutAll();	
};

extern void PrintContext();
extern void PopContext(Context* c);
extern void ClearAllContext();

#endif


