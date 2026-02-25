#include "matrix_op.h"
#include "matrix_analize.h"
#include "matrix_io.h"
#include "matrix_modify.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int mult_matrix(const mtx_t *matrix_a, const mtx_t *matrix_b, mtx_t *result);
static int find_max_four_elems(size_t num1, size_t num2, size_t num3, size_t num4, size_t *max);
static int init_identity_matrix(mtx_t *matrix);
static int calc_matrix_power(const mtx_t *matrix, int power, mtx_t *result);

int alloc_matrix(mtx_t *matrix, size_t rows, size_t cols)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    matrix->inner = NULL;
    if (exit_code == OK)
    {
        matrix->rows = rows;
        matrix->cols = cols;
        matrix->inner = malloc(matrix->rows * sizeof(int *) + matrix->rows * matrix->cols * sizeof(int));
        if (matrix->inner == NULL)
            exit_code = MEMORY_ALLOC_ERR;
        else
        {
            int *data = (int *)(matrix->inner + matrix->rows);
            for (size_t i = 0; i < matrix->rows; i++)
                matrix->inner[i] = data + i * matrix->cols;
        }
    }
    return exit_code;
}

int free_matrix(mtx_t *matrix)
{
    int exit_code = OK;
    if (matrix->inner == NULL)
        exit_code = NULL_FREE_PTR;
    else
    {
        free(matrix->inner);
        matrix->inner = NULL;
    }
    return exit_code;
}

int cut_matrix_to_square(mtx_t *matrix)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        size_t min_ind;
        size_t diff = abs((int)matrix->rows - (int)matrix->cols);
        for (size_t i = 0; i < diff; i++)
            if (matrix->rows > matrix->cols)
            {
                exit_code = find_matrix_row_or_col_by_min(matrix, &min_ind, FIND_ROW);
                if (exit_code == OK)
                    exit_code = del_matrix_row_by_index(matrix, min_ind);
            }
            else if (matrix->rows < matrix->cols)
            {
                exit_code = find_matrix_row_or_col_by_min(matrix, &min_ind, FIND_COL);
                if (exit_code == OK)
                    exit_code = del_matrix_col_by_index(matrix, min_ind);
            }
    }
    return exit_code;
}

int expand_matrixes_to_squares(mtx_t *matrix_a, mtx_t *matrix_b)
{
    int exit_code = OK;
    if (matrix_a == NULL || matrix_b == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        size_t target_size;
        exit_code = find_max_four_elems(matrix_a->rows, matrix_a->cols, matrix_b->rows, matrix_b->cols, &target_size);
        if (exit_code == OK)
        {
            size_t rows_diff_a = target_size - matrix_a->rows;
            size_t cols_diff_a = target_size - matrix_a->cols;
            size_t rows_diff_b = target_size - matrix_b->rows;
            size_t cols_diff_b = target_size - matrix_b->cols;
            exit_code = add_matrix_rows(matrix_a, rows_diff_a);
            if (exit_code == OK)
                exit_code = add_matrix_rows(matrix_b, rows_diff_b);
            if (exit_code == OK)
                exit_code = add_matrix_cols(matrix_a, cols_diff_a);
            if (exit_code == OK)
                exit_code = add_matrix_cols(matrix_b, cols_diff_b);
        }
    }
    return exit_code;
}

int mult_matrixes_with_powers(const mtx_t *matrix_a, const mtx_t *matrix_b, int pow1, int pow2, mtx_t *result)
{
    int exit_code = OK;
    if (result == NULL)
        exit_code = NULL_PTR_ERR;
    else if (pow1 < 0 || pow2 < 0)
        exit_code = INVALID_POWER;
    else if (matrix_a->cols != matrix_b->rows)
        exit_code = NOT_EQUAL_DIMS_ERR;

    if (exit_code == OK)
    {
        mtx_t matrix_a_power;
        exit_code = alloc_matrix(&matrix_a_power, matrix_a->rows, matrix_a->cols);
        if (exit_code == OK)
            exit_code = calc_matrix_power(matrix_a, pow1, &matrix_a_power);

        mtx_t matrix_b_power;
        if (exit_code == OK)
        {
            exit_code = alloc_matrix(&matrix_b_power, matrix_b->rows, matrix_b->cols);
            if (exit_code == OK)
                exit_code = calc_matrix_power(matrix_b, pow2, &matrix_b_power);
        }

        if (exit_code == OK)
        {
            exit_code = alloc_matrix(result, matrix_a->rows, matrix_b->cols);
            if (exit_code == OK)
                exit_code = mult_matrix(&matrix_a_power, &matrix_b_power, result);
        }
        free_matrix(&matrix_a_power);
        free_matrix(&matrix_b_power);
    }
    return exit_code;
}

int copy_matrix(mtx_t *dst_matrix, const mtx_t *src_matrix)
{
    int exit_code = OK;
    if (dst_matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
        for (size_t i = 0; i < src_matrix->rows; i++)
            for (size_t j = 0; j < src_matrix->cols; j++)
                dst_matrix->inner[i][j] = src_matrix->inner[i][j];
    return exit_code;
}

static int calc_matrix_power(const mtx_t *matrix, int power, mtx_t *result)
{
    int exit_code = OK;
    if (result == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        mtx_t temp;
        exit_code = alloc_matrix(&temp, matrix->rows, matrix->cols);
        exit_code = init_identity_matrix(result);
        if (exit_code == OK && power > 0)
            for (size_t i = 0; i < (size_t)power && exit_code == OK; i++)
            {
                exit_code = mult_matrix(result, matrix, &temp);
                if (exit_code == OK)
                    copy_matrix(result, &temp);
            }
        free_matrix(&temp);
    }
    return exit_code;
}

static int mult_matrix(const mtx_t *matrix_a, const mtx_t *matrix_b, mtx_t *result)
{
    int exit_code = OK;
    if (result == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
        for (size_t i = 0; i < matrix_a->rows; i++)
            for (size_t j = 0; j < matrix_b->cols; j++)
            {
                int temp = 0;
                for (size_t k = 0; k < matrix_a->cols; k++)
                    temp += matrix_a->inner[i][k] * matrix_b->inner[k][j];
                result->inner[i][j] = temp;
            }
    return exit_code;
}

static int find_max_four_elems(size_t num1, size_t num2, size_t num3, size_t num4, size_t *max)
{
    int exit_code = OK;
    if (max == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        *max = num1;
        *max = (*max > num2) ? *max : num2;
        *max = (*max > num3) ? *max : num3;
        *max = (*max > num4) ? *max : num4;
    }
    return exit_code;
}

static int init_identity_matrix(mtx_t *matrix)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
        for (size_t i = 0; i < matrix->rows; i++)
            for (size_t j = 0; j < matrix->cols; j++)
                matrix->inner[i][j] = (i == j) ? 1 : 0;
    return exit_code;
}
