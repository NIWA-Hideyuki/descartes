/*
 * PRED node program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __PRED_H
#define __PRED_H

extern Node* FreePredNodes;

// Predication class
class Pred : public Node {
private:
	Node*	node;

public:
	Pred(Node* nd) { 
		k = PRED;
		node = nd;
	}
	virtual ~Pred() {};

	void init(Node* nd) { node = nd; }
	
	Node* Val()
	{
		return new Pred(node->Val());
	}

	// lisp functions
	Node* Car() { return node->Car(); }
	Node* Cdr() { return node->Cdr(); }
	int   Eq(Node* nd) 
	{
		if (nd->kind() != PRED) {
			return 0;
		}
		return node->Eq(((Pred*)nd)->node); 
	}
	int   Nul() { return node->Nul(); }

	Node* Dup() {
		if (dupp == NULL) 
			dupp = new Pred(node->Dup());
		return dupp; 
	}
	void  DuppClr() {
		dupp = NULL;
		node->DuppClr();
	}
	Node* Insert(Node* nd) { return node->Insert(nd); }
	void  Del() { node->Del(); }
	Node* Find(Node* nd) { return node->Find(nd); }

	// print nodes
	void printsub(FILE* fd);
	void printcdrsub(FILE* fd);

	void Set(Node* n1, Node* n2) { ((List*)node)->Set(n1, n2); }
	void SetCar(Node* n) { ((List*)node)->SetCar(n); }
	void SetCdr(Node* n) { ((List*)node)->SetCdr(n); }

	// GC
	void gcmark() { 
		if (ref) return;
		ref++; node->gcmark(); 
	}

	Node* Pred2List() {return node; };
	Node* Node() { return node; };
};


extern Node* MkPred(Node* n1);
extern Node* MkPred(Node* n1, Node* n2);
extern Node* MkPred(Node* n1, Node* n2, Node* n3, Node* n4);
extern Node* MkPred(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5);
extern Node* MkPred(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5, Node* n6);
extern Node* MkPred(Node* n1, Node* n2, Node* n3, Node* n4, Node* n5, Node* n6, Node* n7);




#endif // __PRED_H
