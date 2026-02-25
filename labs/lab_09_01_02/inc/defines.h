#ifndef DEFINES_H
#define DEFINES_H

typedef enum exit_t
{
    OK,
    INVALID_ARGS,
    INPUT_ERROR,
    EMPTY_OUTPUT,
    INVALID_PTR,
    ALLOC_ERR,
    NULL_FREE_PTR_ERR,
    END_OF_FILE,
    END_OF_LINE
} exit_t;

enum lims
{
    NAME_LEN = 25
};

typedef struct
{
    char *name;
    double weight;
    double volume;
} product_t;

#endif
