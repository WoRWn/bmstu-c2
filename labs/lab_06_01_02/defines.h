#ifndef DEFINES_H
#define DEFINES_H

typedef enum exit_t
{
    OK_EXIT_CODE,
    INVALID_ARGS_EXIT_CODE,
    INPUT_ERROR_EXIT_CODE,
    EMPTY_OUTPUT_EXIT_CODE,
    INVALID_PTR_EXIT_CODE
} exit_t;

enum lims
{
    NAME_LEN = 25,
    PRODUCTS_CNT = 15
};

typedef struct
{
    char name[NAME_LEN + 1];
    double weight;
    double volume;
} product_t;

#endif
