// 07-linked-structures/01-singly-linked-lists.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct lnode {
  int item;
  struct lnode *next;
};

typedef struct {
  struct lnode *head;
} LList;

void llist_init(LList *lst);
void llist_destroy(LList *lst);
void llist_push_front(LList *lst, int val);
int llist_length(const LList *lst);
int llist_sum(const LList *lst);
bool llist_contains(const LList *lst, int target);
void llist_insert_sorted(LList *lst, int val);
bool llist_remove_first(LList *lst, int target);
void llist_reverse_inplace(LList *lst);

static struct lnode *make_node(int val, struct lnode *next) {
  struct lnode *node = malloc(sizeof(*node));
  // Lesson convention: OOM aborts via assert (production ADTs report the
  // failure with a bool instead, like dynvec_push in Unit 06)!
  assert(node != NULL);
  node->item = val;
  node->next = next;
  return node;
}

void llist_init(LList *lst) {
  assert(lst != NULL);
  lst->head = NULL;
}

// llist_destroy(lst) frees every node in lst safely (saves next BEFORE free!).
// requires: lst != NULL
// effects: frees all nodes and sets lst->head = NULL
// time: O(n)
void llist_destroy(LList *lst) {
  assert(lst != NULL);
  struct lnode *cur = lst->head;
  while (cur != NULL) {
    struct lnode *next = cur->next;
    free(cur);
    cur = next;
  }
  lst->head = NULL;
}

// llist_push_front(lst, val) prepends val at the head in O(1) time.
// Analogous to (cons val lst), except mutating lst->head in place.
void llist_push_front(LList *lst, int val) {
  assert(lst != NULL);
  lst->head = make_node(val, lst->head);
}

int llist_length(const LList *lst) {
  assert(lst != NULL);
  int count = 0;
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    ++count;
  }
  return count;
}

// llist_sum(lst) returns the sum of every item in lst.
// requires: lst != NULL, the sum of elements fits in int
// time: O(n)
int llist_sum(const LList *lst) {
  assert(lst != NULL);
  int total = 0;
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    total += cur->item;
  }
  return total;
}

bool llist_contains(const LList *lst, int target) {
  assert(lst != NULL);
  for (const struct lnode *cur = lst->head; cur != NULL; cur = cur->next) {
    if (cur->item == target) {
      return true;
    }
  }
  return false;
}

// llist_insert_sorted(lst, val) inserts val into a sorted non-decreasing list.
// Uses pointer-to-pointer pp (&lst->head or &cur->next) so inserting before
// head and inserting in the middle follow the EXACT same code path!
// requires: lst != NULL and lst is sorted non-decreasing
// effects: allocates one node and updates lst
// time: O(n)
void llist_insert_sorted(LList *lst, int val) {
  assert(lst != NULL);
  struct lnode **pp = &lst->head;
  while (*pp != NULL && (*pp)->item < val) {
    pp = &((*pp)->next);
  }
  *pp = make_node(val, *pp);
}

// llist_remove_first(lst, target) unlinks and frees the first node matching
// target, returning true if found (false if absent).
// requires: lst != NULL
// effects: frees matching node if found
// time: O(n)
bool llist_remove_first(LList *lst, int target) {
  assert(lst != NULL);
  struct lnode **pp = &lst->head;
  while (*pp != NULL) {
    if ((*pp)->item == target) {
      struct lnode *victim = *pp;
      *pp = victim->next;
      free(victim);
      return true;
    }
    pp = &((*pp)->next);
  }
  return false;
}

// llist_reverse_inplace(lst) reverses pointer links in O(n) time, O(1) space.
// requires: lst != NULL
// effects: rewires all next pointers in lst
void llist_reverse_inplace(LList *lst) {
  assert(lst != NULL);
  struct lnode *prev = NULL;
  struct lnode *cur = lst->head;
  while (cur != NULL) {
    struct lnode *next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  lst->head = prev;
}

int main(void) {
  LList lst;
  llist_init(&lst);
  assert(llist_length(&lst) == 0 && llist_sum(&lst) == 0);

  // 1. Push front builds [30 -> 20 -> 10]
  llist_push_front(&lst, 10);
  llist_push_front(&lst, 20);
  llist_push_front(&lst, 30);
  assert(llist_length(&lst) == 3 && llist_sum(&lst) == 60);
  assert(llist_contains(&lst, 20) && !llist_contains(&lst, 99));

  // 2. Reverse in place -> [10 -> 20 -> 30]
  llist_reverse_inplace(&lst);
  assert(lst.head->item == 10);
  assert(lst.head->next->item == 20);
  assert(lst.head->next->next->item == 30);

  // 3. Sorted insert (before head, middle, tail)
  llist_insert_sorted(&lst, 5);
  llist_insert_sorted(&lst, 25);
  llist_insert_sorted(&lst, 40);
  assert(llist_length(&lst) == 6);
  assert(lst.head->item == 5 && lst.head->next->item == 10);

  // 4. Remove head, middle, absent
  assert(llist_remove_first(&lst, 5));
  assert(llist_remove_first(&lst, 25));
  assert(!llist_remove_first(&lst, 777));
  assert(llist_length(&lst) == 4 && llist_sum(&lst) == 100);

  int final_sum = llist_sum(&lst);
  llist_destroy(&lst);
  assert(lst.head == NULL && llist_length(&lst) == 0);

  printf("01-singly-linked-lists.c: all assertions passed!\n");
  printf("final_sum=%d, list destroyed cleanly.\n", final_sum);
  return 0;
}
