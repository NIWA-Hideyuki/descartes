/*
 * Binary node program copyright (C) 2009 - 2026 H.Niwa 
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
#include <errno.h>

#include <string>
#include <vector>
#include <complex>

#include "syserr.h"

#include "bin_node.h"

unsigned int PrCount = 0;

// The flag which prints a double quote on atom
int printstrflag = 0;

// True object
Atom  Truearea("true");
Node* True = &Truearea;

// Nil object
Atom  Nilarea("()");
Node* Nil = &Nilarea;

Atom  AllNodesBody("AllNodes");
Node* AllNodes = &AllNodesBody;

int NodeListReady = 0;

Node* FreeListNodes = NULL;
Node* FreeAtomNodes = NULL;

static inline Node* NewList(Node* nd1, Node* nd2)
{
	if (FreeListNodes == NULL) {
		return new List(nd1, nd2);
	} else {
		Node* nd = FreeListNodes;
		FreeListNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((List*)nd)->Set(nd1, nd2);
		return nd;
	}
}

Node* NewAtom(char const* s)
{
	if (FreeAtomNodes == NULL) {
		return new Atom(s);
	} else {
		Node* nd = FreeAtomNodes;
		FreeAtomNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((Atom*)nd)->Set(s);
		return nd;
	}
}

Node* NewAtom(char* s)
{
	if (FreeAtomNodes == NULL) {
		return new Atom(s);
	} else {
		Node* nd = FreeAtomNodes;
		FreeAtomNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((Atom*)nd)->Set(s);
		return nd;
	}
}

Node* NewAtom(long long n)
{
	if (FreeAtomNodes == NULL) {
		return (Node*)(new Atom(n));
	} else {
		Node* nd = FreeAtomNodes;
		FreeAtomNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((Atom*)nd)->Set(n);
		return nd;
	}
}

Node* NewAtom(long double n)
{
	if (FreeAtomNodes == NULL) {
		return (Node*)(new Atom(n));
	} else {
		Node* nd = FreeAtomNodes;
		FreeAtomNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((Atom*)nd)->Set(n);
		return nd;
	}
}

Node* NewAtom(std::complex<long double> c)
{
	if (FreeAtomNodes == NULL) {
		return (Node*)(new Atom(c));
	} else {
		Node* nd = FreeAtomNodes;
		FreeAtomNodes = nd->nextnode;
		nd->nextnode = AllNodes->nextnode;
		AllNodes->nextnode = nd;
		((Atom*)nd)->Set(c);
		return nd;
	}
}


Node* Cons(Node* nd1, Node* nd2) 
{
	return NewList(nd1, nd2);
}


Node* GetLeftNode(Node* goals, Node* &goalscdr, int& level)
{
//	goals = goals->Val();
	if (goals->kind() == LIST) {
		level++;
		if (goals->Car()->kind() != LIST) {
			goalscdr = goals->Cdr();
			return goals->Car();
		} else {
			Node* r = GetLeftNode(goals->Car(), goalscdr, 
							level);
			if (goalscdr == Nil) {
				goalscdr = goals->Cdr();
			} else {
				goalscdr = Cons(goalscdr, goals->Cdr());
			}
			return r;
		}
	}
	goalscdr = Nil;
	return goals;
}

Node* EraseLevelNode(Node* goals, int level)
{
	goals = goals->Val();

	if (level < 2) {
		return Nil;
	}
		
	if (goals->kind() == LIST) {
		if (level == 2) {
			return goals->Cdr();
		} else {
			Node* r = EraseLevelNode(goals->Car(), --level);
			
			return Cons(r, goals->Cdr());
		}
	}

	return goals;
}



Node* Append(Node* nd1, Node* nd2)
{
	if (nd1 == Nil) {
		return nd2;
	} else if (nd1->kind() == ATOM) {
		syserr("Append ATOM\n");
		return nd1;
	}

	Node* n;
	for (n = nd1; ; n = n->Cdr()) {
		if (n->Cdr()->kind() == ATOM) {
			break;
		}
		if (n->Cdr()->kind() != LIST) {
			break;
		}
	}

	((List*)n)->SetCdr(nd2);
	return nd1;
}


// Node functions
Node* Node::Cons(Node* nd)
{
	return NewList(this, nd);
}

// Atom functions
long long Atom::toInt(long long& n)
{
	char* ep;
	int	len, j;
	len = str->length();
	
	for (j = 0; j < len; j++) {
		int	c = str->c_str()[j];
		if (isdigit(c) || c == '+' || c == '-') {
			continue;
		} else {
			return 0;
		}
	}
	long long i 
		= (unsigned long long)strtoll(str->c_str(), &ep, 0);
/*
	if (errno != 0) {
		return 0;
	} 
*/
	if (*ep != 0) {
		return 0;
	} else if (str->c_str() == ep) {
		return 0;
	}else {
		n = i;
		return 1;
	}

}

