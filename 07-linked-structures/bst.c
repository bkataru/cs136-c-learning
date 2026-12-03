// 07-linked-structures/bst.c
// Implementation of the opaque Binary Search Tree (BST) ADT.

#include "bst.h"
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

struct bst_node {
  int key;
  struct bst_node *left;
  struct bst_node *right;
};

struct bst {
  struct bst_node *root;
  int count;
};

BST *bst_create(void) {
  BST *t = malloc(sizeof(*t));
  if (t == NULL) {
    return NULL;
  }
  t->root = NULL;
  t->count = 0;
  return t;
}

// Post-order traversal: free children BEFORE parent to avoid use-after-free!
static void destroy_nodes(struct bst_node *n) {
  if (n == NULL) {
    return;
  }
  destroy_nodes(n->left);
  destroy_nodes(n->right);
  free(n);
}

void bst_destroy(BST *t) {
  if (t == NULL) {
    return;
  }
  destroy_nodes(t->root);
  free(t);
}

bool bst_contains(const BST *t, int key) {
  assert(t != NULL);
  const struct bst_node *cur = t->root;
  while (cur != NULL) {
    if (key == cur->key) {
      return true;
    } else if (key < cur->key) {
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  }
  return false;
}

static struct bst_node *insert_node(struct bst_node *n, int key,
                                    bool *added) {
  if (n == NULL) {
    struct bst_node *leaf = malloc(sizeof(*leaf));
    // Lesson convention: OOM aborts via assert (production ADTs report the
    // failure with a bool instead, like dynvec_push in Unit 06)!
    assert(leaf != NULL);
    leaf->key = key;
    leaf->left = NULL;
    leaf->right = NULL;
    *added = true;
    return leaf;
  }
  if (key < n->key) {
    n->left = insert_node(n->left, key, added);
  } else if (key > n->key) {
    n->right = insert_node(n->right, key, added);
  }
  return n;
}

void bst_insert(BST *t, int key) {
  assert(t != NULL);
  bool added = false;
  t->root = insert_node(t->root, key, &added);
  if (added) {
    ++t->count;
  }
}

int bst_size(const BST *t) {
  assert(t != NULL);
  return t->count;
}

static int node_height(const struct bst_node *n) {
  if (n == NULL) {
    return 0;
  }
  int lh = node_height(n->left);
  int rh = node_height(n->right);
  return 1 + ((lh > rh) ? lh : rh);
}

int bst_height(const BST *t) {
  assert(t != NULL);
  return node_height(t->root);
}

static void inorder_fill(const struct bst_node *n, int out[], int cap,
                         int *idx) {
  if (n == NULL || *idx >= cap) {
    return;
  }
  inorder_fill(n->left, out, cap, idx);
  if (*idx < cap) {
    out[*idx] = n->key;
    ++(*idx);
  }
  inorder_fill(n->right, out, cap, idx);
}

int bst_inorder(const BST *t, int out[], int cap) {
  assert(t != NULL && cap >= 0 && (cap == 0 || out != NULL));
  int idx = 0;
  inorder_fill(t->root, out, cap, &idx);
  return idx;
}
