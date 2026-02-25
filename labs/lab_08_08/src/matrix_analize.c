#include "defines.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int find_matrix_row_or_col_by_min(const mtx_t *matrix, size_t *index, int row_or_col)
{
    int exit_code = OK;
    if (index == NULL)
        exit_code = NULL_PTR_ERR;
    else if (!(row_or_col == FIND_COL || row_or_col == FIND_ROW))
        exit_code = FIND_TARGET_ERR;

    if (exit_code == OK)
    {
        int min_val = matrix->inner[0][0];
        int min_ind = 0;
        for (size_t j = 0; j < matrix->cols; j++)
            for (size_t i = 0; i < matrix->rows; i++)
                if (matrix->inner[i][j] <= min_val)
                {
                    min_val = matrix->inner[i][j];
                    min_ind = (row_or_col == FIND_ROW) ? i : j;
                }
        *index = min_ind;
    }
    return exit_code;
}

int calc_matrix_col_geom_mean(const mtx_t *matrix, size_t col_ind, int *geom_mean)
{
    int exit_code = OK;
    if (geom_mean == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        double prod = 1;
        for (size_t i = 0; i < matrix->rows; i++)
            prod *= abs(matrix->inner[i][col_ind]);
        double double_geom_mean = pow(prod, 1.0 / matrix->rows);
        *geom_mean = (int)double_geom_mean;
    }
    return exit_code;
}

int find_matrix_row_min(const mtx_t *matrix, size_t row_ind, int *min)
{
    int exit_code = OK;
    if (min == NULL)
        exit_code = NULL_PTR_ERR;

    if (exit_code == OK)
    {
        *min = matrix->inner[row_ind][0];
        for (size_t j = 0; j < matrix->cols; j++)
            if (matrix->inner[row_ind][j] <= *min)
                *min = matrix->inner[row_ind][j];
    }
    return exit_code;
}