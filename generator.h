/*
 * generator module program copyright (C) 2009 - 2026 H.Niwa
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


extern int generator_perm_rep(Context* cx, Node* goalscar, List* module);
extern int generator_combi_rep(Context* cx, Node* goalscar, List* module);
extern int generator_permutation(Context* cx, Node* goalscar, List* module);
extern int generator_combination(Context* cx, Node* goalscar, List* module);

extern int generator_permutationAll(Context* cx, Node* goalscar, List* module);
extern int generator_combinationAll(Context* cx, Node* goalscar, List* module);

