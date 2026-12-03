// 07-linked-structures/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct lnode {
  int item;
  struct lnode *next;
};

struct bst_node {
  int key;
  struct bst_node *left;
  struct bst_node *right;
};

struct lnode *llist_append_tail(struct lnode *head, int val);
struct lnode *llist_remove_all(struct lnode *head, int target);
struct lnode *llist_merge_sorted(struct lnode *a, struct lnode *b);
bool llist_has_cycle(const struct lnode *head);
const struct lnode *llist_middle(const struct lnode *head);
void free_chain(struct lnode *head);

int tree_min(const struct bst_node *root);
int tree_max(const struct bst_node *root);
int tree_count_leaves(const struct bst_node *root);
bool tree_is_valid_bst(const struct bst_node *root);
void free_tree(struct bst_node *root);

static struct lnode *new_lnode(int val, struct lnode *next) {
  struct lnode *n = malloc(sizeof(*n));
  assert(n != NULL);
  n->item = val;
  n->next = next;
  return n;
}

void free_chain(struct lnode *head) {
  while (head != NULL) {
    struct lnode *next = head->next;
    free(head);
    head = next;
  }
}

// llist_append_tail(head, val) appends val at the end and returns new head.
// requires: valid acyclic list starting at head
// effects: allocates one node
// time: O(n)
struct lnode *llist_append_tail(struct lnode *head, int val) {
  struct lnode *tail = new_lnode(val, NULL);
  if (head == NULL) {
    return tail;
  }
  struct lnode *cur = head;
  while (cur->next != NULL) {
    cur = cur->next;
  }
  cur->next = tail;
  return head;
}

// llist_remove_all(head, target) frees every node with item == target and
// returns the updated head pointer.
// time: O(n)
struct lnode *llist_remove_all(struct lnode *head, int target) {
  struct lnode **pp = &head;
  while (*pp != NULL) {
    if ((*pp)->item == target) {
      struct lnode *victim = *pp;
      *pp = victim->next;
      free(victim);
    } else {
      pp = &((*pp)->next);
    }
  }
  return head;
}

// llist_merge_sorted(a, b) splices two sorted lists into one sorted list
// in O(|a| + |b|) time and O(1) extra space (reusing existing nodes!).
// effects: consumes a and b (reuses existing nodes; do not free a or b
//          separately)
struct lnode *llist_merge_sorted(struct lnode *a, struct lnode *b) {
  struct lnode dummy = {0, NULL};
  struct lnode *tail = &dummy;
  while (a != NULL && b != NULL) {
    if (a->item <= b->item) {
      tail->next = a;
      a = a->next;
    } else {
      tail->next = b;
      b = b->next;
    }
    tail = tail->next;
  }
  tail->next = (a != NULL) ? a : b;
  return dummy.next;
}

// llist_has_cycle(head) runs Floyd's Tortoise and Hare in O(n) time, O(1)
// space to detect whether any next pointer loops back onto the list.
bool llist_has_cycle(const struct lnode *head) {
  const struct lnode *slow = head;
  const struct lnode *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      return true;
    }
  }
  return false;
}

