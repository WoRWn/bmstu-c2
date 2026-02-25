#ifndef MATRIX_MODIFY_H
#define MATRIX_MODIFY_H
#include "defines.h"
#include <stdio.h>

int add_matrix_rows(mtx_t *matrix, size_t cnt);
int add_matrix_cols(mtx_t *matrix, size_t cnt);
int del_matrix_row_by_index(mtx_t *matrix, size_t index);
int del_matrix_col_by_index(mtx_t *matrix, size_t index);

#endif
