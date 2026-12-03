# Unit 08 Answers & Explanations

All code solutions below match `solutions.c` verbatim (compiled cleanly under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Paper Traces

### Problem 1: Separate Chaining (`h(k) = k % 5`)
Indices: `12%5=2`, `7%5=2`, `15%5=0`, `22%5=2`, `3%5=3`, `17%5=2`. Front-insertion reverses arrival order within each chain:
```text
[0] -> [15] -> NULL
[1] -> NULL
[2] -> [17] -> [22] -> [7] -> [12] -> NULL
[3] -> [3] -> NULL
[4] -> NULL
```

### Problem 2: Linear Probing & Tombstones (`h(k) = k % 5`)
1. Inserts (`12->2`, `7->2->3`, `17->2->3->4`, `2->2->3->4->0`):
   - Slot `0`: `OCCUPIED(2)`
   - Slot `1`: `EMPTY`
   - Slot `2`: `OCCUPIED(12)`
   - Slot `3`: `OCCUPIED(7)`
   - Slot `4`: `OCCUPIED(17)`
2. Delete `7`: Slot `3` becomes **`DELETED`**.
3. Search `2`: probes slot `2` (`12 != 2`), slot `3` (`DELETED`, keep probing!), slot `4` (`17 != 2`), wraps to slot `0` (`2 == 2` -> `true` in 4 probes). Had step 2 written `EMPTY` into slot `3`, search would stop at slot `3` and falsely return `false`!

### Problem 3: Load Factor & Ordering Trade-Off
1. Bucket capacities double: `8 -> 16 -> 32 -> ... -> 131,072` (since $100,000 / 0.75 = 133,333$ and $131,072 \times 0.75 = 98,304$, one more double to `262,144`!). Total `rehash_double` calls: **15** times out of `100,000` inserts! Even summing every rehash copy, total rehash node moves are less than $200,000$ ($O(n)$ total amortized!).
2. A good hash function deliberately *scatters* nearby keys across unrelated buckets, erasing sorted order. Printing keys in sorted order from a hash table requires extracting all $n$ keys and sorting them in $O(n \log n)$, whereas a BST already maintains sorted order in $O(n)$ via in-order traversal.

---

## Part B: Coding Solutions

### Problem 4: `poly_hash`

```c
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
```

### Problem 5 & 6: `IntDict`

```c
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
```

### Problem 7: `ProbeSet` with Tombstones

```c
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
```

Watch the subtlety in `pset_insert`: you **cannot** insert immediately at the first `SLOT_DELETED` slot you hit! Why? Because a duplicate copy of `key` might sit two slots further down past that tombstone! Save `first_tomb`, continue probing until `SLOT_EMPTY` (confirming `key` is truly absent), and *then* place `key` into `first_tomb`.

Note also the return-`false` contract: `pset_insert` returns `false` both when `key` is already present and when the fixed-capacity table is completely full (every slot `OCCUPIED` or `DELETED`). Repeated delete/insert churn leaves `SLOT_DELETED` tombstones behind until a rehash or full rebuild clears them all at once, which is exactly why production open-addressing tables rehash on tombstone count as well as on load factor.

### Problem 8: `two_sum_hash`

```c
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
```

Allocating `len * 2 + 1` buckets keeps the load factor $\le 0.5$ cleanly, guaranteeing $O(1)$ expected checks per element without needing rehashing inside `ProbeSet`, and freeing `seen` on *both* return paths (`true` and `false`) prevents leaks. The `long long` `need` closes an integer-overflow hole: `target - a[i]` overflows `int` when the two operands point at opposite extremes (for example `target = INT_MIN` and `a[i] = INT_MAX`), which is Undefined Behavior in C! Computing in `long long` and probing only when `need` fits back into `[INT_MIN, INT_MAX]` keeps every arithmetic step defined. The tests cover both shapes: `{INT_MAX, -1, 5}` with `target = INT_MIN` returns `false` cleanly, and the same array with `target = INT_MAX - 1` finds the pair `INT_MAX + (-1)`.
