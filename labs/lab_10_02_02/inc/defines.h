#ifndef DEFINES_H
#define DEFINES_H

typedef enum exit_t
{
    OK,
    NULL_PTR_ERR,
    INVALID_COEFF_CNT,
    INVALID_COEFF,
    ALLOC_ERR,
    INVALID_MODE_STR,
    INVALID_VALUE,
    INVALID_INDEX
} exit_t;

typedef enum modes_t
{
    VAL,
    DDX,
    SUM,
    DVD
} modes_t;

typedef struct node_t
{
    int value;
    struct node_t *next;
} node_t;

#endif
