#ifndef RING_BUF_H
#define RING_BUF_H

int buf_new(ring_buffer_t** buffer);
void buf_delete(ring_buffer_t** buffer);
int buf_push_front(ring_buffer_t* buffer, void* value);
int buf_push_back(ring_buffer_t* buffer, void* value);
void* buf_pop_front(ring_buffer_t* buffer);
void* buf_pop_back(ring_buffer_t* buffer);
void buf_clear(ring_buffer_t* buffer);

#endif
