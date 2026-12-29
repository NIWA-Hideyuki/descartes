/*
 * compiler program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __COMPILER_H__
#define __COMPILER_H__

extern int compmodule(Context* cx, Node* goalscar, Node* goalscdr, 
				Node* goals, List* module, int& r);

extern int CompCheckReserved(Context* cx, Node* goalscar, List* module);
extern int CompGetVar(Context* cx, Node* goalscar, List* module);
extern int CompAddVar(Context* cx, Node* goalscar, List* module);
extern int CompCheckVar(Context* cx, Node* goalscar, List* module);
extern int CompNewFunc(Context* cx, Node* goalscar, List* module);
extern int CompEndFunc(Context* cx, Node* goalscar, List* module);
extern int CompStructRecord(Context* cx, Node* goalscar, List* module);


#endif

