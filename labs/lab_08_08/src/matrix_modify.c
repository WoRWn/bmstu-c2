#include "matrix_modify.h"
#include "matrix_analize.h"
#include "matrix_op.h"
#include <stdio.h>

int add_matrix_rows(mtx_t *matrix, size_t cnt)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK && cnt > 0)
    {
        mtx_t old_matrix;
        exit_code = alloc_matrix(&old_matrix, matrix->rows, matrix->cols);
        if (exit_code == OK)
            exit_code = copy_matrix(&old_matrix, matrix);

        if (exit_code == OK)
        {
            free_matrix(matrix);
            matrix->rows += cnt;
            exit_code = alloc_matrix(matrix, matrix->rows, matrix->cols);
        }
        if (exit_code == OK)
            exit_code = copy_matrix(matrix, &old_matrix);
        if (exit_code == OK)
            for (size_t i = 0; i < cnt; i++)
                for (size_t j = 0; j < matrix->cols; j++)
                {
                    int value;
                    exit_code = calc_matrix_col_geom_mean(&old_matrix, j, &value);
                    if (exit_code == OK)
                        matrix->inner[matrix->rows - cnt + i][j] = value;
                }
        free_matrix(&old_matrix);
    }
    return exit_code;
}

int add_matrix_cols(mtx_t *matrix, size_t cnt)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK && cnt > 0)
    {
        mtx_t old_matrix;
        exit_code = alloc_matrix(&old_matrix, matrix->rows, matrix->cols);
        if (exit_code == OK)
            exit_code = copy_matrix(&old_matrix, matrix);

        if (exit_code == OK)
        {
            free_matrix(matrix);
            matrix->cols += cnt;
            exit_code = alloc_matrix(matrix, matrix->rows, matrix->cols);
        }
        if (exit_code == OK)
            exit_code = copy_matrix(matrix, &old_matrix);
        if (exit_code == OK)
            for (size_t j = 0; j < cnt; j++)
                for (size_t i = 0; i < matrix->rows; i++)
                {
                    int value;
                    exit_code = find_matrix_row_min(&old_matrix, i, &value);
                    if (exit_code == OK)
                        matrix->inner[i][matrix->cols - cnt + j] = value;
                }
        free_matrix(&old_matrix);
    }
    return exit_code;
}

int del_matrix_row_by_index(mtx_t *matrix, size_t index)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;
    else if (index >= matrix->rows)
        exit_code = INDEX_ERR;

    if (exit_code == OK)
    {
        for (size_t i = index + 1; i < matrix->rows; i++)
            matrix->inner[i - 1] = matrix->inner[i];
        matrix->rows--;
    }
    return exit_code;
}

int del_matrix_col_by_index(mtx_t *matrix, size_t index)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;
    else if (index >= matrix->cols)
        exit_code = INDEX_ERR;

    if (exit_code == OK)
    {
        for (size_t j = index + 1; j < matrix->cols; j++)
            for (size_t i = 0; i < matrix->rows; i++)
                matrix->inner[i][j - 1] = matrix->inner[i][j];
        matrix->cols--;
    }
    return exit_code;
}
