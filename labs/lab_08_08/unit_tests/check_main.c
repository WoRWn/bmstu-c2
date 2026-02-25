#include "check_matrix_op.h"
#include <stdio.h>

int main(void)
{
    int exit_code = EXIT_SUCCESS;
    exit_code += (check_matrix_op());
    return (exit_code == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}