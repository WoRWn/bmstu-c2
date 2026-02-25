#ifndef ARR_H
#define ARR_H

#include "defines.h"
#include <stdio.h>

exit_t key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst);
void mysort(void *base, size_t num, size_t size, int (*compare)(const void *, const void *));
exit_t count_nums(FILE *file, size_t *num_cnt);
exit_t input_arr(FILE *file, int *pb, int *pe);
exit_t output_arr(FILE *file, const int *pb, const int *pe);
exit_t filter_arr(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst);

#endif
