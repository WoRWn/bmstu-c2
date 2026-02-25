#ifndef FILE_OP_H
#define FILE_OP_H
#include "defines.h"
#include <stdio.h>

exit_t count_nums(FILE *file, size_t *num_cnt);
exit_t input_arr(FILE *file, int *pb, int *pe);
exit_t output_arr(FILE *file, const int *pb, const int *pe);
exit_t file_open(const char *filename, const char *flags, FILE **file);
exit_t file_close(FILE *file);

#endif
