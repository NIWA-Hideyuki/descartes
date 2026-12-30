/*
 * functional program copyright (C) 2009 - 2026 H.Niwa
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
#include <vector>
#include <complex>

#include "syserr.h"

#include "bin_node.h"
#include "gc.h"
#include "context.h"
#include "pred.h"
#include "unify.h"
#include "builtin.h"
#include "sysmodule.h"
#include "var.h"
#include "ncurlib.h"
#include "compiler.h"
#include "func.h"


extern void PushStack(Context* cx, Node* goals, Node* md, Node* env);

int Func(Context* cx, Node* goalscar, List* module);
int FuncPred(Context* cx, Node* goals);
int FuncPred(Context* cx, Node* goals, List* module);
int FuncPred(Context* cx, Node* g, List* module, Node* &retn);

int FuncPredSub(Context* cx, Node* g, List* module, Node* &retn);

int Func(Context* cx, Node* goalscar, List* module)
{
//	Node*	g = goalscar->Val();
	Node*	g = goalscar;
	Node*	rn;
	int	rval;
	
	if (ListLength(g) != 3) {
		syserr("func : <func var <...>> \n");
		return 0;
	}
		
	g = g->Cdr();
	Node* nval = g->Car()->Val();

	g = g->Cdr();
	
	cxpush(cx, g);
	cxpush(cx, module);
//printf("Func g start "); g->print(); printf("\n");
	if ( ! ((rval = FuncPred(cx, g, module, rn))>=0)) {
		cxpop(cx);
		cxpop(cx);
		return rval;
	}
	cxpop(cx);
	cxpop(cx);

//PrintNode("Func rn ", rn);
//printf("Func rval %d \n", rval);

	if (rval == 0) {
		return rval;
	}
	
	rn = rn->Car()->Val();
	if (nval->kind() != UNDEF) {
		if (nval->Eq(rn)) {
			return 1;
		} else {
			return 0;
		}

	}
	
	Node* env = Nil->Cons(Nil);

	SetEnv(env, nval);
	((Undef*)nval)->Set(rn);
	PushStack(cx, goalscar, Nil, env);
		
	return rval;
}

int FuncPred(Context* cx, Node* goals)
{
	extern List* Module;
	Node* retn = Nil;
	return FuncPred(cx, goals, Module, retn);
}

int FuncPred(Context* cx, Node* goals, List* module)
{
	Node* retn = Nil;
	return FuncPred(cx, goals, module, retn);
}


int FuncPred(Context* cx, Node* g, List* module, Node* &retn)
{
	return FuncPredSub(cx, g, module, retn);
}


int FuncPredList(Context* cx, Node* g, List* module, Node* &retn)
{
	struct Frame {
		Node* node;
		Node* carval;
		int car_rval;
		int state;
	};
	std::vector<Frame> st;
	Node* last = Nil;
	int last_rval = 1;

	st.push_back({g, Nil, 0, 0});
	while (!st.empty()) {
		Frame& f = st.back();

		if (f.state == 0) {
			cxpush(cx, f.node);
			cxpush(cx, module);
			f.state = 3;
			Node* car = f.node->Car();
			if (car->kind() == LIST) {
				st.push_back({car, Nil, 0, 0});
			} else {
				Node* childret = Nil;
				int r = FuncPredSub(cx, car, module, childret);
				last = childret;
				last_rval = r;
			}
			continue;
		}

		if (f.state == 3) {
			if (last_rval < 0) {
				cxpop(cx);
				cxpop(cx);
				st.pop_back();
				continue;
			}
			f.carval = last;
			f.car_rval = last_rval;
			Node* cdr = f.node->Cdr();
			if (cdr == Nil) {
				cxpop(cx);
				cxpop(cx);
				last = Cons(f.carval, Nil);
				last_rval = f.car_rval;
				st.pop_back();
			} else {
				cxpush(cx, f.carval);
				f.state = 5;
				if (cdr->kind() == LIST) {
					st.push_back({cdr, Nil, 0, 0});
				} else {
					Node* childret = Nil;
					int r = FuncPredSub(cx, cdr, module, childret);
					last = childret;
					last_rval = r;
				}
			}
			continue;
		}

		Node* carval = f.carval;
		cxpop(cx);
		cxpop(cx);
		cxpop(cx);
		st.pop_back();
		if (last_rval < 0) {
			continue;
		}
		last = Cons(carval, last);
	}

	if (last_rval < 0) {
		retn = g;
		return last_rval;
	}
	retn = last;
	return last_rval;
}


int FuncPredSub(Context* cx, Node* g, List* module, Node* &retn)
{
	Node*	newn = Nil;
	Node*	rn = Nil;
	Node*	retncar = Nil;
	Node*	retncdr = Nil;
	int	rval;

	extern	int	TraceFlag;
		
//	g = g->Val();
#if 0
	if (TraceFlag) {
		PrintNode("func : ", g);
	}
#endif
	
	if (g->kind() == LIST) {
		return FuncPredList(cx, g, module, retn);
	}

	if (g->kind() == ATOM || g->kind() == VAR || g->kind() == UNDEF) {
		retn = g;
		return 1;
	} else { // if g->kind() == PRED
		if (g->Car()->Eq(mka("quote"))) {
			retn = g->Cdr()->Car();
			return 1;
		} else {
			if ((g->Car()->Eq(mka("obj"))) 
					|| (g->Car()->Eq(mka("unify")))) {
				g = g->Val();
#if 0
				if (g->Cdr()->Car()->Eq(mka("sys3"))) {
					int r;
					int rt = sysmodule(cx, g->Cdr()->Cdr()->Car(),
							Nil, Nil, 
							module, r);
					retn = g->Cdr()->Cdr()->Car()->Cdr()->Car()
									->Val();
					if (rt) {
						if (r>0) {
					    		if (TraceFlag) {
								PrintNode("sys module: ", g->Val(), "...success");
							}
						} else {
						    if (TraceFlag) {
							if (r == 0) {
								PrintNode("sys module: ", g->Val(), "...false");
							} else {	// rval == -1
								PrintNode("sys module: ", g->Val(), "...unknown");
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
				int r = DoUnify(cx, g,	module);

				retn = g->Cdr()->Cdr()->Car()->Cdr()->Car()
								->Val();
				if (r>0) {
			    		if (TraceFlag) {
						PrintNode("module: ", g->Val(), "...success");
					}
					return r;
				} else {
				    if (TraceFlag) {
					if (r == 0) {
						PrintNode("module: ", g->Val(), "...false");
					} else {	// rval == -1
						PrintNode("module: ", g->Val(), "...unknown");
					}
				    }
				    return r;
				}
			}
			retncar = retncdr = Nil;
			cxpush(cx, g);
			cxpush(cx, module);
			if(!((rval = FuncPred(cx, g->Car(), module, retncar))>=0)) {
				cxpop(cx);
				cxpop(cx);
				retn = g;
				return rval;
			}
/*
			cxpop(cx);
			cxpop(cx);
			cxpush(cx, g);
			cxpush(cx, module);
*/
			if (g->Cdr() == Nil) {
				cxpop(cx);
				cxpop(cx);
				retncdr = Nil;
			} else {
				cxpush(cx, retncar);
				if(!((rval=FuncPred(cx, g->Cdr(), module, retncdr))>=0)) {
					cxpop(cx);
					cxpop(cx);
					cxpop(cx);
					retn = g;
					return rval;
				}
				cxpop(cx);
				cxpop(cx);
				cxpop(cx);
			}
			newn = MkPred(Cons(retncar, retncdr));
		}
	}

	if (newn->kind() != PRED) {
//printf("FuncPred not PRED return \n");
		retn = newn;
		return 1;
	}
	
//PrintNode("FuncPred Pred call Unify ", newn);
	
	cxpush(cx, newn);
	cxpush(cx, g);
	cxpush(cx, module);

	if (TraceFlag) {
		PrintNode("func : ", newn);
	}

	if ((rval=Unify(cx, newn, module))>0) {
		cxpop(cx);
		cxpop(cx);
		cxpop(cx);
		if (newn->Car()->Eq(mka("obj")) ||
		    newn->Car()->Eq(mka("unify"))) {
			retn = newn->Cdr()->Cdr()->Car();
		} else {
			retn = newn->Cdr()->Car();
		}
//printf("FuncPred return %d \n", rval);
		return rval;
	} else {
		cxpop(cx);
		cxpop(cx);
		cxpop(cx);
		retn = g;
//printf("FuncPred return %d \n", rval);
		return rval;
	}
}


