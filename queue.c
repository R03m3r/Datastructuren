#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

/* Queue structure */
struct queue {
    int *data;              // Array to store elements
    size_t capacity;        // Maximum number of elements
    size_t front;           // Index of the front element
    size_t rear;            // Index of next free position
    size_t size;            // Current number of elements
    size_t pushes;          // Total successful pushes
    size_t pops;            // Total successful pops
    size_t max_size;        // Maximum number of elements stored
};

/* Initialize a new queue */
struct queue *queue_init(size_t capacity) {
    if (capacity == 0) return NULL;

    struct queue *q = malloc(sizeof(struct queue));
    if (!q) return NULL;

    q->data = malloc(sizeof(int) * capacity);
    if (!q->data) {
        free(q);
        return NULL;
    }

    q->capacity = capacity;
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    q->pushes = 0;
    q->pops = 0;
    q->max_size = 0;

    return q;
}

/* Cleanup queue */
void queue_cleanup(struct queue *q) {
    if (!q) return;
    free(q->data);
    free(q);
}

/* Print queue statistics to stderr */
void queue_stats(const struct queue *q) {
    if (!q) return;
    fprintf(stderr, "stats %zu %zu %zu\n", q->pushes, q->pops, q->max_size);
}

/* Push element to the queue (enqueue) */
int queue_push(struct queue *q, int e) {
    if (!q) return 1;
    if (q->size >= q->capacity) return 1; // Queue full

    q->data[q->rear] = e;
    q->rear = (q->rear + 1) % q->capacity;
    q->size++;
    q->pushes++;

    if (q->size > q->max_size)
        q->max_size = q->size;

    return 0;
}

/* Pop element from the queue (dequeue) */
int queue_pop(struct queue *q) {
    if (!q) return -1;
    if (q->size == 0) return -1; // Queue empty

    int value = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    q->pops++;

    return value;
}

/* Peek at the front element without removing it */
int queue_peek(const struct queue *q) {
    if (!q) return -1;
    if (q->size == 0) return -1;
    return q->data[q->front];
}

/* Return 1 if empty, 0 if not empty, -1 on error */
int queue_empty(const struct queue *q) {
    if (!q) return -1;
    return q->size == 0 ? 1 : 0;
}

/* Return current queue size */
size_t queue_size(const struct queue *q) {
    if (!q) return 0;
    return q->size;
}