// llist_middle(head) returns the middle node (for even length, second mid).
// Returns NULL if head == NULL.
// time: O(n), O(1) space
const struct lnode *llist_middle(const struct lnode *head) {
  const struct lnode *slow = head;
  const struct lnode *fast = head;
  while (fast != NULL && fast->next != NULL) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

static struct bst_node *new_bst_node(int k, struct bst_node *l,
                                     struct bst_node *r) {
  struct bst_node *n = malloc(sizeof(*n));
  assert(n != NULL);
  n->key = k;
  n->left = l;
  n->right = r;
  return n;
}

void free_tree(struct bst_node *root) {
  if (root == NULL) {
    return;
  }
  free_tree(root->left);
  free_tree(root->right);
  free(root);
}

// tree_min(root) returns the smallest key in a non-empty BST by walking left.
// requires: root != NULL, root is a valid BST
int tree_min(const struct bst_node *root) {
  assert(root != NULL);
  while (root->left != NULL) {
    root = root->left;
  }
  return root->key;
}

// tree_max(root) returns the largest key in a non-empty BST by walking right.
// requires: root != NULL, root is a valid BST
int tree_max(const struct bst_node *root) {
  assert(root != NULL);
  while (root->right != NULL) {
    root = root->right;
  }
  return root->key;
}

// tree_count_leaves(root) counts nodes whose left and right are both NULL.
int tree_count_leaves(const struct bst_node *root) {
  if (root == NULL) {
    return 0;
  }
  if (root->left == NULL && root->right == NULL) {
    return 1;
  }
  return tree_count_leaves(root->left) + tree_count_leaves(root->right);
}

static bool valid_bst_range(const struct bst_node *n,
                            long long lo, long long hi) {
  if (n == NULL) {
    return true;
  }
  if (n->key <= lo || n->key >= hi) {
    return false;
  }
  return valid_bst_range(n->left, lo, n->key) &&
         valid_bst_range(n->right, n->key, hi);
}

// tree_is_valid_bst(root) verifies the strict global BST ordering invariant
// (not only local parent-child checks!) using (lo, hi) bounds.
bool tree_is_valid_bst(const struct bst_node *root) {
  return valid_bst_range(root, (long long)INT_MIN - 1, (long long)INT_MAX + 1);
}

int main(void) {
  // Problem 4 & 5: append and remove_all
  struct lnode *h = NULL;
  h = llist_append_tail(h, 5);
  h = llist_append_tail(h, 1);
  h = llist_append_tail(h, 5);
  h = llist_append_tail(h, 2);
  h = llist_append_tail(h, 5);
  h = llist_remove_all(h, 5);
  assert(h != NULL && h->item == 1 && h->next->item == 2);
  assert(h->next->next == NULL);
  free_chain(h);

  // Problem 6: merge_sorted
  struct lnode *a = new_lnode(1, new_lnode(4, new_lnode(7, NULL)));
  struct lnode *b = new_lnode(2, new_lnode(4, new_lnode(9, NULL)));
  struct lnode *m = llist_merge_sorted(a, b);
  int exp[] = {1, 2, 4, 4, 7, 9};
  const struct lnode *cur = m;
  for (int i = 0; i < 6; ++i) {
    assert(cur != NULL && cur->item == exp[i]);
    cur = cur->next;
  }
  assert(cur == NULL);

  // Problem 7 & 8: middle & cycle detection
  assert(llist_middle(m)->item == 4); // 6 items -> index 3 (second 4)
  assert(!llist_has_cycle(m));
  // Temporarily create a cycle: tail points back to 2nd node, test, then break!
  struct lnode *tail = m;
  while (tail->next != NULL) { tail = tail->next; }
  tail->next = m->next;
  assert(llist_has_cycle(m));
  tail->next = NULL; // restore acyclic chain before freeing!
  free_chain(m);

  // Problem 9, 10, 11: BST min, max, leaves, valid_bst
  struct bst_node *good = new_bst_node(10,
      new_bst_node(5,
          new_bst_node(2, NULL, NULL), new_bst_node(7, NULL, NULL)),
      new_bst_node(15, NULL, new_bst_node(20, NULL, NULL)));
  assert(tree_min(good) == 2 && tree_max(good) == 20);
  assert(tree_count_leaves(good) == 3);
  assert(tree_is_valid_bst(good));

  // Classic trap tree: 12 is > 5 (valid locally) but > 10 (invalid globally!)
  struct bst_node *bad = new_bst_node(10,
      new_bst_node(5,
          new_bst_node(2, NULL, NULL), new_bst_node(12, NULL, NULL)),
      new_bst_node(15, NULL, NULL));
  assert(!tree_is_valid_bst(bad));

  free_tree(good);
  free_tree(bad);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
