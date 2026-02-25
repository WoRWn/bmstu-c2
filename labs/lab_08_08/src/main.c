#include "defines.h"
#include "matrix_io.h"
#include "matrix_op.h"
#include <stdio.h>

int main(void)
{
    int exit_code = OK;
    mtx_t matrix_a;
    matrix_a.inner = NULL;
    mtx_t matrix_b;
    matrix_b.inner = NULL;
    mtx_t result;
    result.inner = NULL;
    exit_code = input_matrix(&matrix_a);
    if (exit_code == OK)
        exit_code = input_matrix(&matrix_b);

    if (exit_code == OK)
    {
        exit_code = cut_matrix_to_square(&matrix_a);
        if (exit_code == OK)
            exit_code = cut_matrix_to_square(&matrix_b);
        if (exit_code == OK)
            exit_code = expand_matrixes_to_squares(&matrix_a, &matrix_b);
    }

    if (exit_code == OK)
    {
        int pow_a;
        int pow_b;
        if (scanf("%d%d", &pow_a, &pow_b) != 2 || pow_a < 0 || pow_b < 0)
            exit_code = INVALID_POWER;
        else
            exit_code = mult_matrixes_with_powers(&matrix_a, &matrix_b, pow_a, pow_b, &result);
    }

    if (exit_code == OK)
        print_matrix(&result);

    free_matrix(&matrix_a);
    free_matrix(&matrix_b);
    free_matrix(&result);
    return exit_code;
}