int Atom::toFloat(long double& f)
{
	char* ep;
	long double d;
	errno = 0;

	if (floatvalue_flag) {
		f = floatvalue;
		return 1;
	}

#if defined(__CYGWIN__) && !defined(__MINGW32__)
#define	strtold(x, y)	strtod(x, y)
#endif
	d = strtold(str->c_str(), &ep);

	if (errno == ERANGE) {
		return 0;
	} else if (str->c_str() == ep) {
		return 0;
	} else if (*ep != 0) {
		return 0;
	} else {
		f = d;

		floatvalue = d;
		floatvalue_flag = 1;

		return 1;
	}
}

int Atom::toImage(long double& i)
{
	char* ep;
	long double d;

	i = 0.0;
	if (floatvalue_flag) {
		i = imagevalue;
		return 1;
	} else if (*str == "i") {
		i = imagevalue = 1.0;
	} else if (*str == "-i") {
		i = imagevalue = -1.0;
	}

	return 0;
}

int Atom::toComplex(std::complex<long double>& c)
{
	if (floatvalue_flag) {
		c = std::complex<long double>(floatvalue, imagevalue);
		return 1;
	}
	if (*str == "i") {
		floatvalue = 0.0;
		imagevalue = 1.0;
		floatvalue_flag = 1;
		c = std::complex<long double>(floatvalue, imagevalue);
		return 1;		
	} else if (*str == "-i") {
		floatvalue = 0.0;
		imagevalue = -1.0;
		floatvalue_flag = 1;
		c = std::complex<long double>(floatvalue, imagevalue);
		return 1;		
	}

	long double f;

	if(!toFloat(f)) {
		return 0;
	}

	floatvalue = f;
	imagevalue = 0.0;
	floatvalue_flag = 1;

	c = std::complex<long double>(floatvalue, imagevalue);
	return 1;
}


int Atom::Eq(Node* nd)
{
	nd = nd->Val();
	if (nd->kind() != ATOM) {
		return 0;
	}

//PrintNode("Atom::Eq ", this);
//printf("Atom::Eq 1: %s \n", str->c_str()); fflush(stdout);
//PrintNode("Atom::Eq ", nd);
//printf("Atom::Eq 2: %s \n", ((Atom*)nd)->str->c_str()); fflush(stdout);

	if (*str == *((Atom*)nd)->str) {
		return 1;
	} else {
		return 0;
	}
}

int Atom::EqStr(std::string s)
{
	if (*str != s) {
		return 0;
	} else {
		return 1;
	}
}

void Atom::printatom(FILE* fd, char* s)
{
	int i;
	int flg=0;

	if (strlen(s) == 0) {
//		printf("\"\"");
		return;
	} 
#if 1
	if (printstrflag) {
		for (i = 0; i < strlen(s); i++) {
			if (s[i] == '\"') {
				fprintf(fd, "\'%s\'", s);
				return;
			}
		}
		if ((s[0] == '(') && (s[1] == ')') && (s[2] == 0)) {
			fprintf(fd, "()");
		} else {
			fprintf(fd, "\"%s\"", s);
		}
		return;
	} else {
		fprintf(fd, "%s", s);
		return;
	}
#else	
	if (strlen(s) == 1) {
		switch (s[0]) {
		case '!':
		case '#':
		case '&':
		case '\%':
		case '(':
		case ')':
		case '*':
		case '+':
		case '-':
		case '/':
		case ':':
		case ';':
		case '<':
		case '=':
		case '>':
		case '?':
		case '[':
		case ']':
		case '{':
		case '}':
		case '|':
		case '\'':
			fprintf(fd, "%s", s);
			return;
		}
	}
	if (strncmp("()", s, 2) == 0) {
		fprintf(fd, "()");
		return;
	} else if (strncmp("==", s, 2) == 0) {
		fprintf(fd, "==");
		return;
	} else if (strncmp("!=", s, 2) == 0) {
		fprintf(fd, "!=");
		return;
	} else if (strncmp(">=", s, 2) == 0) {
		fprintf(fd, ">=");
		return;
	} else if (strncmp("<=", s, 2) == 0) {
		fprintf(fd, "<=");
		return;
	}

	for (i=0; i<strlen(s); i++) {
		switch (s[i]) {
		case ' ':
		case '\t':
		case '!':
		case '#':
		case '&':
		case '%':
		case '(':
		case ')':
		case '*':
//		case '+':
//		case '-':
		case '/':
		case ':':
		case ';':
		case '<':
		case '=':
		case '>':
		case '?':
		case '[':
		case ']':
		case '{':
		case '}':
		case '|':
		case '\'':
			if (flg == 0){
				flg = 1;
			}
		}
		if (s[i] == '\"') {
			if (flg <= 1){
				flg = 2;
			}
		}
		
	}
	if (flg == 0) {
		fprintf(fd, "%s", s);
	} else if (flg == 1) {
		fprintf(fd, "\"%s\"", s);
	} else {
		fprintf(fd, "\'%s\'", s);
	}
#endif

}


