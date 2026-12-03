# 04-02: Sorting Algorithms and Trade-Offs

**File:** `02-sorting-algorithms.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Implement and trace **selection sort**, **insertion sort**, **merge sort**, and **median-of-three quicksort**.
2. State the best, average, and worst-case time complexity, extra space complexity, and **stability** of each sort.
3. Explain why insertion sort hits $O(n)$ on nearly sorted inputs and why CS 136 favors it on small arrays.
4. Explain why merge sort's $O(\log n)$ recursion tree fits safely on C's call stack and why `scratch[]` costs $O(n)$ extra memory.
5. Explain why naive last-element quicksort degrades to $O(n^2)$ on sorted data and how median-of-three fixes that common case.

---

## 1. The Four Sorts at a Glance

Before reading a single loop, study the trade-off matrix:

| Algorithm | Best time | Average time | Worst time | Extra space | Stable? |
|---|---|---|---|---|---|
| `selection_sort` | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | No |
| `insertion_sort` | **$O(n)$** | $O(n^2)$ | $O(n^2)$ | $O(1)$ | **Yes** |
| `merge_sort` | $O(n \log n)$ | $O(n \log n)$ | **$O(n \log n)$** | $O(n)$ | **Yes** |
| `quick_sort` | $O(n \log n)$ | **$O(n \log n)$** | $O(n^2)$ | $O(\log n)$ avg stack | No |

**What does "stable" mean?** If two items compare equal (for instance, two student records both scored `85`, `"Alice"` appearing before `"Bob"`), a **stable** sort guarantees `"Alice"` still appears before `"Bob"` afterwards. That matters whenever you sort by a secondary field first and a primary field second!

---

## 2. Quadratic Sorts: Selection vs. Insertion

### Selection Sort ($O(n^2)$ always)

Walk `i` from `0` to `len - 2`. Find the smallest value in the unsorted suffix `a[i..len-1]` and swap it into slot `i`:

```c
// selection_sort(a, len) repeatedly selects the minimum of a[i..len-1]
// and swaps it into position i.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) always, space: O(1), stable: no
void selection_sort(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 0; i < len - 1; ++i) {
    int min_idx = i;
    for (int j = i + 1; j < len; ++j) {
      if (a[j] < a[min_idx]) {
        min_idx = j;
      }
    }
    swap_int(&a[i], &a[min_idx]);
  }
}
```

Look closely at the inner loop: even if `a` is *already completely sorted*, selection sort blindly scans the entire remainder `i + 1 .. len - 1` every time, doing $\frac{n(n-1)}{2}$ comparisons. Notice also `i < len - 1` when `len == 0`: `0 < -1` is `false` because both `i` and `len` are signed `int` (no unsigned underflow!).

### Insertion Sort ($O(n)$ best case, $O(n^2)$ worst case)

Maintain a sorted prefix `a[0..i-1]`. Save `key = a[i]`, slide larger elements right one slot, and drop `key` into its sorted spot:

```c
// insertion_sort(a, len) inserts a[i] leftwards into sorted prefix a[0..i-1].
// Uses strict > so equal elements keep original relative order (stable!).
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) worst/avg, O(len) best (already sorted!), space: O(1)
void insertion_sort(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 1; i < len; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}
```

Trace `{29, 10, 14, 37, 14}`:
- `i = 1`, `key = 10`: shifts `29` right -> `{10, 29, 14, 37, 14}`
- `i = 2`, `key = 14`: shifts `29` right -> `{10, 14, 29, 37, 14}`
- `i = 3`, `key = 37`: `29 > 37` false immediately -> zero shifts! `{10, 14, 29, 37, 14}`
- `i = 4`, `key = 14`: shifts `37`, `29` right; stops at `a[1] = 14` because `14 > 14` is false (preserving stability!) -> `{10, 14, 14, 29, 37}`.

If the input is already sorted, the inner `while` stops after 1 check every time, giving **$O(n)$ total time**.

---

## 3. Merge Sort: Guaranteed $O(n \log n)$ via Divide and Conquer

Merge sort divides `a[lo..hi)` into two halves `[lo, mid)` and `[mid, hi)`, sorts each half recursively, and zips the two sorted halves into `scratch[]` before copying back:

```c
static void merge_halves(int a[], int lo, int mid, int hi, int scratch[]) {
  int i = lo;
  int j = mid;
  int k = lo;
  while (i < mid && j < hi) {
    if (a[i] <= a[j]) { // <= keeps merge sort stable!
      scratch[k++] = a[i++];
    } else {
      scratch[k++] = a[j++];
    }
  }
  while (i < mid) {
    scratch[k++] = a[i++];
  }
  while (j < hi) {
    scratch[k++] = a[j++];
  }
  for (int p = lo; p < hi; ++p) {
    a[p] = scratch[p];
  }
}

static void merge_sort_rec(int a[], int lo, int hi, int scratch[]) {
  if (hi - lo <= 1) {
    return;
  }
  int mid = lo + (hi - lo) / 2;
  merge_sort_rec(a, lo, mid, scratch);
  merge_sort_rec(a, mid, hi, scratch);
  merge_halves(a, lo, mid, hi, scratch);
}

