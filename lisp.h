/*
 * list processor module program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __LISP_H__

extern int Car(Context* cx, Node* goalscar, List* module);
extern int Cdr(Context* cx, Node* goalscar, List* module);
extern int Cons(Context* cx, Node* goalscar, List* module);
extern int Nth(Context* cx, Node* goalscar, List* module);
extern int SetNth(Context* cx, Node* goalscar, List* module);

extern int Caar(Context* cx, Node* goalscar, List* module);
extern int Cadr(Context* cx, Node* goalscar, List* module);
extern int Cdar(Context* cx, Node* goalscar, List* module);
extern int Cddr(Context* cx, Node* goalscar, List* module);

extern int Caaar(Context* cx, Node* goalscar, List* module);
extern int Caadr(Context* cx, Node* goalscar, List* module);
extern int Cadar(Context* cx, Node* goalscar, List* module);
extern int Caddr(Context* cx, Node* goalscar, List* module);
extern int Cdaar(Context* cx, Node* goalscar, List* module);
extern int Cdadr(Context* cx, Node* goalscar, List* module);
extern int Cddar(Context* cx, Node* goalscar, List* module);
extern int Cdddr(Context* cx, Node* goalscar, List* module);

extern int Caaaar(Context* cx, Node* goalscar, List* module);
extern int Caaadr(Context* cx, Node* goalscar, List* module);
extern int Caadar(Context* cx, Node* goalscar, List* module);
extern int Caaddr(Context* cx, Node* goalscar, List* module);
extern int Cadaar(Context* cx, Node* goalscar, List* module);
extern int Cadadr(Context* cx, Node* goalscar, List* module);
extern int Caddar(Context* cx, Node* goalscar, List* module);
extern int Cadddr(Context* cx, Node* goalscar, List* module);
extern int Cdaaar(Context* cx, Node* goalscar, List* module);
extern int Cdaadr(Context* cx, Node* goalscar, List* module);
extern int Cdadar(Context* cx, Node* goalscar, List* module);
extern int Cdaddr(Context* cx, Node* goalscar, List* module);
extern int Cddaar(Context* cx, Node* goalscar, List* module);
extern int Cddadr(Context* cx, Node* goalscar, List* module);
extern int Cdddar(Context* cx, Node* goalscar, List* module);
extern int Cddddr(Context* cx, Node* goalscar, List* module);


#endif
