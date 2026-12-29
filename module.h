/*
 * module program  H.Niwa copyright (C) 2009 - 2026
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


#ifndef __MODULE_H
#define __MODULE_H

extern List* module;

extern int  ModuleCompare(Node* l1, Node* l2);
extern void ModuleSort(List* module);
extern int  Assert(List* module, Node* nd);
extern int  Asserta(List* module, Node* nd);
extern void PPmodule(Node* nd, FILE* fd=stdout);
extern void PPmoduleOld(Node* nd, FILE* fd=stdout);
extern void PPmoduleBody(int tabs, Node* nd, FILE* fd=stdout);

#endif 
