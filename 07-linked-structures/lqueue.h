// 07-linked-structures/lqueue.h
// Interface for an opaque unbounded FIFO Linked Queue ADT (LQueue).

#ifndef LQUEUE_H
#define LQUEUE_H

#include <stdbool.h>

typedef struct lqueue LQueue;

// lqueue_create() returns an empty heap-allocated queue.
// effects: allocates heap memory; caller must call lqueue_destroy()
LQueue *lqueue_create(void);

// lqueue_destroy(q) frees all queued nodes and q itself (no-op if NULL).
void lqueue_destroy(LQueue *q);

// lqueue_is_empty(q) returns true iff q holds zero items.
// requires: q != NULL
bool lqueue_is_empty(const LQueue *q);

// lqueue_size(q) returns the number of items in q in O(1) time.
// requires: q != NULL
int lqueue_size(const LQueue *q);

// lqueue_enqueue(q, val) adds val to the back of q in O(1) time.
// requires: q != NULL
// effects: mutates q
void lqueue_enqueue(LQueue *q, int val);

// lqueue_front(q) returns the front item without removing it.
// requires: q != NULL, !lqueue_is_empty(q)
int lqueue_front(const LQueue *q);

// lqueue_dequeue(q) removes and returns the front item in O(1) time.
// requires: q != NULL, !lqueue_is_empty(q)
// effects: mutates q
int lqueue_dequeue(LQueue *q);

#endif
