#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

#define MAX_SIZE 5 

typedef struct {
    int data[MAX_SIZE];
    int front, rear, count;
} Queue;

void initQ(Queue *q);
bool isFullQ(Queue *q);
bool isEmptyQ(Queue *q);
void addQ(Queue *q, int value);
int deleteQ(Queue *q);
int frontQ(Queue *q);

#endif
