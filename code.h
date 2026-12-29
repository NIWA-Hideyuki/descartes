/*
 * string code program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __CODE_H
#define __CODE_H

extern char* CharSpace();
extern int CharLen(unsigned char c);
extern Node* CodeChar(char* str);
extern int CodeLen(char* str);
extern void CodeToupper(char* input, char* output);
extern void CodeTolower(char* input, char* output);

#endif

