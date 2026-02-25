#ifndef POLYNOMIAL_OP_H
#define POLYNOMIAL_OP_H

#include "defines.h"


exit_t calc_polynomial_sum(const node_t *pol1, const node_t *pol2, node_t **res_pol);
exit_t calc_polynomial_by_value(const node_t *pol, int value, int *res);
exit_t calc_polynomial_derivative(const node_t *pol, node_t **der);
exit_t divide_polynomial_by_power(const node_t *pol, node_t **odd_pol, node_t **even_pol);
exit_t free_polynomial(node_t *pol);

#endif
