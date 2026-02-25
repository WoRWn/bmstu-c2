#ifndef DEFINES_H
#define DEFINES_H

typedef enum exit_t
{
    OK,
    ALLOC_ERR,
    EMPTY_OUTPUT,
    INVALID_FILE,
    INVALID_DATA,
    EMPTY_FILE,
    NULL_PTR_ARG,
    INVALID_ARGS,
    DL_LOAD_ERR,
    DL_SYM_ERR
} exit_t;

#endif
