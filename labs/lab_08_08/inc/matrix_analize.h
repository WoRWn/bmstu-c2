#ifndef MATRIX_ANALIZE_H
#define MATRIX_ANALIZE_H
#include "defines.h"
#include <stdio.h>

int find_matrix_row_or_col_by_min(const mtx_t *matrix, size_t *index, int row_or_col);
int calc_matrix_col_geom_mean(const mtx_t *matrix, size_t col_ind, int *geom_mean);
int find_matrix_row_min(const mtx_t *matrix, size_t row_ind, int *min);

#endif
