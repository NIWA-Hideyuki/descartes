/*
 * Var node program copyright (C) 2009 - 2026 H.Niwa 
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


#ifndef __VAR_H
#define __VAR_H


extern Node* FreeVarNodes;
extern Node* FreeUndefNodes;

class Undef;

// Variable 
class Var : public Node {
private:
	std::string	name;
	Node*		varnode;

public:
	Var(std::string nm);
	 ~Var() {};

	std::string Name() { return name; }

	Node* Val();

	// lisp functions
	Node* Car() { return Val()->Car(); }
	Node* Cdr() { return Val()->Cdr(); }
	int   Eq(Node* nd) { return Val()->Eq(nd); }
	int   Nul() { return Val()->Nul(); }

	Node* Dup() {
		if (dupp == NULL) {
			extern Var* NewVar(std::string s);
			dupp = NewVar(name);
		}
		return dupp; 
	}
	void  DuppClr() {
		dupp = NULL;
		varnode->DuppClr();
	}
	Node* Insert(Node* nd) { return Val()->Insert(nd); }
	void  Del() { Val()->Del(); }
	Node* Find(Node* nd) { return Val()->Find(nd); }

	// print nodes
	void printsub(FILE* fd) {
		if (prcount >= PRCOUNTLIMIT) {
			fprintf(fd, " ...");
			return;
		} else {
			if (prcount < PrCount) {
				prcount = PrCount;
			} else {
				prcount++;
			}
		}

		fprintf(fd, "%s", name.c_str()); 
	}
	void printcdrsub(FILE* fd) {
		if (prcount >= PRCOUNTLIMIT) {
			fprintf(fd, " ...");
			return;
		} else {
			if (prcount < PrCount) {
				prcount = PrCount;
			} else {
				prcount++;
			}
		}
		fprintf(fd, " :"); printsub(fd); 
	}

	// get Undef node corresponding to Var node.
	Undef*	GetUndef();

	// If it is an undefined variable, set a value.
	// If it is an defined variable, return false.
	int	Set(Node* n);

	// set a value forcibly.
	int	SetForce(Node* n);

	// GC
	void gcmark();

	void init(std::string nm);

};

extern Node* __UNDEF__;
extern Var* NewVar(std::string s);

// Undefined Var
class Undef : public Node {
private:
	Node*		value; // When a value is fixed, it is set.
			       // When it is undefined, set __UNDEF__ value, 
			       // and it is not Nil

	unsigned int	udefno;  // UNDEF Number
public:
	Undef();
	~Undef() {};

	Node* Val();

	// lisp functions
	Node* Car() { return value->Car(); }
	Node* Cdr() { return value->Cdr(); }
	int   Eq(Node* nd) { return value->Eq(nd); }
	int   Nul() { return value->Nul(); }

	Node* Dup() { return this; }	// Undef is not able to Dup
	void  DuppClr() {
		dupp = NULL;
		value->DuppClr();
	}
	Node* Insert(Node* nd) { syserr("Insert Node to Undefined Var"); return Nil; }
	void  Del() { syserr("Del Node of Undefined Var"); }
	Node* Find(Node* nd) { syserr("Find Node for Undefined Var"); return Nil; }

	// print nodes
	void printsub(FILE* fd) { 
		if (prcount >= PRCOUNTLIMIT) {
			fprintf(fd, " ...");
			return;
		} else {
			if (prcount < PrCount) {
				prcount = PrCount;
			} else {
				prcount++;
			}
		}

		if (value == __UNDEF__) {
			fprintf(fd, "Undef%u", udefno);
		} else {
			value->printsub(fd);
		}
	}
	void printcdrsub(FILE* fd) {
		if (prcount >= PRCOUNTLIMIT) {
			fprintf(fd, " ...");
			return;
		} else {
			if (prcount < PrCount) {
				prcount = PrCount;
			} else {
				prcount++;
			}
		}

		if (value == __UNDEF__) {
			fprintf(fd, " :");
			fprintf(fd, "Undef%u", udefno); 
		} else {
			Val()->printcdrsub(fd);
		}
	}

	int	Set(Node* n) {
		if (value->kind() == VAR) {
			((Var*)value)->Set(n);
			return 0;
		} else if (value->kind() != UNDEF) {
			value = n->Val();
			return 0;
		}
		
		Node* npsave;
		Node* np;
		npsave = value;
		np = ((Undef*)value)->value;		
		for ( ; ;np=((Undef*)value)->value) {
			if (np->kind() != UNDEF) {
				break;
			}
			npsave = np;
		}

		((Undef*)npsave)->value = n->Val();
		return 1;
	}

	Node* GetUndefValue() { return value; }

	// GC
	void gcmark();

	void init();
};


#endif // __VAR_H

