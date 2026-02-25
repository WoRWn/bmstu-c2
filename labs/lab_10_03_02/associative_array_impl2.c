#include "associative_array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node_t node_t;
struct node_t
{
    char *key;
    int value;
    node_t *next;
};

struct assoc_array_type
{
    node_t *head;
};

assoc_array_t assoc_array_create(void)
{
    assoc_array_t arr;
    arr = malloc(sizeof(struct assoc_array_type));
    if (arr)
        arr->head = NULL;
    return arr;
}

void assoc_array_destroy(assoc_array_t *arr)
{
    if (arr && *arr)
    {
        node_t *cur_node = (*arr)->head;
        while (cur_node)
        {
            node_t *temp = cur_node;
            cur_node = cur_node->next;
            free(temp->key);
            free(temp);
        }
        free(*arr);
        *arr = NULL;
    }
}

assoc_array_error_t assoc_array_insert(assoc_array_t arr, const char *key, int num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !key || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        node_t *cur_node = arr->head;
        while (cur_node && exit_code == ASSOC_ARRAY_OK)
        {
            if (strcmp(cur_node->key, key) == 0)
                exit_code = ASSOC_ARRAY_KEY_EXISTS;
            else
                cur_node = cur_node->next;
        }
    }

    if (exit_code == ASSOC_ARRAY_OK)
    {
        node_t *new_node = malloc(sizeof(node_t));
        if (!new_node)
            exit_code = ASSOC_ARRAY_MEM;
        else
        {
            char *key_copy = malloc((strlen(key) + 1) * sizeof(char));
            if (!key_copy)
            {
                free(new_node);
                exit_code = ASSOC_ARRAY_MEM;
            }
            else
            {
                strcpy(key_copy, key);
                new_node->key = key_copy;
                new_node->value = num;
                new_node->next = NULL;

                if (!arr->head)
                    arr->head = new_node;
                else
                {
                    node_t *last = arr->head;
                    while (last->next)
                        last = last->next;
                    last->next = new_node;
                }
            }
        }
    }
    return exit_code;
}

assoc_array_error_t assoc_array_find(const assoc_array_t arr, const char *key, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !key || !num || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else
    {
        int is_found = 0;
        node_t *cur_node = arr->head;
        while (cur_node && !is_found)
        {
            if (strcmp(cur_node->key, key) == 0)
            {
                *num = &cur_node->value;
                is_found = 1;
            }
            cur_node = cur_node->next;
        }
        if (!is_found)
            exit_code = ASSOC_ARRAY_NOT_FOUND;
    }
    return exit_code;
}

assoc_array_error_t assoc_array_remove(assoc_array_t arr, const char *key)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !key || key[0] == '\0')
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (!arr->head)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
    {
        if (strcmp(arr->head->key, key) == 0)
        {
            node_t *temp = arr->head;
            arr->head = arr->head->next;
            free(temp->key);
            free(temp);
        }
        else
        {
            node_t *prev = arr->head;
            node_t *cur_node = arr->head->next;
            int is_found = 0;
            while (cur_node && !is_found)
            {
                if (strcmp(cur_node->key, key) == 0)
                {
                    is_found = 1;
                    prev->next = cur_node->next;    
                    free(cur_node->key);
                    free(cur_node);
                }
                else
                {
                    prev = cur_node;
                    cur_node = cur_node->next;
                }
            }
            if (!is_found)
                exit_code = ASSOC_ARRAY_NOT_FOUND;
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
        node_t *cur_node = arr->head;
        while (cur_node)
        {
            node_t *temp = cur_node;
            cur_node = cur_node->next;
            free(temp->key);
            free(temp);
        } 
        arr->head = NULL;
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
        node_t *cur_node = arr->head;
        while (cur_node)
        {
            action(cur_node->key, &cur_node->value, param);
            cur_node = cur_node->next;
        }
    }   
    return exit_code;
}

assoc_array_error_t assoc_array_min(const assoc_array_t arr, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !num)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (!arr->head)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
    {
        node_t *min_node = arr->head;
        node_t *cur_node = arr->head->next;
        while (cur_node)
        {
            if (strcmp(cur_node->key, min_node->key) < 0)
                min_node = cur_node;
            cur_node = cur_node->next;
        }
        *num = &min_node->value;    
    }
    return exit_code;
}

assoc_array_error_t assoc_array_max(const assoc_array_t arr, int **num)
{
    assoc_array_error_t exit_code = ASSOC_ARRAY_OK;
    if (!arr || !num)
        exit_code = ASSOC_ARRAY_INVALID_PARAM;
    else if (!arr->head)
        exit_code = ASSOC_ARRAY_NOT_FOUND;
    else
    {
        node_t *max_node = arr->head;
        node_t *cur_node = arr->head->next;
        while (cur_node)
        {
            if (strcmp(cur_node->key, max_node->key) > 0)
                max_node = cur_node;
            cur_node = cur_node->next;
        }
        *num = &max_node->value;    
    }
    return exit_code;
}