// merge_sort(a, len, scratch) sorts a[0..len-1] via top-down divide &
// conquer using caller-provided scratch buffer of length >= len.
// Notice recursion depth is only ceil(log2 len), safe on C's call stack!
// requires: len >= 0, (len == 0 || (a != NULL && scratch != NULL))
// effects: mutates a[0..len-1] and scratch[0..len-1]
// time: O(len log len) always, space: O(len), stable: yes
void merge_sort(int a[], int len, int scratch[]) {
  assert(len >= 0);
  assert(len == 0 || (a != NULL && scratch != NULL));
  merge_sort_rec(a, 0, len, scratch);
}
```

Draw the recursion tree for $n = 8$:

```text
Level 0:        [0..8)             merge work = 8
               /      \
Level 1:    [0..4)   [4..8)        merge work = 4 + 4 = 8
            /   \    /   \
Level 2:  [0,2)[2,4)[4,6)[6,8)     merge work = 2+2+2+2 = 8
           | ... base cases (size 1) ...
```

Each level across the entire tree touches $n$ elements during `merge_halves`, and there are $\lceil \log_2 n \rceil$ levels before intervals shrink to size 1. Multiplying levels $\times$ work per level gives **$O(n \log n)$ in every case** (worst, average, best). And because `merge_sort_rec` splits by 2 every call, maximum stack depth for $n = 1,000,000$ is only `20` frames!

Why isn't merge sort free? Look at `int scratch[]` in the signature: merging two slices inside the same array cleanly requires $O(n)$ extra buffer space.

---

## 4. Quicksort: Fast In-Place Partitioning and the Pivot Trap

Quicksort avoids the $O(n)$ scratch buffer by picking a **pivot**, partitioning smaller/equal items to the left and larger items to the right in place, and recursing on both sides of the pivot's final resting slot `p`:

```c
// Lomuto partition with median-of-three pivot choice (avoids O(n^2) on
// already-sorted or reverse-sorted inputs!).
static int partition_med3(int a[], int lo, int hi) {
  int mid = lo + (hi - lo) / 2;
  if (a[mid] < a[lo]) { swap_int(&a[mid], &a[lo]); }
  if (a[hi] < a[lo]) { swap_int(&a[hi], &a[lo]); }
  if (a[mid] < a[hi]) { swap_int(&a[mid], &a[hi]); }
  int pivot = a[hi];
  int i = lo;
  for (int j = lo; j < hi; ++j) {
    if (a[j] <= pivot) {
      swap_int(&a[i], &a[j]);
      ++i;
    }
  }
  swap_int(&a[i], &a[hi]);
  return i;
}

static void quick_sort_rec(int a[], int lo, int hi) {
  if (lo >= hi) {
    return;
  }
  int p = partition_med3(a, lo, hi);
  quick_sort_rec(a, lo, p - 1);
  quick_sort_rec(a, p + 1, hi);
}
```

### Why naive pivot selection fails

Suppose you blindly pick `pivot = a[lo]` or `pivot = a[hi]` and hand the function an **already-sorted** array `{1, 2, 3, ..., 100000}`:
- Every single partition splits into `(n - 1)` elements on one side and `0` on the other!
- Total work collapses to $n + (n - 1) + \dots + 1 = O(n^2)$, AND recursion depth hits `n` frames (**stack overflow**)!
- **Median-of-three** sorts `{a[lo], a[mid], a[hi]}` and parks the median in `a[hi]`, turning sorted and reverse-sorted arrays into balanced $O(n \log n)$ splits! (Note: deterministic median-of-three still has an $O(n^2)$ adversarial input, which is why industrial sorts switch to randomized pivots or fallback to heapsort after $2\log n$ depth, known as Introsort.)

---

## Gotchas Checklist

1. **Passing `len` as `hi` vs `len - 1`:** Notice `merge_sort_rec` uses half-open `[lo, hi)` (base case `hi - lo <= 1`, `lo = 0, hi = len`), whereas `quick_sort_rec` uses inclusive `[lo, hi]` (base case `lo >= hi`, `lo = 0, hi = len - 1`). Mixing inclusive and half-open bounds drops or out-of-bounds-reads the last element.
2. **Using `<` instead of `<=` in `merge_halves`:** `if (a[i] <= a[j])` picks from the left half on ties, keeping `merge_sort` stable. Using `<` breaks stability!
3. **Writing `i < len - 1` with `size_t len`:** When `len` is unsigned `size_t` and equals `0`, `len - 1` underflows to `SIZE_MAX`! Here `int len` is signed `int` (`0 < -1` is cleanly `false`).

## Fun Hook

In real C++ and Rust standard libraries, `std::sort` and Timsort do not run pure quicksort or pure merge sort all the way down to arrays of size 1. Once subarrays shrink below ~16-32 elements, they switch to **insertion sort** because tight contiguous loops beat recursion overhead on small cache lines. The "simple" quadratic algorithm you learned in Section 2 finishes the final sprint inside production sorters!
