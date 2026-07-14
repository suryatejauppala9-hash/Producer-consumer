#include <stdio.h>
#include "queue.h"

void initQ(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

bool isFullQ(Queue *q) {
    return q->count == MAX_SIZE;
}

bool isEmptyQ(Queue *q) {
    return q->count == 0;
}

void addQ(Queue *q, int value) {
    if (isFullQ(q)) {
        printf("Queue is full! Cannot add %d\n", value);
        return;
    }
    q->data[q->rear] = value;
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->count++;
}

int deleteQ(Queue *q) {
    if (isEmptyQ(q)) {
        printf("Queue is empty! Cannot delete.\n");
        return -1;
    }
    int value = q->data[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
    return value;
}

int frontQ(Queue *q) {
    if (isEmptyQ(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->data[q->front];
}
