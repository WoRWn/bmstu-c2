#ifndef MATRIX_OP_H
#define MATRIX_OP_H
#include "defines.h"

int alloc_matrix(mtx_t *matrix, size_t rows, size_t cols);
int free_matrix(mtx_t *matrix);
int cut_matrix_to_square(mtx_t *matrix);
int expand_matrixes_to_squares(mtx_t *matrix_a, mtx_t *matrix_b);
int mult_matrixes_with_powers(const mtx_t *matrix_a, const mtx_t *matrix_b, int pow1, int pow2, mtx_t *result);
int copy_matrix(mtx_t *dst_matrix, const mtx_t *src_matrix);

#endif
