// 05-structs-and-modular-adts/cqueue.c
// Implementation of the bounded FIFO Circular Queue ADT.

#include "cqueue.h"
#include <assert.h>
#include <stddef.h>

static bool valid_cq(const CircularQueue *q) {
  return q != NULL && q->head >= 0 && q->head < CQUEUE_CAP &&
         q->len >= 0 && q->len <= CQUEUE_CAP;
}

void cq_init(CircularQueue *q) {
  assert(q != NULL);
  q->head = 0;
  q->len = 0;
}

bool cq_is_empty(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len == 0;
}

bool cq_is_full(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len == CQUEUE_CAP;
}

int cq_size(const CircularQueue *q) {
  assert(valid_cq(q));
  return q->len;
}

void cq_enqueue(CircularQueue *q, int val) {
  assert(valid_cq(q));
  assert(q->len < CQUEUE_CAP);
  int tail = (q->head + q->len) % CQUEUE_CAP;
  q->data[tail] = val;
  ++q->len;
}

int cq_front(const CircularQueue *q) {
  assert(valid_cq(q));
  assert(q->len > 0);
  return q->data[q->head];
}

int cq_dequeue(CircularQueue *q) {
  assert(valid_cq(q));
  assert(q->len > 0);
  int val = q->data[q->head];
  q->head = (q->head + 1) % CQUEUE_CAP;
  --q->len;
  return val;
}
