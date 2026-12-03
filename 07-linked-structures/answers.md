# Unit 07 Answers & Explanations

All code solutions below match `solutions.c` verbatim (verified under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Paper Traces

### Problem 1: Reversal Trace
- Start: `prev = NULL`, `cur = [10]->[20]->[30]->NULL`
- After step 1: `next = [20]`, `[10]->NULL`, `prev = [10]`, `cur = [20]`
- After step 2: `next = [30]`, `[20]->[10]->NULL`, `prev = [20]`, `cur = [10]`
- After step 3: `next = NULL`, `[30]->[20]->[10]->NULL`, `prev = [30]`, `cur = NULL`
- Loop exits; `head = prev` points to `[30]->[20]->[10]->NULL`.

### Problem 2: Two Heap Bugs
- **Bug A:** The `for` increment `p = p->next` reads `p->next` **after** `free(p)` already freed `p`! That is a heap **use-after-free**. Save `next = p->next` before `free(p)`.
- **Bug B:** `free(n)` runs **before** `destroy_bst_bad(n->left)` and `destroy_bst_bad(n->right)`, so reading `n->left` and `n->right` reads freed memory (**use-after-free**). Free children first (post-order), then `free(n)`.

### Problem 3: Local vs. Global BST Trap
```text
        10
       /  \
      5    15
     / \
    2   12   <-- 12 > 5 (valid locally!) yet 12 > 10 (invalid in left subtree!)
```
Searching `bst_contains(..., 12)` starts at `10`, sees `12 > 10`, steps **right** to `15`, sees `12 < 15`, hits `NULL`, and falsely returns `false`!

---

## Part B: Coding Solutions

### Problem 4: `llist_append_tail`

```c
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
```

Notice why `llist_append_tail` *returns* `struct lnode *`: when `head == NULL`, the caller's head pointer must update from `NULL` to `tail`.

### Problem 5: `llist_remove_all`

```c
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
```

Subtle point: notice when `(*pp)->item == target`, we do **not** advance `pp = &((*pp)->next)`! Why? Because `*pp` now points to the *next* uninspected node (`victim->next`), which might also equal `target`! Advance `pp` *only* in the `else` branch.

### Problem 6: `llist_merge_sorted`

```c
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
```

A stack dummy head node (`struct lnode dummy`) avoids writing an initial `if (a->item <= b->item)` split just to pick `res_head`, and `dummy` vanishes automatically when the function returns `dummy.next`! Notice `tail->next = (a != NULL) ? a : b;` attaches the remaining sorted chain in $O(1)$ without looping node-by-node. The `effects` line documents the ownership transfer: the merge **consumes** both lists, so the caller must not `free_chain(a)` or `free_chain(b)` afterwards; freeing the merged list once frees every node exactly once.

### Problem 7 & 8: `llist_has_cycle` and `llist_middle`

```c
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
```

Why must `llist_has_cycle` check `slow == fast` **after** advancing `slow` and `fast`, not before? Because both start equal (`head == head`)! And inside a cycle of length $C$, `fast` closes the gap to `slow` by 1 step every iteration, guaranteeing they collide in at most $n$ steps. Also remember: **never** call `free_chain` on a cyclic list without breaking the cycle first (as `solutions.c` does before `free_chain(m)`).

### Problem 9 & 10: `tree_min`, `tree_max`, `tree_count_leaves`

```c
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
```

### Problem 11: `tree_is_valid_bst`

```c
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
```

Using `long long` bounds `(long long)INT_MIN - 1` and `(long long)INT_MAX + 1` lets a root holding `INT_MIN` or `INT_MAX` itself validate cleanly without overflowing!
