# 08-01: Hash Functions, Separate Chaining, Rehashing, and Probing

**Files:** `hashset.h`, `hashset.c`, `01-hash-tables.c` (compile: `clang -std=c99 -Wall -Wextra -Werror -pedantic hashset.c 01-hash-tables.c`)

## Learning Goals

By the end of this lesson you can:

1. Explain how hashing turns a string or integer into an array bucket index in $O(1)$ expected time.
2. Explain why hash accumulators use **`unsigned long`** instead of signed `int` (avoiding UB on overflow).
3. Implement **separate chaining** with a `calloc` bucket array of linked lists (`HashSet`).
4. Keep chains short via **load factor** ($\alpha = n / m$) checks and **`rehash_double`**.
5. Contrast separate chaining with **linear probing** and explain why deletion in linear probing requires a `DELETED` **tombstone**.

---

## 1. The Big Idea: Computed Indices Instead of Comparisons

Look at how every lookup structure so far found a key:
- Unsorted list / array: compare one by one -> $O(n)$.
- Sorted array / balanced BST: compare `<` or `>`, halving candidates -> $O(\log n)$.

What if you could take `"cherry"`, run a tiny arithmetic formula $h(\text{"cherry"}) \bmod m$, get slot `5`, and jump straight to `buckets[5]` in **$O(1)$**?

A **hash function** maps an arbitrary key (like `"cherry"`) into a large unsigned integer, and `% num_buckets` maps that integer into `[0, num_buckets - 1]`. Look at `hash_str` (the classic `djb2` hash) inside `hashset.c`:

```c
// djb2 hash over unsigned long: unsigned wraparound is well-defined mod 2^w
// in C99 (unlike signed int overflow, which is Undefined Behavior!).
static unsigned long hash_str(const char *s) {
  unsigned long h = 5381UL;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    h = ((h << 5) + h) + (unsigned char)s[i]; // h * 33 + ch
  }
  return h;
}
```

Watch three critical engineering rules in those 8 lines:
1. **Determinism:** Calling `hash_str("cherry")` twice *must* return the exact same integer every time (never mix random numbers or pointer addresses into a string hash!).
2. **`unsigned long`:** `h * 33 + ch` intentionally overflows on long strings. In C99, signed integer overflow is Undefined Behavior, whereas **unsigned overflow is guaranteed wraparound modulo $2^w$ (where $w$ is the bit width of unsigned long, 32 on Windows LLP64 or 64 on Linux/macOS LP64)**.
3. **`(unsigned char)s[i]`:** Keeps negative `char` values from sign-extending into huge negative numbers before converting to `unsigned long`.

---

## 2. Collisions and Separate Chaining

With infinitely many possible strings and only `m = 8` buckets, two distinct keys *will* eventually hash to the same bucket index (**a collision**, guaranteed by the pigeonhole principle).

**Separate chaining** stores a small linked list at every bucket slot:

```text
buckets (calloc'd array of struct hnode *):
  [0] ---> NULL
  [1] ---> [ "apple" | next ] ---> [ "fig" | NULL ]
  [2] ---> [ "banana" | NULL ]
  [3] ---> NULL
  ...
```

Look at the complete `HashSet` struct and ownership helpers in `hashset.c`:

```c
#define INITIAL_BUCKETS 8

struct hnode {
  char *key;
  struct hnode *next;
};

struct hashset {
  struct hnode **buckets;
  int num_buckets;
  int size;
};
```

Notice `struct hashset` stores `struct hnode **buckets`: a heap array of pointers to `struct hnode`! And each `struct hnode` owns a heap copy of `key` (`dup_str`), so mutating or popping a stack buffer in the caller (`char stack_copy[] = "grape";`) cannot corrupt the set!

Check `hashset_contains`, `hashset_insert`, and `hashset_remove`:

