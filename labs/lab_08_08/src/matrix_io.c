#include "matrix_io.h"
#include "defines.h"
#include "matrix_op.h"
#include <stdio.h>

static int input_matrix_sizes(mtx_t *matrix);

int input_matrix(mtx_t *matrix)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
        exit_code = input_matrix_sizes(matrix);
    if (exit_code == OK)
        exit_code = alloc_matrix(matrix, matrix->rows, matrix->cols);
    if (exit_code == OK)
    {
        for (size_t i = 0; i < matrix->rows; i++)
            for (size_t j = 0; j < matrix->cols; j++)
                if (scanf("%d", &matrix->inner[i][j]) != 1)
                    exit_code = INVALID_MTX_ELEM;
    }
    return exit_code;
}

void print_matrix(const mtx_t *matrix)
{
    for (size_t i = 0; i < matrix->rows; i++)
    {
        for (size_t j = 0; j < matrix->cols; j++)
            printf("%d ", matrix->inner[i][j]);
        printf("\n");
    }
}

static int input_matrix_sizes(mtx_t *matrix)
{
    int exit_code = OK;
    if (matrix == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        int temp_rows;
        int temp_cols;
        if (scanf("%d", &temp_rows) != 1 || !(temp_rows > 0))
            exit_code = INVALID_MTX_ROWS;
        else if (scanf("%d", &temp_cols) != 1 || !(temp_cols > 0))
            exit_code = INVALID_MTX_COLS;
        else
        {
            matrix->rows = (size_t)temp_rows;
            matrix->cols = (size_t)temp_cols;
        }
    }
    return exit_code;
}