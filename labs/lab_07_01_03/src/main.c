#include "arr.h"
#include "defines.h"
#include "file_op.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static exit_t check_args(int argc, char **argv, char **input_filename, char **output_filename);
static int compare_int(const void *num1, const void *num2);

int main(int argc, char **argv)
{
    exit_t exit_code = OK_EXIT_CODE;
    char *input_filename;
    char *output_filename;
    exit_code = check_args(argc, argv, &input_filename, &output_filename);

    FILE *input_file = NULL;
    FILE *output_file = NULL;
    size_t num_cnt = 0;
    if (exit_code == OK_EXIT_CODE)
    {
        exit_code = file_open(input_filename, "rt", &input_file);
        if (exit_code == OK_EXIT_CODE)
            exit_code = count_nums(input_file, &num_cnt);
    }

    int *arr = NULL;
    if (exit_code == OK_EXIT_CODE)
    {
        arr = malloc(num_cnt * sizeof(int));
        if (!arr)
            exit_code = MEMORY_ALLOC_ERROR_EXIT_CODE;
    }

    int *pb = arr;
    int *pe = arr + num_cnt;
    if (exit_code == OK_EXIT_CODE)
    {
        fseek(input_file, 0, SEEK_SET);
        exit_code = input_arr(input_file, pb, pe);
    }

    int *pb_dst = NULL;
    int *pe_dst = NULL;
    if (exit_code == OK_EXIT_CODE && argc == 4)
    {
        exit_code = key(pb, pe, &pb_dst, &pe_dst);
        pb = pb_dst;
        pe = pe_dst;
    }

    if (exit_code == OK_EXIT_CODE)
    {
        mysort(pb, pe - pb, sizeof(int), compare_int);
        exit_code = file_open(output_filename, "wt", &output_file);
        if (exit_code == OK_EXIT_CODE)
            exit_code = output_arr(output_file, pb, pe);
    }

    if (pb_dst)
        free(pb_dst);
    if (arr)
        free(arr);
    file_close(input_file);
    file_close(output_file);
    return exit_code;
}

exit_t check_args(int argc, char **argv, char **input_filename, char **output_filename)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (argc == 3 || (argc == 4 && strcmp(argv[3], "f") == 0))
    {
        *input_filename = argv[1];
        *output_filename = argv[2];
    }
    else
        exit_code = WRONG_ARGS_EXIT_CODE;
    return exit_code;
}

int compare_int(const void *num1, const void *num2)
{
    return *(int *)num1 - *(int *)num2;
}
