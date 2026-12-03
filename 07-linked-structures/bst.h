// 07-linked-structures/bst.h
// Interface for an opaque integer Binary Search Tree (BST) ADT.

#ifndef BST_H
#define BST_H

#include <stdbool.h>

typedef struct bst BST;

// bst_create() allocates an empty BST on the heap.
// effects: allocates heap memory; caller must call bst_destroy()
BST *bst_create(void);

// bst_destroy(t) frees every node in t and t itself (no-op if t == NULL).
void bst_destroy(BST *t);

// bst_contains(t, key) returns true iff key is stored in t.
// requires: t != NULL
// time: O(height)
bool bst_contains(const BST *t, int key);

// bst_insert(t, key) inserts key if absent (duplicates ignored).
// requires: t != NULL
// effects: mutates t
// time: O(height)
void bst_insert(BST *t, int key);

// bst_size(t) returns total number of keys in t.
// requires: t != NULL
int bst_size(const BST *t);

// bst_height(t) returns the height of t (0 for empty tree, 1 for leaf).
// requires: t != NULL
int bst_height(const BST *t);

// bst_inorder(t, out, cap) writes up to cap keys in sorted ascending order
// into out and returns how many keys were written.
// requires: t != NULL, (cap == 0 || out != NULL), cap >= 0
int bst_inorder(const BST *t, int out[], int cap);

#endif
