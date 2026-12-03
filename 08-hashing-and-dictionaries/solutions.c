// 08-hashing-and-dictionaries/solutions.c
// Verified: clang -std=c99 -Wall -Wextra -Werror -pedantic

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------------------------------------------------------------
// Problem 4: Polynomial rolling hash
// ---------------------------------------------------------------------
unsigned long poly_hash(const char *s, unsigned long mod);

// poly_hash(s, mod) computes sum(s[i] * 31^k) % mod cleanly via Horner's rule.
// requires: s != NULL, mod >= 1
unsigned long poly_hash(const char *s, unsigned long mod) {
  assert(s != NULL && mod >= 1);
  unsigned long h = 0;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    h = (h * 31UL + (unsigned char)s[i]) % mod;
  }
  return h;
}

// ---------------------------------------------------------------------
// Problem 5 & 6: IntDict (key -> int value frequency/lookup table)
// ---------------------------------------------------------------------
struct dict_node {
  char *key;
  int val;
  struct dict_node *next;
};

typedef struct {
  struct dict_node **buckets;
  int cap;
} IntDict;

static unsigned long djb2(const char *s) {
  unsigned long h = 5381UL;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    h = ((h << 5) + h) + (unsigned char)s[i];
  }
  return h;
}

static char *copy_cstr(const char *s) {
  size_t n = strlen(s);
  char *p = malloc(n + 1);
  assert(p != NULL);
  for (size_t i = 0; i <= n; ++i) {
    p[i] = s[i];
  }
  return p;
}

IntDict *dict_create(int cap);
void dict_destroy(IntDict *d);
void dict_set(IntDict *d, const char *key, int val);
bool dict_get(const IntDict *d, const char *key, int *out_val);
void dict_increment(IntDict *d, const char *key);

IntDict *dict_create(int cap) {
  assert(cap >= 1);
  IntDict *d = malloc(sizeof(*d));
  assert(d != NULL);
  d->buckets = calloc((size_t)cap, sizeof(*(d->buckets)));
  assert(d->buckets != NULL);
  d->cap = cap;
  return d;
}

void dict_destroy(IntDict *d) {
  if (d == NULL) {
    return;
  }
  for (int b = 0; b < d->cap; ++b) {
    struct dict_node *cur = d->buckets[b];
    while (cur != NULL) {
      struct dict_node *next = cur->next;
      free(cur->key);
      free(cur);
      cur = next;
    }
  }
  free(d->buckets);
  free(d);
}

void dict_set(IntDict *d, const char *key, int val) {
  assert(d != NULL && key != NULL);
  int idx = (int)(djb2(key) % (unsigned long)d->cap);
  for (struct dict_node *cur = d->buckets[idx];
       cur != NULL; cur = cur->next) {
    if (strcmp(cur->key, key) == 0) {
      cur->val = val;
      return;
    }
  }
  struct dict_node *node = malloc(sizeof(*node));
  assert(node != NULL);
  node->key = copy_cstr(key);
  node->val = val;
  node->next = d->buckets[idx];
  d->buckets[idx] = node;
}

bool dict_get(const IntDict *d, const char *key, int *out_val) {
  assert(d != NULL && key != NULL && out_val != NULL);
  int idx = (int)(djb2(key) % (unsigned long)d->cap);
  for (const struct dict_node *cur = d->buckets[idx];
       cur != NULL; cur = cur->next) {
    if (strcmp(cur->key, key) == 0) {
      *out_val = cur->val;
      return true;
    }
  }
  return false;
}

void dict_increment(IntDict *d, const char *key) {
  assert(d != NULL && key != NULL);
  int cur = 0;
  if (dict_get(d, key, &cur)) {
    dict_set(d, key, cur + 1);
  } else {
    dict_set(d, key, 1);
  }
}

// ---------------------------------------------------------------------
// Problem 7: Linear Probing Table with TOMBSTONE deletion
// ---------------------------------------------------------------------
enum slot_state { SLOT_EMPTY = 0, SLOT_OCCUPIED = 1, SLOT_DELETED = 2 };

typedef struct {
  int key;
  enum slot_state state;
} ProbeSlot;

typedef struct {
  ProbeSlot *slots;
  int cap;
} ProbeSet;

ProbeSet *pset_create(int cap);
void pset_destroy(ProbeSet *ps);
bool pset_insert(ProbeSet *ps, int key);
bool pset_contains(const ProbeSet *ps, int key);
bool pset_remove(ProbeSet *ps, int key);

static int hash_int(int key, int cap) {
  unsigned long uk = (unsigned long)(unsigned int)key * 2654435761UL;
  return (int)(uk % (unsigned long)cap);
}

ProbeSet *pset_create(int cap) {
  assert(cap >= 1);
  ProbeSet *ps = malloc(sizeof(*ps));
  assert(ps != NULL);
  ps->slots = calloc((size_t)cap, sizeof(*(ps->slots)));
  assert(ps->slots != NULL);
  ps->cap = cap;
  return ps;
}

void pset_destroy(ProbeSet *ps) {
  if (ps == NULL) {
    return;
  }
  free(ps->slots);
  free(ps);
}

// pset_contains(ps, key) reports whether key is stored in ps.
// Stops ONLY on SLOT_EMPTY, skipping SLOT_DELETED tombstones so keys
// pushed past a deleted slot remain reachable!
// requires: ps != NULL
// time: O(cap)
bool pset_contains(const ProbeSet *ps, int key) {
  assert(ps != NULL);
  int start = hash_int(key, ps->cap);
  for (int step = 0; step < ps->cap; ++step) {
    int idx = (start + step) % ps->cap;
    if (ps->slots[idx].state == SLOT_EMPTY) {
      return false;
    }
    if (ps->slots[idx].state == SLOT_OCCUPIED && ps->slots[idx].key == key) {
      return true;
    }
  }
  return false;
}

