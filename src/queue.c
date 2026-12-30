#include <dsa/queue.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

Queue *queue_create(int capacity) {
    if (capacity <= 0)
        return NULL;

    Queue *q = malloc(sizeof(Queue) + (capacity * sizeof(void *)));
    if (!q)
        return NULL;

    q->size = 0;
    q->capacity = (size_t)capacity;
    q->front = 0;
    q->back = 0;

    return q;
}

void enqueue(Queue *q, void *val) {
    if (!q || q->size == q->capacity)
        return;

    q->data[q->back] = val;
    q->back = (q->back + 1) % q->capacity; // Fixed precedence
    q->size++;                             // Added size increment
}

void *dequeue(Queue *q) {
    if (!q || q->size == 0) // Fixed empty check
        return NULL;
    void *data = q->data[q->front];

    q->front = (q->front + 1) % q->capacity; // Fixed precedence
    q->size--;                               // Added size decrement
    return data;
}

void queue_print_int(Queue *q) {
    if (!q)
        return;

    // Iterate through all currently valid elements starting from front
    for (size_t i = 0; i < q->size; i++) {
        size_t index = (q->front + i) % q->capacity;
        printf("%d ", *(int *)q->data[index]);
    }
    printf("\n");
}

// int main() {
//     Queue *q = queue_create(5);
//     int data[] = {10, 20, 30, 40, 50};
//     enqueue(q, &data[0]);
//     enqueue(q, &data[1]);
//     enqueue(q, &data[2]);
//     enqueue(q, &data[3]);
//
//     queue_print_int(q); // Output: 10 20 30 40 50
//
//     dequeue(q);
//     dequeue(q);
//
//     queue_print_int(q); // Output: 30 40 50
//
//     free(q); // Don't forget to free
//     return 0;
// }
