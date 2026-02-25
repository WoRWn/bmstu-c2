#ifndef PROCESS_H
#define PROCESS_H

#include "defines.h"

exit_t process_pols_op(node_t **pol_res1, node_t **pol_res2, int val, int *pol_by_val, modes_t mode_type, const node_t *pol1, const node_t *pol2);
void process_print_res(int pol_by_val, const node_t *pol_res1, const node_t *pol_res2, modes_t mode_type);
void process_free_pols(node_t *pol1, node_t *pol2, node_t *pol_res1, node_t *pol_res2);

#endif
