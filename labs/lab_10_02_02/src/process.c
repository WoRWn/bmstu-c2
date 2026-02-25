#include "process.h"
#include <stdio.h>
#include "polynomial_op.h"
#include "polynomial_io.h"

exit_t process_pols_op(node_t **pol_res1, node_t **pol_res2, int val, int *pol_by_val, modes_t mode_type, const node_t *pol1, const node_t *pol2)
{
    exit_t exit_code = OK;
    switch (mode_type)
    {
        case VAL:
            exit_code = calc_polynomial_by_value(pol1, val, pol_by_val);
            break;
        case DDX:
            exit_code = calc_polynomial_derivative(pol1, pol_res1);
            break;
        case SUM:
            exit_code = calc_polynomial_sum(pol1, pol2, pol_res1);
            break;
        case DVD:
            exit_code = divide_polynomial_by_power(pol1, pol_res1, pol_res2);
            break;
    }
    return exit_code;
}

void process_print_res(int pol_by_val, const node_t *pol_res1, const node_t *pol_res2, modes_t mode_type)
{
    switch (mode_type)
    {
        case VAL:
            printf("%d\n", pol_by_val);
            break;
        case DDX:
        case SUM:
            print_polynomial(pol_res1);
            break;
        case DVD:
            print_polynomial(pol_res1);
            print_polynomial(pol_res2);
            break;
    }
}

void process_free_pols(node_t *pol1, node_t *pol2, node_t *pol_res1, node_t *pol_res2)
{
    if (pol1)
        free_polynomial(pol1);
    if (pol2)
        free_polynomial(pol2);
    if (pol_res1)
        free_polynomial(pol_res1);
    if (pol_res2)
        free_polynomial(pol_res2);
}