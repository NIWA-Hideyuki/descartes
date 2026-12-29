/*
 * matrix program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __MATRIX_H__
#define __MATRIX_H__

extern int matrix_zero(Context* cx, Node* goalscar, List* module);
extern int matrix_unit(Context* cx, Node* goalscar, List* module);
extern int matrix_set(Context* cx, Node* goalscar, List* module);
extern int matrix_display(Context* cx, Node* goalscar, List* module);
extern int matrix_equal(Context* cx, Node* goalscar, List* module);
extern int matrix_notequal(Context* cx, Node* goalscar, List* module);
extern int matrix_add(Context* cx, Node* goalscar, List* module);
extern int matrix_sub(Context* cx, Node* goalscar, List* module);
extern int matrix_mul(Context* cx, Node* goalscar, List* module);
extern int matrix_mulscalar(Context* cx, Node* goalscar, List* module);
extern int matrix_divscalar(Context* cx, Node* goalscar, List* module);
extern int matrix_det(Context* cx, Node* goalscar, List* module);
extern int matrix_inv(Context* cx, Node* goalscar, List* module);
extern int matrix_tra(Context* cx, Node* goalscar, List* module);
extern int matrix_expr(Context* cx, Node* goalscar, List* module);
extern int matrix_solve(Context* cx, Node* goalscar, List* module);
extern int matrix_eigen(Context* cx, Node* goalscar, List* module);
extern int matrix_norm(Context* cx, Node* goalscar, List* module);
extern int matrix_cofact(Context* cx, Node* goalscar, List* module);
extern int matrix_adj(Context* cx, Node* goalscar, List* module);
extern int matrix_dimentions(Context* cx, Node* goalscar, List* module);
extern int matrix_getrow(Context* cx, Node* goalscar, List* module);
extern int matrix_getcolumn(Context* cx, Node* goalscar, List* module);
extern int matrix_getrow_column(Context* cx, Node* goalscar, List* module);
extern int matrix_setrow_column(Context* cx, Node* goalscar, List* module);
extern int matrix_swaprow(Context* cx, Node* goalscar, List* module);
extern int matrix_swapcolumn(Context* cx, Node* goalscar, List* module);
extern int matrix_rangerow(Context* cx, Node* goalscar, List* module);
extern int matrix_rangecolumn(Context* cx, Node* goalscar, List* module);
extern int matrix_range(Context* cx, Node* goalscar, List* module);
extern int matrix_random(Context* cx, Node* goalscar, List* module);
extern int matrix_fourier(Context* cx, Node* goalscar, List* module);
extern int matrix_invfourier(Context* cx, Node* goalscar, List* module);
extern int matrix_row_sort_ascending(Context* cx, Node* goalscar, List* module);
extern int matrix_row_sort_descending(Context* cx, Node* goalscar, List* module);
extern int matrix_column_sort_ascending(Context* cx, Node* goalscar, List* module);
extern int matrix_column_sort_descending(Context* cx, Node* goalscar, List* module);
extern int matrix_ismatrix(Context* cx, Node* goalscar, List* module);
extern int matrix_isvector(Context* cx, Node* goalscar, List* module);
extern int matrix_issquare(Context* cx, Node* goalscar, List* module);
extern int matrix_isnull(Context* cx, Node* goalscar, List* module);
extern int matrix_isdiagonal(Context* cx, Node* goalscar, List* module);
extern int matrix_issymmetric(Context* cx, Node* goalscar, List* module);
extern int matrix_isregular(Context* cx, Node* goalscar, List* module);
extern int matrix_issingular(Context* cx, Node* goalscar, List* module);
extern int matrix_copy(Context* cx, Node* goalscar, List* module);

#endif
