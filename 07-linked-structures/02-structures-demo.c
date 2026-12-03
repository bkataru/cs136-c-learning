// 07-linked-structures/02-structures-demo.c
// Client exercising opaque LQueue and BST ADTs.
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic \
//          lqueue.c bst.c 02-structures-demo.c

#include <assert.h>
#include <stdio.h>
#include "lqueue.h"
#include "bst.h"

int main(void) {
  // 1. Unbounded linked FIFO queue + empty-then-refill stress check
  LQueue *q = lqueue_create();
  assert(q != NULL && lqueue_is_empty(q));
  lqueue_enqueue(q, 100);
  lqueue_enqueue(q, 200);
  assert(lqueue_front(q) == 100 && lqueue_size(q) == 2);
  assert(lqueue_dequeue(q) == 100);
  assert(lqueue_dequeue(q) == 200);
  assert(lqueue_is_empty(q));

  // Refill after becoming empty (catches dangling q->back bugs!)
  lqueue_enqueue(q, 300);
  lqueue_enqueue(q, 400);
  assert(lqueue_dequeue(q) == 300);
  assert(lqueue_dequeue(q) == 400);
  lqueue_destroy(q);

  // 2. Binary Search Tree (BST)
  BST *t = bst_create();
  assert(t != NULL && bst_size(t) == 0 && bst_height(t) == 0);
  int keys[] = {8, 3, 10, 1, 6, 14, 4, 7, 13, 6}; // note duplicate 6
  for (int i = 0; i < 10; ++i) {
    bst_insert(t, keys[i]);
  }
  assert(bst_size(t) == 9);
  assert(bst_height(t) == 4);
  assert(bst_contains(t, 7) && !bst_contains(t, 5));

  int sorted[9] = {0};
  int written = bst_inorder(t, sorted, 9);
  int exp[] = {1, 3, 4, 6, 7, 8, 10, 13, 14};
  assert(written == 9);
  for (int i = 0; i < 9; ++i) {
    assert(sorted[i] == exp[i]);
  }

  int sz = bst_size(t);
  int h = bst_height(t);
  bst_destroy(t);

  printf("02-structures-demo.c: all assertions passed!\n");
  printf("LQueue FIFO ok; BST size=%d, height=%d, inorder sorted.\n", sz, h);
  return 0;
}
