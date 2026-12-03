// 05-structs-and-modular-adts/cqueue.h
// Interface for a bounded FIFO Circular Queue ADT (ring buffer).

#ifndef CQUEUE_H
#define CQUEUE_H

#include <stdbool.h>

#define CQUEUE_CAP 16

typedef struct {
  int data[CQUEUE_CAP];
  int head;
  int len;
} CircularQueue;

// cq_init(q) initializes *q as an empty queue.
// requires: q != NULL
// effects: mutates *q
// time: O(1)
void cq_init(CircularQueue *q);

// cq_is_empty(q) returns true iff *q holds zero items.
// requires: q != NULL
// time: O(1)
bool cq_is_empty(const CircularQueue *q);

// cq_is_full(q) returns true iff *q holds CQUEUE_CAP items.
// requires: q != NULL
// time: O(1)
bool cq_is_full(const CircularQueue *q);

// cq_size(q) returns the number of items currently in *q.
// requires: q != NULL
// time: O(1)
int cq_size(const CircularQueue *q);

// cq_enqueue(q, val) inserts val at the back of *q in O(1) time.
// requires: q != NULL, !cq_is_full(q)
// effects: mutates *q
// time: O(1)
void cq_enqueue(CircularQueue *q, int val);

// cq_front(q) returns the oldest item without removing it.
// requires: q != NULL, !cq_is_empty(q)
// time: O(1)
int cq_front(const CircularQueue *q);

// cq_dequeue(q) removes and returns the oldest item in O(1) time.
// requires: q != NULL, !cq_is_empty(q)
// effects: mutates *q
// time: O(1)
int cq_dequeue(CircularQueue *q);

#endif