```c
bool hashset_contains(const HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  for (const struct hnode *cur = hs->buckets[idx];
       cur != NULL; cur = cur->next) {
    if (strcmp(cur->key, key) == 0) {
      return true;
    }
  }
  return false;
}

bool hashset_insert(HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  if (hashset_contains(hs, key)) {
    return false;
  }
  // Rehash when load factor (size + 1) / num_buckets > 0.75 (3/4)
  if ((hs->size + 1) * 4 > hs->num_buckets * 3) {
    rehash_double(hs);
  }
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  struct hnode *node = malloc(sizeof(*node));
  assert(node != NULL);
  node->key = dup_str(key);
  node->next = hs->buckets[idx];
  hs->buckets[idx] = node;
  ++hs->size;
  return true;
}

bool hashset_remove(HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  struct hnode **pp = &hs->buckets[idx];
  while (*pp != NULL) {
    if (strcmp((*pp)->key, key) == 0) {
      struct hnode *victim = *pp;
      *pp = victim->next;
      free(victim->key);
      free(victim);
      --hs->size;
      return true;
    }
    pp = &((*pp)->next);
  }
  return false;
}
```

And notice `hashset_destroy`: walk every bucket `0 .. num_buckets - 1`, walk its chain freeing `cur->key` *before* `cur` (inside-out!), free `hs->buckets`, then free `hs`:

```c
void hashset_destroy(HashSet *hs) {
  if (hs == NULL) {
    return;
  }
  for (int b = 0; b < hs->num_buckets; ++b) {
    struct hnode *cur = hs->buckets[b];
    while (cur != NULL) {
      struct hnode *next = cur->next;
      free(cur->key);
      free(cur);
      cur = next;
    }
  }
  free(hs->buckets);
  free(hs);
}
```

The same chaining skeleton also builds a **dictionary**: give each node a value field next to `key`, and a string-to-`int` dictionary (`IntDict` in `assignments.md` Problems 5 & 6 and `solutions.c`) follows immediately, with `dict_set` updating an existing node's value in place or inserting a new node, `dict_get` writing `*out_val` on a hit, and `dict_increment` turning the pair into a word-frequency counter. Set vs. dictionary is then purely a question of what the node stores.

---

## 3. Load Factor ($\alpha$) and Rehashing

Suppose you keep `num_buckets = 8` fixed and insert `8,000` keys! Each bucket chain grows to average length $\alpha = \frac{n}{m} = \frac{8000}{8} = 1,000$, turning lookup right back into **$O(n)$** linked-list search!

The ratio $\alpha = \frac{\text{size}}{\text{num\_buckets}}$ is the **load factor** (the average chain length under a uniform hash). By doubling `num_buckets` whenever $\alpha > 0.75$ (checked cleanly with integer math `(size + 1) * 4 > num_buckets * 3` to avoid floats!), the average chain stays shorter than 1 element, preserving **$O(1)$ expected time**!

Look at `rehash_double` in `hashset.c`:

```c
static void rehash_double(HashSet *hs) {
  int new_cap = hs->num_buckets * 2;
  struct hnode **new_buckets = calloc((size_t)new_cap, sizeof(*new_buckets));
  assert(new_buckets != NULL);
  for (int b = 0; b < hs->num_buckets; ++b) {
    struct hnode *cur = hs->buckets[b];
    while (cur != NULL) {
      struct hnode *next = cur->next;
      int idx = (int)(hash_str(cur->key) % (unsigned long)new_cap);
      cur->next = new_buckets[idx];
      new_buckets[idx] = cur; // move existing node directly, zero key copies!
      cur = next;
    }
  }
  free(hs->buckets);
  hs->buckets = new_buckets;
  hs->num_buckets = new_cap;
}
```

Notice two subtle points:
1. You **cannot** just `realloc(hs->buckets, ...)` and leave existing nodes where they sat! Why? Because changing `num_buckets` from `8` to `16` changes `hash_str(key) % 16`! Every existing node must be re-indexed into `new_buckets` using `% new_cap`.
2. Notice `rehash_double` moves each existing `struct hnode *` straight into `new_buckets[idx]` **without calling `malloc` or `dup_str`**, keeping `malloc`/`free` count minimal.

