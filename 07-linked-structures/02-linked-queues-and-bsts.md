# 07-02: Unbounded Linked Queues and Binary Search Trees (BSTs)

**Files:** `lqueue.h`, `lqueue.c`, `bst.h`, `bst.c`, `02-structures-demo.c` (compile: `clang -std=c99 -Wall -Wextra -Werror -pedantic lqueue.c bst.c 02-structures-demo.c`)

## Learning Goals

By the end of this lesson you can:

1. Maintain both `front` and `back` pointers in an opaque linked FIFO queue (`LQueue`) so enqueue and dequeue both run in **$O(1)$**.
2. Explain the empty-transition dangling pointer bug when `lqueue_dequeue` removes the final node without resetting `q->back = NULL`.
3. Build an opaque **Binary Search Tree (`BST`)** supporting `bst_contains`, `bst_insert`, `bst_height`, and `bst_inorder`.
4. Explain why `bst_destroy` **must** free children in **post-order** (left, right, then node).

---

## 1. Unbounded Linked FIFO Queue (`LQueue`)

In Unit 05, `CircularQueue` gave $O(1)$ enqueue/dequeue up to a fixed limit `CQUEUE_CAP = 16`. What if you want $O(1)$ operations with **no capacity limit**?

Use a singly linked chain with **two** spine pointers inside `struct lqueue` (`lqueue.c`):
- `front` points to the oldest node (where `dequeue` removes).
- `back` points to the newest node (where `enqueue` appends).

```text
+--- struct lqueue -----+
| front: 0x5010 --------+---> [ 100 | next ] ---> [ 200 | NULL ] <--- back (0x5040)
| len: 2                |
+-----------------------+
```

Look closely at the two edge transitions inside `lqueue.c`:

```c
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
```

**Why does `if (q->front == NULL) { q->back = NULL; }` save your program?**
Suppose the queue holds one single node (`front == N1` and `back == N1`), and someone calls `lqueue_dequeue(q)`:
- `q->front` becomes `N1->next` (`NULL`), and `free(N1)` frees that node!
- If you forgot `q->back = NULL;`, **`q->back` still points to freed node `N1`!**
- When the caller next calls `lqueue_enqueue(q, 300)`, `if (q->back == NULL)` is *false*, so `q->back->next = node;` writes into freed memory (**heap use-after-free**)! Notice `02-structures-demo.c` specifically drains the queue to empty and refills it to test that exact transition.

---

## 2. Opaque Binary Search Tree (`BST`)

Recall binary trees from CS 135 (`(make-node val left right)`). A **Binary Search Tree (BST)** enforces one global ordering rule at every node `n`:
- Every key anywhere inside `n->left` is **strictly less** than `n->key`.
- Every key anywhere inside `n->right` is **strictly greater** than `n->key`.

Look at the private layout inside `bst.c`:

```c
struct bst_node {
  int key;
  struct bst_node *left;
  struct bst_node *right;
};

struct bst {
  struct bst_node *root;
  int count;
};
```

### Searching (`bst_contains`) and Inserting (`bst_insert`)

Searching walks straight down one root-to-leaf path in $O(h)$ time ($h = \text{height}$), allocating zero stack frames when written iteratively:

```c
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
```

Inserting uses a clean recursive helper `insert_node` returning the updated subtree root (mirroring CS 135's tree rebuild, except mutating `n->left` / `n->right` in place without allocating ancestor nodes!):

```c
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
```

Look closely at `bool added = false;`: passing `&added` lets `bst_insert` know whether `key` was brand new (so `t->count` increments) or a duplicate already present in the tree (so `t->count` stays unchanged!).

### In-Order Traversal and Post-Order Destruction

Walking `left`, visiting `n->key`, then walking `right` (**in-order traversal**) emits every BST key in **strict ascending sorted order**:

```c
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
```

And freeing every node **must** happen in **post-order** (children first, parent last):

```c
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
```

Try freeing `n` *before* recursing on `n->left` and `n->right` (**pre-order**), and `n->left` reads freed memory immediately (**use-after-free**)! Post-order matches `dynvec_destroy`'s rule: destroy children before destroying the parent.

---

## 3. Preview: Doubly Linked Lists and BST Deletion

Unit 07 stops at singly linked chains and insert-only BSTs. Two structures you will meet in CS 240 and later assignments round out the picture, and both reuse ideas you just learned.

### Doubly linked list: $O(1)$ unlink given the node pointer

Unlinking a node from a singly linked list first requires *finding the previous node* (or running a `**pp` scan), which costs $O(n)$. Adding one backward pointer removes that search entirely:

```text
struct dnode {
  int item;
  struct dnode *prev; // back toward the head side
  struct dnode *next; // forward toward the tail side
};

head -> [30] <---> [20] <---> [10] <- tail
every box holds { prev, item, next }
middle links: [30].next = [20] and [20].prev = [30] (both directions!)
ends:         [30].prev = NULL and [10].next = NULL
```

Handed a pointer `d` straight to any node (even the tail), unlinking never walks the list:

```text
if (d->prev != NULL) { d->prev->next = d->next; } else { head = d->next; }
if (d->next != NULL) { d->next->prev = d->prev; } else { tail = d->prev; }
free(d);
```

Patch the two neighbouring pointers, free, done: $O(1)$ worst case. The price is one extra pointer per node and updating both directions on every insert.

### BST deletion (`bst_remove`): exactly three cases

`bst.c` inserts but never deletes. Once a search finds the victim node `v`, deletion falls into three cases:

1. **0 children (leaf):** free `v` and write `NULL` into the parent slot that pointed to it.
2. **1 child:** splice the child up into the parent's slot, then free `v` (the same shape as `llist_remove_first`).
3. **2 children:** removing `v` outright would orphan two subtrees. Copy the **in-order successor** (the smallest key in `v->right`, found by walking `left` from `v->right` until `NULL`, exactly like `tree_min` in `solutions.c`) into `v->key`, then delete that successor node instead. The successor has no left child by construction, so the recursive delete always lands in case 1 or 2 and terminates.

```text
before:           after copying 12 up:   after freeing the old leaf 12:
     10                  12                     12
    /  \                /  \                   /  \
   5    15             5    15                5    15
       /                   /                       (15 is now a leaf)
      12                  12
```

Deleting the in-order **predecessor** (largest key of the left subtree) works symmetrically; the successor is the classic textbook choice. Trace all three cases on paper now, because a later assignment asks you to implement `bst_remove` in C.

---

## Gotchas Checklist

1. **Forgetting `q->back = NULL` on single-element dequeue:** Causes UAF on the next `enqueue`.
2. **Checking only immediate children (`n->left->key < n->key && n->right->key > n->key`) to validate a BST:** Fails when a deep node on the left subtree exceeds an ancestor higher up! Always carry `(lo, hi)` bounds down the recursion.
3. **Skewed BST degeneration:** Inserting sorted numbers `1, 2, 3, ..., n` builds a one-sided stick of height $n$, turning BST search into $O(n)$ (and risking stack overflow on recursive destruction for huge $n$ unless balanced via AVL/Red-Black trees in CS 240!).
4. **Calling `free(t)` without `destroy_nodes(t->root)`:** Leaks every tree node on the heap while freeing only the 16-byte `struct bst` wrapper!

## Fun Hook

In CS 135, `bst-insert` had to re-allocate every node along the path from the root down to the new leaf because nodes were immutable. In C, `insert_node` touches only one `malloc` for the new leaf and overwrites one existing `left` or `right` pointer along the way, reusing every existing node in place.