// List functions
Node* List::Val()
{
	struct Frame {
		Node* car;
		Node* cdr;
		Node* carval;
		int state;
	};
	std::vector<Frame> st;
	Node* last = NULL;

	st.push_back({Car(), Cdr(), NULL, 0});
	while (!st.empty()) {
		Frame& f = st.back();

		if (f.state == 0) {
			f.state = 1;
			if (f.car->kind() == LIST) {
				List* l = (List*)f.car;
				st.push_back({l->Car(), l->Cdr(), NULL, 0});
			} else {
				f.carval = f.car->Val();
			}
			continue;
		}

		if (f.state == 1) {
			if (f.car->kind() == LIST) {
				f.carval = last;
			}
			f.state = 2;
			if (f.cdr->kind() == LIST) {
				List* l = (List*)f.cdr;
				st.push_back({l->Car(), l->Cdr(), NULL, 0});
			} else {
				last = f.carval->Cons(f.cdr->Val());
				st.pop_back();
			}
			continue;
		}

		last = f.carval->Cons(last);
		st.pop_back();
	}

	return last;
}

Node* List::Dup()
{
	if (dupp != NULL) return dupp;

	struct Frame {
		List* src;
		Node* carval;
		int state;
	};
	std::vector<Frame> st;
	Node* last = NULL;

	st.push_back({this, NULL, 0});
	while (!st.empty()) {
		Frame& f = st.back();

		if (f.state == 0) {
			f.state = 1;
			Node* car = f.src->Car();
			if (car->kind() == LIST) {
				if (car->dupp != NULL) {
					f.carval = car->dupp;
					f.state = 2;
				} else {
					st.push_back({(List*)car, NULL, 0});
				}
			} else {
				f.carval = car->Dup();
				f.state = 2;
			}
			continue;
		}

		if (f.state == 1) {
			f.carval = last;
			f.state = 2;
			continue;
		}

		if (f.state == 2) {
			Node* cdr = f.src->Cdr();
			if (cdr->kind() == LIST) {
				if (cdr->dupp != NULL) {
					Node* r = f.carval->Cons(cdr->dupp);
					f.src->dupp = r;
					last = r;
					st.pop_back();
				} else {
					f.state = 3;
					st.push_back({(List*)cdr, NULL, 0});
				}
			} else {
				Node* r = f.carval->Cons(cdr->Dup());
				f.src->dupp = r;
				last = r;
				st.pop_back();
			}
			continue;
		}

		Node* r = f.carval->Cons(last);
		f.src->dupp = r;
		last = r;
		st.pop_back();
	}

	return this->dupp;
}

void List::DuppClr()
{
	std::vector<Node*> st;
	st.push_back(this);
	while (!st.empty()) {
		Node* n = st.back();
		st.pop_back();
		n->dupp = NULL;
		if (n->kind() == LIST) {
			List* l = (List*)n;
			st.push_back(l->Car());
			st.push_back(l->Cdr());
		} else {
			n->DuppClr();
		}
	}
}

void List::gcmark()
{
	std::vector<Node*> st;
	st.push_back(this);
	while (!st.empty()) {
		Node* n = st.back();
		st.pop_back();
		if (n->kind() == LIST) {
			n->ref++;
			List* l = (List*)n;
			st.push_back(l->Car());
			st.push_back(l->Cdr());
		} else {
			n->gcmark();
		}
	}
}

