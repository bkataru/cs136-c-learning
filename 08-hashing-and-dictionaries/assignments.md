# Unit 08 Assignments: Hashing and Dictionaries

**Rules:**
- Attempt **Part A (Problems 1-3) on paper first** before compiling anything.
- Implement **Part B (Problems 4-8)** in `solutions.c` using C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).
- Every line at most 80 characters. Destroy every hash table and copied string cleanly before `main` returns!

---

## Part A: Paper Bucket & Probing Traces (In-Class)

### Problem 1: Separate Chaining Trace
Suppose $h(k) = k \bmod 5$ on a 5-bucket separate-chaining table pushing new nodes onto the **front** of each bucket (`cur->next = buckets[idx]; buckets[idx] = cur;`). Draw all 5 bucket chains after inserting `12, 7, 15, 22, 3, 17` in that order.

### Problem 2: Linear Probing & Tombstone Trace
Using the same hash $h(k) = k \bmod 5$ on a **5-slot linear-probing** table (`0..4`), trace the state (`EMPTY`, `OCCUPIED(k)`, `DELETED`) of every slot after:
1. Insert `12`, `7`, `17`, `2`.
2. Delete `7`.
3. Search for `2`. How many slots are inspected? What would go wrong if step 2 had set slot `2` to `EMPTY` instead of `DELETED`?

### Problem 3: Load Factor & Worst-Case Collision
1. You insert `100,000` distinct strings into `HashSet` (starting at `8` buckets, doubling on `alpha > 0.75`). Roughly how many `rehash_double` calls happen?
2. Why does a hash table lack `hashset_min` or sorted traversal in $O(n)$ time, whereas a `BST` gives sorted output in $O(n)$?

---

## Part B: Coding Problems

### Problem 4: `poly_hash` *(easy)*
Write `unsigned long poly_hash(const char *s, unsigned long mod)` (`requires: s != NULL, mod >= 1`) evaluating the polynomial rolling hash $\left(\sum_{i=0}^{L-1} s[i] \cdot 31^{L - 1 - i}\right) \bmod \text{mod}$ cleanly using Horner's rule (`h = (h * 31UL + (unsigned char)s[i]) % mod`) with `unsigned long` arithmetic.

### Problem 5 & 6: `IntDict` String-to-Int Dictionary (`dict_create`, `dict_set`, `dict_get`, `dict_increment`, `dict_destroy`) *(medium)*
Implement a separate-chaining dictionary mapping heap-copied string keys to `int` values:
- `dict_set(d, key, val)`: if `key` exists, **update** its value in place without allocating a duplicate node; otherwise insert a new node.
- `dict_get(d, key, out_val)`: returns `true` and writes `*out_val` if found; returns `false` without touching `*out_val` if absent.
- `dict_increment(d, key)`: inserts `key -> 1` if missing, or increments its existing count by 1. (Test a word-frequency count!)

### Problem 7: `ProbeSet` Linear Probing with Tombstones *(challenge)*
Implement an open-addressing integer hash set (`ProbeSet`) using states `{SLOT_EMPTY, SLOT_OCCUPIED, SLOT_DELETED}`:
- `pset_contains`: stops **only** on `SLOT_EMPTY` (or scanning all `cap` slots), stepping over `SLOT_DELETED`.
- `pset_insert`: scans past `SLOT_DELETED` to verify `key` is not already present further down the probe sequence, then inserts into the **first** `SLOT_DELETED` encountered (or the `SLOT_EMPTY` slot if none). Returns `false` if `key` is already present **or** the fixed-capacity table is completely full (no `SLOT_EMPTY` and no `SLOT_DELETED` slot left anywhere in the probe sequence).
- `pset_remove`: marks a found slot as `SLOT_DELETED` (`return true`). Verify in `solutions.c` that deleting an earlier colliding key leaves later keys reachable!

### Problem 8: `two_sum_hash` *(medium-challenge)*
Using `ProbeSet`, write `bool two_sum_hash(const int a[], int len, int target, int *out_a, int *out_b)` finding two elements `a[i]` and `a[j]` (`i != j`) summing to `target` in **$O(\text{len})$ expected time** (improving Unit 04's $O(n \log n)$ / sorted requirement to unsorted input!).
Example: `{7, 1, 9, -2, 4}` with `target = 7` returns `true` with `9` and `-2`.
