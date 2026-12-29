/*
 * token operation program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __TOKEN_H
#define __TOKEN_H

extern int token(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals, List* module);
extern void tokenSkipSpace(Context* cx);

extern int tokenCmpDirect(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals, Node* md);

extern int tokenC(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenEof(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenN(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenA(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenAN(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenLineHead(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenLineEnd(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenCR(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenCNTL(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenSpace(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenPunct(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenStrings(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenWORD(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenWildcard(Context* cx, Node* goalscar, Node* &goalscdr, 
								Node* &goals);
extern int tokenNum(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenSNum(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenFNum(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenSFNum(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenID(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenRange(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals, List* module);
extern int tokenNonRange(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals, List* module);
extern int tokenGettoken(Context* cx, Node* goalscar, Node* &goalscdr, Node* &goals);
extern int tokenSkip(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals, List* module);
extern int tokenSkipCR(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNullLine(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNextChar(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNextStr(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNotNextStr(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNextSyntax(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNotNextSyntax(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenCountIndent(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);
extern int tokenNextIndent(Context* cx, Node* goalscar, Node* &goalscdr, 
						Node* &goals);

#endif
