/*
 * complex operation program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __COMPLX_H__
#define __COMPLX_H__

extern int CReal(Context* cx, Node* goalscar, List* module);
extern int CImage(Context* cx, Node* goalscar, List* module);

extern int CAbs(Context* cx, Node* goalscar, List* module);
extern int CArg(Context* cx, Node* goalscar, List* module);
extern int CNorm(Context* cx, Node* goalscar, List* module);
extern int CConj(Context* cx, Node* goalscar, List* module);
extern int CPolar(Context* cx, Node* goalscar, List* module);

extern int CSin(Context* cx, Node* goalscar, List* module);
extern int CCos(Context* cx, Node* goalscar, List* module);
extern int CTan(Context* cx, Node* goalscar, List* module);

extern int CASin(Context* cx, Node* goalscar, List* module);
extern int CACos(Context* cx, Node* goalscar, List* module);
extern int CATan(Context* cx, Node* goalscar, List* module);

extern int CSinh(Context* cx, Node* goalscar, List* module);
extern int CCosh(Context* cx, Node* goalscar, List* module);
extern int CTanh(Context* cx, Node* goalscar, List* module);

extern int CASinh(Context* cx, Node* goalscar, List* module);
extern int CACosh(Context* cx, Node* goalscar, List* module);
extern int CATanh(Context* cx, Node* goalscar, List* module);

extern int CLog(Context* cx, Node* goalscar, List* module);
extern int CLog10(Context* cx, Node* goalscar, List* module);

extern int CPow(Context* cx, Node* goalscar, List* module);
extern int CSqrt(Context* cx, Node* goalscar, List* module);
extern int CBrt(Context* cx, Node* goalscar, List* module);

extern int CExp(Context* cx, Node* goalscar, List* module);
extern int CExp2(Context* cx, Node* goalscar, List* module);
extern int CExp10(Context* cx, Node* goalscar, List* module);

extern int ATan2(Context* cx, Node* goalscar, List* module);

extern int PI(Context* cx, Node* goalscar, List* module);
extern int E(Context* cx, Node* goalscar, List* module);

#ifndef __MINGW32__
extern int isInf(Context* cx, Node* n, List* module);
extern int isNan(Context* cx, Node* n, List* module);
extern int Finite(Context* cx, Node* n, List* module);
#endif

extern int Int(Context* cx, Node* goalscar, List* module);
extern int Floor(Context* cx, Node* goalscar, List* module);
extern int Ceil(Context* cx, Node* goalscar, List* module);
extern int Trunc(Context* cx, Node* goalscar, List* module);

#endif

