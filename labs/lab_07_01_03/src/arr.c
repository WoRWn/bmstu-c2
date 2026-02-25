#include "arr.h"
#include "defines.h"
#include <stdio.h>
#include <stdlib.h>

static void find_last_neg_elem_ptr(const int *pb, const int *pe, int **ptr_neg);

exit_t key(const int *pb_src, const int *pe_src, int **pb_dst, int **pe_dst)
{
    exit_t exit_code = OK_EXIT_CODE;

    int *ptr_neg = NULL;
    find_last_neg_elem_ptr(pb_src, pe_src, &ptr_neg);
    size_t n = ptr_neg - pb_src;
    if (n == 0)
        exit_code = EMPTY_OUTPUT_EXIT_CODE;
    else
    {
        *pb_dst = malloc(n * sizeof(int));
        if (!*pb_dst)
            exit_code = MEMORY_ALLOC_ERROR_EXIT_CODE;
        else
        {
            *pe_dst = *pb_dst + n;
            int *p_cur_src = (int *)pb_src;
            int *p_cur_dst = *pb_dst;
            while (p_cur_dst < *pe_dst)
            {
                *p_cur_dst = *p_cur_src;
                p_cur_src++;
                p_cur_dst++;
            }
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

void find_last_neg_elem_ptr(const int *pb, const int *pe, int **ptr_neg)
{
    int *p_cur = (int *)pb;
    while (p_cur < pe)
    {
        if (*p_cur < 0)
            *ptr_neg = p_cur;
        p_cur++;
    }
    if (!*ptr_neg)
        *ptr_neg = (int *)pe;
}
