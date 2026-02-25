#ifndef ARR_H
#define ARR_H
#include "defines.h"
#include <stdio.h>

exit_t key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst);
void mysort(void *base, size_t num, size_t size, int (*compare)(const void *, const void *));

#endif
