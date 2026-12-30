
#ifndef DSA_QUEUE_H
#define DSA_QUEUE_H

#include <stddef.h>

typedef struct Queue {
    size_t size;
    size_t capacity;
    size_t front;
    size_t back;
    void *data[];
} Queue;

Queue *queue_create(int capacity);
void enqueue(Queue *q, void *val);
void *dequeue(Queue *q);
void queue_print_int(Queue *q);

#endif /* DSA_QUEUE_H */
