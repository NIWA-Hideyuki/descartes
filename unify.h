/*
 * Unify pred program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __UNIFY_H
#define __UNIFY_H

extern List* Module;

/* operators */
#define	CUTOP	("!")
#define	TRUEOP	("true")
#define	FALSEOP	("false")
#define	UNKNOWNOP ("unknown")
#define	BREAKOP	("break")
#define	BRKOP	("brk")
#define	WCARD	("*")

/* make a atom */
#define mka(s)	(NewAtom(s))


extern Node* Dup(Node* n);

extern void SetEnv(Node* env, Node* udef);
extern void UnsetEnv(Node* env1);

extern int Unification(Node* pred1, Node* pred2, Node* env, Context* cx);
extern int Unify(Node* goals);
extern int Unify(Context* &cx, Node* goals);
extern int Unify(Context* &cx, Node* goals, List* module);

/* enable/disable trace flag */
extern int TraceFlag;

/* enable/disable step trace flag */
extern int StepFlag;

/* enable/disable display result flag */
extern int DResultFlag;


#endif // __UNIFY_H
