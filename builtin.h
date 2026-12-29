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


#ifndef __BUILDIN_H
#define __BUILDIN_H

// EDITOR path
#define DEDITORPATH		"DEDITORPATH"
#define EDITORPATH		"EDITOR"
extern void GetEditorPath();

extern int Tron();
extern int Troff();

extern int xex(Context* cx, Node* goalscar, List* module);

extern int builtin(Context* cx, Node* goalscar, Node* &goalscdr,
					Node* &goals, List* module, int& r);
extern int ListLength(Node* n);
extern int getvar(Node* var, Node* mod, Node*& val);
extern int DoUnify(Context* cx, Node* goalscar, List* module);

extern int IncludeSub(Context* cx, Node* goalscar, List* module, char* libname);
extern int EventThrow(Node* ev);

#endif // __BUIDLIN_H

