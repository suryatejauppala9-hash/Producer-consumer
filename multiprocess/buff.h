#ifndef BUFF_H
#define BUFF_H

#define BUFFER_SIZE 5
 
typedef struct {
    int buf[BUFFER_SIZE];
    int in;
    int out;
    int size;  
} shared_buffer;

void buffer_init(shared_buffer *b); 
void buffer_put(shared_buffer *b, int item);
int  buffer_get(shared_buffer *b);  

#endif   
