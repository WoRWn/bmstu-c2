#ifndef DEFINES_H
#define DEFINES_H
#include <stdio.h>

enum find_target_t
{
    FIND_ROW,
    FIND_COL
};

enum exit_codes
{
    OK,
    INVALID_MTX_ROWS,
    INVALID_MTX_COLS,
    INVALID_MTX_ELEM,
    MEMORY_ALLOC_ERR,
    NULL_FREE_PTR,
    INVALID_POWER,
    NULL_PTR_ERR,
    INDEX_ERR,
    FIND_TARGET_ERR,
    NOT_EQUAL_DIMS_ERR
};

typedef struct
{
    int **inner;
    size_t rows;
    size_t cols;
} mtx_t;

#endif