#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include "queue.h"

#define NUM_ITEMS 10
#define PRODUCE_DELAY 1
#define CONSUME_DELAY 1

Queue q;
pthread_mutex_t mutex;
pthread_cond_t notFull;
pthread_cond_t notEmpty;

void* producer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = rand() % 100;

        pthread_mutex_lock(&mutex);
        while (isFullQ(&q))
            pthread_cond_wait(&notFull, &mutex);

        addQ(&q, item);
        printf("Produced: %d\n", item);

        pthread_cond_signal(&notEmpty);
        pthread_mutex_unlock(&mutex);

        sleep(PRODUCE_DELAY);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&mutex);
        while (isEmptyQ(&q))
            pthread_cond_wait(&notEmpty, &mutex);

        int item = deleteQ(&q);
        printf("Consumed: %d\n", item);

        pthread_cond_signal(&notFull);
        pthread_mutex_unlock(&mutex);

        sleep(CONSUME_DELAY);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    initQ(&q);

    pthread_t prodThread, consThread;
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&notFull, NULL);
    pthread_cond_init(&notEmpty, NULL);

    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&notFull);
    pthread_cond_destroy(&notEmpty);

    printf("All items produced and consumed successfully.\n");
    return 0;
}
