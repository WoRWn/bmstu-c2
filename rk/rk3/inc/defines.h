#ifndef DEFINES_H
#define DEFINES_H
#include <stdio.h>

#define OK 0
#define ALLOC_ERR 1

typedef struct
{
	void** data;
	int head;
	int tail;
	int size;
	int max_size;
} ring_buffer_t;

#endif
