#include "defines.h"
#include <stdio.h>

exit_t count_nums(FILE *file, size_t *num_cnt)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!file)
        exit_code = INVALID_FILE_EXIT_CODE;
    else
    {
        int num;
        while (fscanf(file, "%d", &num) == 1)
            (*num_cnt)++;
        if (!feof(file))
            exit_code = INVALID_DATA_EXIT_CODE;
        else if (*num_cnt == 0)
            exit_code = EMPTY_FILE_EXIT_CODE;
    }
    return exit_code;
}

exit_t input_arr(FILE *file, int *pb, int *pe)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (!file)
        exit_code = INVALID_FILE_EXIT_CODE;
    else
    {
        int *p_cur = pb;
        int num;
        while (fscanf(file, "%d", &num) == 1 && p_cur < pe)
        {
            *p_cur = num;
            p_cur++;
        }
        if (!feof(file))
            exit_code = INVALID_DATA_EXIT_CODE;
        else if (p_cur == pb)
            exit_code = EMPTY_FILE_EXIT_CODE;
    }
    return exit_code;
}

exit_t output_arr(FILE *file, const int *pb, const int *pe)
{
    exit_t exit_code = OK_EXIT_CODE;
    const int *p_cur = pb;
    while (p_cur < pe)
    {
        fprintf(file, "%d ", *p_cur);
        p_cur++;
    }
    return exit_code;
}

exit_t file_open(const char *filename, const char *flags, FILE **file)
{
    exit_t exit_code = OK_EXIT_CODE;
    *file = fopen(filename, flags);
    if (!*file)
        exit_code = INVALID_FILE_EXIT_CODE;
    return exit_code;
}

exit_t file_close(FILE *file)
{
    exit_t exit_code = OK_EXIT_CODE;
    if (file)
        fclose(file);
    else
        exit_code = INVALID_FILE_EXIT_CODE;
    return exit_code;
}
