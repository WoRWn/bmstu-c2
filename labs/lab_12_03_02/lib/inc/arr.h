#ifndef ARR_H
#define ARR_H

#include <stdio.h>

typedef enum
{
    OK,
    INVALID_PARAM,
    INVALID_DST_SIZE
} exit_t;

exit_t create_prime_arr(int *arr, size_t size);
exit_t add_arr_num_after_evens(int *src, size_t src_size, int num, int *dst);
size_t calc_req_arr_size_after_evens(int *arr, size_t size);

#endif