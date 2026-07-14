#include "buff.h"

void buffer_init(shared_buffer *b) {
    b->in = 0;
    b->out = 0; 
    b->size = BUFFER_SIZE;
     for (int i = 0; i < BUFFER_SIZE; ++i) b->buf[i] = -1;
}
 
void buffer_put(shared_buffer *b, int item) {
    b->buf[b->in] = item;  
     b->in = (b->in + 1) % b->size;
} 

int buffer_get(shared_buffer *b) {
    int item = b->buf[b->out];
    b->buf[b->out] = -1;
    b->out = (b->out + 1) % b->size; 
    return item; 
}