static void PrintListIter(List* root, FILE* fd, bool cdrMode)
{
	struct Action {
		int type;	// 0: printsub, 1: printcdrsub, 2: literal
		Node* node;
		char ch;
	};
	std::vector<Action> st;

	st.push_back({cdrMode ? 1 : 0, (Node*)root, 0});
	while (!st.empty()) {
		Action a = st.back();
		st.pop_back();

		if (a.type == 2) {
			fputc(a.ch, fd);
			continue;
		}
		if (a.type == 0) {
			if (a.node->kind() == LIST) {
				List* l = (List*)a.node;
				if (l->prcount >= PRCOUNTLIMIT) {
					fprintf(fd, "( ...)");
					continue;
				}
				if (l->prcount < PrCount) {
					l->prcount = PrCount;
				} else {
					l->prcount++;
				}
				st.push_back({2, NULL, ')'});
				st.push_back({1, l->Cdr(), 0});
				st.push_back({0, l->Car(), 0});
				st.push_back({2, NULL, '('});
			} else {
				a.node->printsub(fd);
			}
			continue;
		}

		// a.type == 1: printcdrsub
		if (a.node->kind() == LIST) {
			List* l = (List*)a.node;
			if (l->prcount >= PRCOUNTLIMIT) {
				fprintf(fd, " ...");
				continue;
			}
			if (l->prcount < PrCount) {
				l->prcount = PrCount;
			} else {
				l->prcount++;
			}
			st.push_back({1, l->Cdr(), 0});
			st.push_back({0, l->Car(), 0});
			st.push_back({2, NULL, ' '});
		} else {
			a.node->printcdrsub(fd);
		}
	}
}

void List::printsub(FILE* fd)
{
	PrintListIter(this, fd, false);
}

void List::printcdrsub(FILE* fd)
{
	PrintListIter(this, fd, true);
}

int List::Eq(Node* nd)
{
	struct Task {
		Node* r;
		Node* a;
	};
	std::vector<Task> st;

	st.push_back({this, nd});
	while (!st.empty()) {
		Task t = st.back();
		st.pop_back();
		Node* r = t.r;
		Node* a = t.a;

		if (r->kind() == ATOM) {
			if (!r->Eq(a)) {
				return 0;
			}
			continue;
		}
		if (r->kind() == LIST) {
			if ((a->kind() == VAR) || (a->kind() == UNDEF) ||
			    (a->kind() == PRED)) {
				a = a->Val();
			}
			if (a->kind() != LIST) {
				return 0;
			}
			st.push_back({a->Cdr(), r->Cdr()});
			st.push_back({a->Car(), r->Car()});
			continue;
		}
		if (!r->Eq(a)) {
			return 0;
		}
	}
	return 1;
}

// insert nd after List
Node* List::Insert(Node* nd)
{
	Node* n = nd->Cons(Cdr());
	SetCdr(n);
	return this;
}

// delete one List
// if cdr is Atom, set a Nil
void List::Del()
{
	if (Cdr()->kind() != LIST) {
		SetCdr(Nil);
	}
	SetCdr(Cdr()->Cdr());
}

Node* List::Find(Node* nd)
{
	Node* n=this->Val();
	for ( ; ; n=n->Cdr()) {
		if (n->Car()->Eq(nd)) {
			return n;
		}
		if (n->Cdr()->kind() == ATOM) {
			break;
		}
	}
	return Nil; 
	
}



Node* MkList(Node* n1)
{
	return Cons(n1, Nil);
}

Node* MkList(Node* n1, Node* n2)
{
	return Cons(n1, Cons(n2, Nil));
}

Node* MkList(Node* n1, Node* n2, Node* n3)
{
	return Cons(n1, Cons(n2, Cons(n3, Nil)));
}

Node* MkList(Node* n1, Node* n2, Node* n3, Node* n4)
{
	return Cons(n1, Cons(n2, Cons(n3, Cons(n4, Nil))));
}

Node* MkList(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5)
{
	return Cons(n1, Cons(n2, Cons(n3, Cons(n4, Cons(n5, Nil)))));
}

Node* MkList(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5, Node* n6)
{
	return Cons(n1, Cons(n2, Cons(n3, Cons(n4, Cons(n5, Cons(n6, Nil))))));
}

Node* MkList(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5, Node* n6, Node* n7)
{
	return Cons(n1, Cons(n2, Cons(n3, Cons(n4, Cons(n5, Cons(n6, Cons(n7, Nil)))))));
}

#if 1
void PrintNode(Node* nd)
{
	nd->print();
	printf("\n");
}

void PrintNode(const char* s, Node* nd)
{
	printf("%s", s);
	nd->print();
	printf("\n");
}

void PrintNode(const char* s1, Node* nd, const char* s2)
{
	printf("%s", s1);
	nd->print();
	printf("%s\n", s2);
}
#endif
