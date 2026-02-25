#include "associative_array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_BUF_SIZE 4

typedef struct
{
    char *key;
    int value;
} elem_t;

struct assoc_array_type
{
    elem_t *data;
    size_t size;
    size_t capacity;
};

static assoc_array_error_t find_index(const assoc_array_t arr, const char *key, size_t *index, int *is_found);

assoc_array_t assoc_array_create(void)
{
    assoc_array_t arr;
    arr = malloc(sizeof(struct assoc_array_type));
    if (arr)
    {
        arr->capacity = MIN_BUF_SIZE;
        arr->size = 0;
        arr->data = malloc(arr->capacity * sizeof(elem_t));
        if (!arr->data)
        {
            free(arr);
            arr = NULL;
        }   
    }
    return arr;
}

void assoc_array_destroy(assoc_array_t *arr)
{
    if (arr && *arr)
    {
        for (size_t i = 0; i < (*arr)->size; i++)
            free((*arr)->data[i].key);
        free((*arr)->data);
        free(*arr);
        *arr = NULL;
    }
}

assoc_array_error_t assoc_array_insert(assoc_array_t arr, const char *key, int num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    size_t index = 0;
    if (!arr || !key || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        int is_found = 0;
        exit_code = find_index(arr, key, &index, &is_found);
        if (exit_code == ASSOC_ARRAY_OK && is_found)
            exit_code = ASSOC_ARRAY_KEY_EXISTS;
    }

    if (exit_code == ASSOC_ARRAY_OK && arr->size >= arr->capacity)
    {
        size_t new_capacity = arr->capacity * 2;
        elem_t *new_data = realloc(arr->data, new_capacity * sizeof(elem_t));
        if (!new_data)
            exit_code = ASSOC_ARRAY_MEM;
        else
        {
            arr->capacity = new_capacity;
            arr->data = new_data;
        }
    }

    if (exit_code == ASSOC_ARRAY_OK)
    {
        char *key_copy = malloc((strlen(key) + 1) * sizeof(char));  
        if (!key_copy)
            exit_code = ASSOC_ARRAY_MEM;
        else
        {
            strcpy(key_copy, key);
            if (index < arr->size)
                memmove(&arr->data[index + 1], &arr->data[index], (arr->size - index) * sizeof(elem_t));
            arr->data[index].key = key_copy;
            arr->data[index].value = num;
            arr->size++;
        }
    }
    return exit_code;
}

assoc_array_error_t assoc_array_find(const assoc_array_t arr, const char *key, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    size_t index = 0;
    if (!arr || !key || !num || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (arr->size == 0)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
    {
        int is_found = 0;
        exit_code = find_index(arr, key, &index, &is_found);
        if (exit_code == ASSOC_ARRAY_OK)
        {
            if (!is_found)
                exit_code = ASSOC_ARRAY_NOT_FOUND;
            else
                *num = &arr->data[index].value;
        }
    }
    return exit_code;
}

assoc_array_error_t assoc_array_remove(assoc_array_t arr, const char *key)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    size_t index = 0;
    if (!arr || !key || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (arr->size == 0)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
    {
        int is_found = 0;
        exit_code = find_index(arr, key, &index, &is_found);
        if (exit_code == ASSOC_ARRAY_OK)
        {
            if (!is_found)
                exit_code = ASSOC_ARRAY_NOT_FOUND;
            else
            {
                free(arr->data[index].key);
                if (index < arr->size - 1)
                    memmove(&arr->data[index], &arr->data[index + 1], (arr->size - index - 1) * sizeof(elem_t));
                arr->size--;    
            }
        }
    }
    return exit_code;
}

assoc_array_error_t assoc_array_clear(assoc_array_t arr)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        for (size_t i = 0; i < arr->size; i++)
            free(arr->data[i].key);
        arr->size = 0;
    }
    return exit_code;
}

assoc_array_error_t assoc_array_each(assoc_array_t arr, void (*action)(const char *key, int *num, void *param), void *param)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !action)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        for (size_t i = 0; i < arr->size; i++)
            action(arr->data[i].key, &arr->data[i].value, param);
    }   
    return exit_code;
}

assoc_array_error_t assoc_array_min(const assoc_array_t arr, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !num)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (arr->size == 0)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
        *num = &arr->data[0].value;
    return exit_code;
}

assoc_array_error_t assoc_array_max(const assoc_array_t arr, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !num)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (arr->size == 0)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else 
        *num = &arr->data[arr->size - 1].value;
    return exit_code;
}

static assoc_array_error_t find_index(const assoc_array_t arr, const char *key, size_t *index, int *is_found)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !key || !index || !is_found)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        size_t left = 0;
        size_t right = arr->size;
        *is_found = 0;
        while (left < right && !*is_found)
        {
            size_t mid = left + (right - left) / 2;
            int cmp = strcmp(arr->data[mid].key, key);
            if (cmp == 0)
            {
                *is_found = 1;
                *index = mid;
            }
            else if (cmp < 0)
                left = mid + 1;
            else
                right = mid;
        }
        if (!*is_found)
            *index = left;
    }
    return exit_code;
}