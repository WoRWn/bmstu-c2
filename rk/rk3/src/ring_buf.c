#include "defines.h"
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

static int buf_resize(ring_buffer_t *buffer);

int buf_new(ring_buffer_t **buffer)
{ 
    int exit_code = OK;
    *buffer = malloc(sizeof(ring_buffer_t));
    if (!*buffer)
        exit_code = ALLOC_ERR;
    else
    { 
        (*buffer)->max_size = SIZE;
        (*buffer)->data = malloc(sizeof(*void) * (*buffer)->max_size);
        if (!(*buffer)->data)
        { 
            free(*buffer);
            exit_code = ALLOC_ERR;
        }
        (*buffer)->size = 0;
        (*buffer)->head = 0;
        (*buffer)->tail = 0;
    }
    return exit_code;
}

void buf_delete(ring_buffer_t **buffer)
{ 
    int exit_code = OK;
    free((*buffer)->data);
    free(*buffer));
    *buffer = NULL;
    return exit_code;
}

int buf_push_front(ring_buffer_t *buffer, void *value)
{ 
    int exit_code = OK;
    if (buffer->size == buffer->max_size)
        exit_code = buf_resize(buffer);
    if (exit_code == OK)
    { 
        buffer->head = (buffer->head - 1 + buffer->max_size) % buffer->max_size;
        buffer->data[buffer->head] = value;
        buffer->size++;
    }
    return exit_code;
}

int buf_push_back(ring_buffer_t *buffer, void *value)
{ 
    int exit_code = OK;
    if (buffer->size == buffer->max_size)
        exit_code = buf_resize(buffer);
    if (exit_code == OK)
    { 
        buffer->data[buffer->tail] = value;
        buffer->tail = (buffer->tail + 1) % buffer->max_size;
        buffer->size++;
    }
    return exit_code;
}

void *buf_pop_front(ring_buffer_t *buffer)
{ 
    void *value = NULL;
    if (buffer->size != 0)
    { 
        value = buffer->data[buffer->head];
        buffer->head = (buffer->head + 1) % buffer->max_size;
        buffer->size--;
    }
    return value;
}

void *buf_pop_back(ring_buffer_t *buffer)
{ 
    void *value = NULL;
    if (buffer->size != 0)
    { 
        buffer->tail = (buffer->tail - 1 + buffer->max_size) % buffer->max_size;
        value = buffer->data[buffer->tail];
        buffer->size--;
    }
    return value;
}

void buf_clear(ring_buffer_t *buffer)
{ 
    buffer->size = 0;
    buffer->head = 0;
    buffer->tail = 0;
}

static int buf_resize(ring_buffer_t *buffer)
{ 
    int exit_code = OK;
    int new_max_size = buffer->max_size * 2;
    void **new_data = malloc(new_max_size * sizeof(*void));
    if (!new_data)
        exit_code = ALLOC_ERR;
    else
    { 
        for (size_t i = 0; i < buffer->size; i++)
        { 
            int index = (buffer->head + i) % buffer->max_size;
            new_data[i] = buffer->data[index];
        }
        free(buffer->data);
        buffer->data = new_data;
        buffer->max_size = new_max_size;
        buffer->head = 0;
        buffer->tail = buffer->size;
    }
    return exit_code;
}
