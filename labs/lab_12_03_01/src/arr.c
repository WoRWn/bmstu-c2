#include "arr.h"
#include <stdio.h>
#include <stdlib.h>

static exit_t find_last_neg_elem_ptr(const int *pb, const int *pe, const int **ptr_neg);

exit_t filter_arr(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst)
{
    exit_t exit_code = OK;
    if (!pb_src || !pe_src || !pb_dst || !pe_dst)
        exit_code = NULL_PTR_ARG;
    else
    {
        const int *ptr_neg = NULL;
        exit_code = find_last_neg_elem_ptr(pb_src, pe_src, &ptr_neg);
        size_t n;
        if (exit_code == OK)
        {
            n = ptr_neg - pb_src;
            if (n == 0)
                exit_code = EMPTY_OUTPUT;
        }
    
        if (exit_code == OK)
        {
            *pb_dst = malloc(n * sizeof(int));
            if (!*pb_dst)
                exit_code = ALLOC_ERR;
            else
            {
                *pe_dst = *pb_dst + n;
                exit_code = key(pb_src, pe_src, pb_dst, pe_dst);
            }
        }
    }
    return exit_code;
}

exit_t key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst)
{
    exit_t exit_code = OK;
    if (!pb_src || !pe_src || !pb_dst || !pe_dst)
        exit_code = NULL_PTR_ARG;
    else
    {
        int *p_cur_src = (int *)pb_src;
        int *p_cur_dst = *pb_dst;
        while (p_cur_dst < *pe_dst)
        {
            *p_cur_dst = *p_cur_src;
            p_cur_src++;
            p_cur_dst++;
        }
    }
    return exit_code;
}

void mysort(void *base, size_t num, size_t size, int (*compare)(const void *, const void *))
{
    char *pb = (char *)base;
    char *pe = pb + num * size;
    char *pi = pb + size;
    char *key = malloc(num * size);
    while (pi < pe)
    {
        for (size_t k = 0; k < size; k++)
            key[k] = *(pi + k);
        char *pj = pi - size;
        while (pj >= pb && compare(pj, key) > 0)
        {
            for (size_t k = 0; k < size; k++)
                *(pj + size + k) = *(pj + k);
            pj -= size;
        }
        for (size_t k = 0; k < size; k++)
            *(pj + size + k) = key[k];
        pi += size;
    }
    if (key)
        free(key);
}

exit_t count_nums(FILE *file, size_t *num_cnt)
{
    exit_t exit_code = OK;
    if (!file || !num_cnt)
        exit_code = NULL_PTR_ARG;
    else
    {
        int num;
        while (fscanf(file, "%d", &num) == 1)
            (*num_cnt)++;
        if (!feof(file))
            exit_code = INVALID_DATA;
        else if (*num_cnt == 0)
            exit_code = EMPTY_FILE;
    }
    return exit_code;
}

exit_t input_arr(FILE *file, int *pb, int *pe)
{
    exit_t exit_code = OK;
    if (!file || !pb || !pe)
        exit_code = NULL_PTR_ARG;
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
            exit_code = INVALID_DATA;
        else if (p_cur == pb)
            exit_code = EMPTY_FILE;
    }
    return exit_code;
}

exit_t output_arr(FILE *file, const int *pb, const int *pe)
{
    exit_t exit_code = OK;
    if (!file || !pb || !pe)
        exit_code = NULL_PTR_ARG;
    else
    {
        const int *p_cur = pb;
        while (p_cur < pe)
        {
            fprintf(file, "%d ", *p_cur);
            p_cur++;
        }
    }
    return exit_code;
}

static exit_t find_last_neg_elem_ptr(const int *pb, const int *pe, const int **ptr_neg)
{
    exit_t exit_code = OK;
    if (!pb || !pe || !ptr_neg)
        exit_code = NULL_PTR_ARG;
    else
    {
        *ptr_neg = NULL;
        const int *p_cur = pb;
        while (p_cur < pe)
        {
            if (*p_cur < 0)
                *ptr_neg = p_cur;
            p_cur++;
        }
        if (!*ptr_neg)
            *ptr_neg = pe;
    }
    return exit_code;
}
