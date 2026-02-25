#ifndef DEFINES_H
#define DEFINES_H

typedef struct node_t
{
    void *data;
    struct node_t *next;
} node_t;

typedef struct subject_t
{
    char *name;
    int labs_cnt;
} subject_t;

#define MAX_LABS_CNT 8

typedef enum exit_t
{   
    OK,
    ALLOC_ERR,
    NULL_PTR_ERR,
    FILE_NOT_FOUND_ERR,
    INVALID_ARGS_CNT_ERR,
    INVALID_MODE_ERR,
    INVALID_INPUT_ERR,
    END_OF_FILE,
    END_OF_LINE
} exit_t;

#endif
