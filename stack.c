#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

/* Stack structure definition */
struct stack {
    int *data;              // Array to store elements
    size_t capacity;        // Maximum number of elements
    size_t top;             // Current number of elements (index of next free slot)
    size_t pushes;          // Total successful pushes
    size_t pops;            // Total successful pops
    size_t max_size;        // Maximum number of elements stored
};

/* Initialize a new stack */
struct stack *stack_init(size_t capacity) {
    if (capacity == 0) return NULL;

    struct stack *s = malloc(sizeof(struct stack));
    if (!s) return NULL;

    s->data = malloc(sizeof(int) * capacity);
    if (!s->data) {
        free(s);
        return NULL;
    }

    s->capacity = capacity;
    s->top = 0;
    s->pushes = 0;
    s->pops = 0;
    s->max_size = 0;

    return s;
}

/* Free all memory used by the stack */
void stack_cleanup(struct stack *s) {
    if (!s) return;
    free(s->data);
    free(s);
}

/* Print stack statistics to stderr */
void stack_stats(const struct stack *s) {
    if (!s) return;
    fprintf(stderr, "stats %zu %zu %zu\n", s->pushes, s->pops, s->max_size);
}

/* Push item onto the stack */
int stack_push(struct stack *s, int c) {
    if (!s) return 1;
    if (s->top >= s->capacity) return 1; // Stack full

    s->data[s->top++] = c;
    s->pushes++;

    if (s->top > s->max_size)
        s->max_size = s->top;

    return 0; // Success
}

/* Pop item from the stack and return it */
int stack_pop(struct stack *s) {
    if (!s) return -1;
    if (s->top == 0) return -1; // Stack empty

    s->pops++;
    return s->data[--s->top];
}

/* Peek at the top item without removing it */
int stack_peek(const struct stack *s) {
    if (!s) return -1;
    if (s->top == 0) return -1;

    return s->data[s->top - 1];
}

/* Return 1 if empty, 0 if not, -1 on error */
int stack_empty(const struct stack *s) {
    if (!s) return -1;
    return s->top == 0 ? 1 : 0;
}

/* Return current stack size */
size_t stack_size(const struct stack *s) {
    if (!s) return 0;
    return s->top;
}