---

## 4. Open Addressing Preview: Linear Probing & Tombstones

Instead of linked lists outside the array, **linear probing** stores keys *directly inside* one flat array of slots:
- To insert `key`, compute `idx = hash(key) % cap`. If `slots[idx]` is occupied by something else, probe `idx + 1`, `idx + 2`, ... (wrapping `% cap`) until finding an empty slot.
- **Deletion trap!** Suppose `A` and `B` both hashed to slot `2`, so `A` took `2` and `B` probed into `3`. Now you delete `A` by marking slot `2` as `EMPTY`. What happens when someone later searches for `B`? Search hashes `B` to `2`, sees `EMPTY`, and **falsely concludes `B` is absent**!
- **Fix:** Mark deleted slots with a third **`DELETED` (tombstone)** state: searches *skip past* `DELETED` and stop only on `EMPTY`, while inserts can *reuse* `DELETED` slots once they finish checking for duplicates! You will build a complete linear-probing `ProbeSet` in `assignments.md` Problem 7.

### Worked trace: 5 slots, $h(k) = k \bmod 5$

Insert `12, 7, 17`, delete `7`, then search `17`. Every step follows the one rule: *probe forward on collision, never stop on `DELETED`*.

```text
Step 1: insert 12 -> h(12) = 12 % 5 = 2, slot 2 is EMPTY
  [0] EMPTY          [1] EMPTY          [2] OCCUPIED(12)
  [3] EMPTY          [4] EMPTY

Step 2: insert 7 -> h(7) = 2, slot 2 OCCUPIED -> probe 3, EMPTY
  [0] EMPTY          [1] EMPTY          [2] OCCUPIED(12)
  [3] OCCUPIED(7)    [4] EMPTY

Step 3: insert 17 -> h(17) = 2 -> slot 2 OCCUPIED -> slot 3 OCCUPIED
        -> probe 4, EMPTY
  [0] EMPTY          [1] EMPTY          [2] OCCUPIED(12)
  [3] OCCUPIED(7)    [4] OCCUPIED(17)

Step 4: delete 7 -> mark slot 3 DELETED (do NOT write EMPTY!)
  [0] EMPTY          [1] EMPTY          [2] OCCUPIED(12)
  [3] DELETED        [4] OCCUPIED(17)

Step 5: search 17 -> h(17) = 2: slot 2 holds 12 (keep probing!),
        slot 3 is DELETED (skip it!), slot 4 holds 17 -> found in
        3 probes.
```

Watch what step 5 would do if step 4 had written `EMPTY` into slot `3`: the search would stop at the first `EMPTY` and **falsely report `17` absent**, even though `17` sits one slot further on. The tombstone keeps the probe chain connected; the cost is that `DELETED` slots stay reserved until a rehash or full rebuild clears them all at once.

---

## Gotchas Checklist

1. **Checking pointer equality `cur->key == key` instead of `strcmp(cur->key, key) == 0`:** Fails as soon as the caller passes a stack string `"grape"` with a different address!
2. **Storing `node->key = key;` directly without copying (`dup_str`):** If the caller reuses or frees the string buffer after calling `hashset_insert`, `hs` holds a dangling pointer!
3. **Using `realloc` alone to resize a hash table without re-bucketing:** Breaks `hash % new_cap` lookups for every previously inserted key.
4. **Clearing a deleted linear-probing slot to `EMPTY`:** Orphans keys further down the probe chain. Always use a `DELETED` tombstone.

## Fun Hook

Even an $O(1)$ hash table has an adversarial $O(n)$ worst case: if a malicious attacker crafts 50,000 strings that all collide into bucket `0` of a deterministic `djb2` hash, a web server spends seconds walking one giant linked list per request (a **HashDoS** denial-of-service attack!). Real-world languages like Python, Rust, and Perl randomize a secret per-process hash seed at startup specifically to defeat HashDoS.