// pset_insert(ps, key) inserts key in the first EMPTY or DELETED slot if
// not already present (must still scan past DELETED to check for
// duplicates!). Returns false if key is already present OR if the
// fixed-capacity table is completely full (no EMPTY and no DELETED slot
// anywhere in the probe sequence).
// requires: ps != NULL
// effects: mutates ps (may refill a DELETED tombstone slot!)
// time: O(cap)
bool pset_insert(ProbeSet *ps, int key) {
  assert(ps != NULL);
  int start = hash_int(key, ps->cap);
  int first_tomb = -1;
  for (int step = 0; step < ps->cap; ++step) {
    int idx = (start + step) % ps->cap;
    enum slot_state st = ps->slots[idx].state;
    if (st == SLOT_OCCUPIED && ps->slots[idx].key == key) {
      return false;
    }
    if (st == SLOT_DELETED && first_tomb == -1) {
      first_tomb = idx;
    }
    if (st == SLOT_EMPTY) {
      int dst = (first_tomb != -1) ? first_tomb : idx;
      ps->slots[dst].key = key;
      ps->slots[dst].state = SLOT_OCCUPIED;
      return true;
    }
  }
  if (first_tomb != -1) {
    ps->slots[first_tomb].key = key;
    ps->slots[first_tomb].state = SLOT_OCCUPIED;
    return true;
  }
  return false; // table completely full
}

// pset_remove(ps, key) marks the slot holding key as SLOT_DELETED (a
// tombstone) without clearing its key bytes. Returns true if key was
// found and tombstoned, false if key is absent.
// requires: ps != NULL
// effects: mutates ps (tombstones are only cleared by a rebuild/rehash!)
// time: O(cap)
bool pset_remove(ProbeSet *ps, int key) {
  assert(ps != NULL);
  int start = hash_int(key, ps->cap);
  for (int step = 0; step < ps->cap; ++step) {
    int idx = (start + step) % ps->cap;
    if (ps->slots[idx].state == SLOT_EMPTY) {
      return false;
    }
    if (ps->slots[idx].state == SLOT_OCCUPIED && ps->slots[idx].key == key) {
      ps->slots[idx].state = SLOT_DELETED; // tombstone!
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------------
// Problem 8: Two-sum via integer ProbeSet in O(n) expected time
// ---------------------------------------------------------------------
bool two_sum_hash(const int a[], int len, int target,
                  int *out_a, int *out_b);

bool two_sum_hash(const int a[], int len, int target,
                  int *out_a, int *out_b) {
  assert(len >= 0 && (len == 0 || a != NULL));
  assert(out_a != NULL && out_b != NULL && out_a != out_b);
  if (len < 2) {
    return false;
  }
  ProbeSet *seen = pset_create(len * 2 + 1);
  for (int i = 0; i < len; ++i) {
    // long long guards the subtraction: target - a[i] can overflow int!
    long long need = (long long)target - a[i];
    if (need >= INT_MIN && need <= INT_MAX
        && pset_contains(seen, (int)need)) {
      *out_a = (int)need;
      *out_b = a[i];
      pset_destroy(seen);
      return true;
    }
    pset_insert(seen, a[i]);
  }
  pset_destroy(seen);
  return false;
}

int main(void) {
  // Problem 4: poly_hash
  assert(poly_hash("abc", 101) == poly_hash("abc", 101));
  assert(poly_hash("", 101) == 0);
  assert(poly_hash("abc", 101) < 101);

  // Problem 5 & 6: IntDict frequency counter
  IntDict *freq = dict_create(8);
  const char *tokens[] = {"cat", "dog", "cat", "bird", "cat", "dog"};
  for (int i = 0; i < 6; ++i) {
    dict_increment(freq, tokens[i]);
  }
  int cnt = 0;
  assert(dict_get(freq, "cat", &cnt) && cnt == 3);
  assert(dict_get(freq, "dog", &cnt) && cnt == 2);
  assert(dict_get(freq, "bird", &cnt) && cnt == 1);
  assert(!dict_get(freq, "fish", &cnt));
  dict_destroy(freq);

  // Problem 7: ProbeSet with colliding slots & tombstones (cap = 5)
  ProbeSet *ps = pset_create(5);
  assert(pset_insert(ps, 10));
  assert(pset_insert(ps, 20));
  assert(pset_insert(ps, 30));
  assert(pset_insert(ps, 40));
  assert(pset_remove(ps, 20));
  // 30 and 40 must STILL be reachable across the tombstone at 20!
  assert(pset_contains(ps, 30) && pset_contains(ps, 40));
  assert(!pset_contains(ps, 20));
  assert(pset_insert(ps, 20)); // reuses tombstone
  assert(pset_contains(ps, 20));
  pset_destroy(ps);

  // Problem 8: two_sum_hash
  int nums[] = {7, 1, 9, -2, 4};
  int va = 0;
  int vb = 0;
  assert(two_sum_hash(nums, 5, 7, &va, &vb) && va + vb == 7); // 9 + (-2)
  assert(!two_sum_hash(nums, 5, 100, &va, &vb));

  // Overflow guard: target - a[i] must not wrap around int arithmetic!
  int extreme[] = {INT_MAX, -1, 5};
  assert(!two_sum_hash(extreme, 3, INT_MIN, &va, &vb));
  assert(two_sum_hash(extreme, 3, INT_MAX - 1, &va, &vb));
  assert(va == INT_MAX && vb == -1);

  printf("solutions.c: all assertions passed!\n");
  return 0;
}
