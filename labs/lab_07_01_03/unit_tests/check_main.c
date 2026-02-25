#include "check_arr.h"
#include "check_file_op.h"
#include <stdio.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main(void)
{
    int exit_code = EXIT_SUCCESS;
    exit_code += (check_key() + check_mysort() + check_count_nums() + check_input_arr());
    return (exit_code == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}