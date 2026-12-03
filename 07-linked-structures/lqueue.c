// 07-linked-structures/lqueue.c
// Implementation of the opaque unbounded FIFO Linked Queue ADT.

#include "lqueue.h"
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

struct qnode {
  int item;
  struct qnode *next;
};

struct lqueue {
  struct qnode *front;
  struct qnode *back;
  int len;
};

LQueue *lqueue_create(void) {
  LQueue *q = malloc(sizeof(*q));
  if (q == NULL) {
    return NULL;
  }
  q->front = NULL;
  q->back = NULL;
  q->len = 0;
  return q;
}

void lqueue_destroy(LQueue *q) {
  if (q == NULL) {
    return;
  }
  struct qnode *cur = q->front;
  while (cur != NULL) {
    struct qnode *next = cur->next;
    free(cur);
    cur = next;
  }
  free(q);
}

bool lqueue_is_empty(const LQueue *q) {
  assert(q != NULL);
  return q->len == 0;
}

int lqueue_size(const LQueue *q) {
  assert(q != NULL);
  return q->len;
}

void lqueue_enqueue(LQueue *q, int val) {
  assert(q != NULL);
  struct qnode *node = malloc(sizeof(*node));
  // Lesson convention: OOM aborts via assert (production ADTs report the
  // failure with a bool instead, like dynvec_push in Unit 06)!
  assert(node != NULL);
  node->item = val;
  node->next = NULL;
  if (q->back == NULL) {
    // Queue was empty: both front and back point to the single node.
    q->front = node;
    q->back = node;
  } else {
    q->back->next = node;
    q->back = node;
  }
  ++q->len;
}

int lqueue_front(const LQueue *q) {
  assert(q != NULL && q->front != NULL);
  return q->front->item;
}

int lqueue_dequeue(LQueue *q) {
  assert(q != NULL && q->front != NULL);
  struct qnode *old_front = q->front;
  int val = old_front->item;
  q->front = old_front->next;
  if (q->front == NULL) {
    // Critical! Clear back when queue becomes empty so back does NOT dangle!
    q->back = NULL;
  }
  free(old_front);
  --q->len;
  return val;
}
