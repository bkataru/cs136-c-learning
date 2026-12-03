# Unit 04 Answers & Explanations

All code solutions below match `solutions.c` verbatim (compiled cleanly under `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`).

---

## Part A: Big-O & Complexity Analysis

### Problem 1: Tight Big-O Bounds
1. **Loop A: $O(\log n)$.** `i` doubles (`1, 2, 4, ..., 2^k`) until $2^k \ge n$, taking $\lceil \log_2 n \rceil$ iterations.
2. **Loop B: $O(n \log n)$.** For row `i`, the inner loop runs $\approx \frac{n}{i + 1}$ times. Summing over all $i$:
   $$\sum_{i=0}^{n-1} \frac{n}{i + 1} = n \left(1 + \frac{1}{2} + \frac{1}{3} + \dots + \frac{1}{n}\right) = n H_n \in \Theta(n \log n)$$
   A nested loop is *not* automatically $O(n^2)$!
3. **Loop C: $O(n)$.** For each `i`, the inner loop runs at most **5** iterations (`O(1)`). $n \times 5 = O(n)$.
4. **Hidden `strlen` loop: $O(L^2)$.** `strlen(s)` takes $O(L)$ per call and sits in the `for` continuation test, running $L$ times -> $O(L^2)$. Cache `len` or test `s[i] != '\0'` to restore $O(L)$.

### Problem 2: CS 135 List Reversal vs. C Array Reversal
- `(append xs (list y))` walks every node of `xs` ($O(|xs|)$), so wrapping it inside recursion builds lists of length $1, 2, \dots, n - 1$, summing to $O(n^2)$ time and $O(n^2)$ garbage `cons` nodes.
- Accumulator `reverse-acc` prepends `(cons (first lst) acc)` in $O(1)$ per element, taking $O(n)$ time and $O(n)$ new `cons` space.
- C's `reverse_array` swaps mirrored indices in place in **$O(n)$ time and $O(1)$ extra space** (zero heap or `cons` allocations).

### Problem 3: Midpoint Overflow
- `lo + hi = 3,100,000,000 > 2,147,483,647` (`INT_MAX`). That triggers signed integer overflow (**Undefined Behavior**; in 32-bit wraparound it turns negative: `-1,194,967,296`, dividing to `-597,483,648`!).
- `lo + (hi - lo) / 2 = 1,200,000,000 + 700,000,000 / 2 = 1,550,000,000`, staying safely inside `int` range.

### Problem 4: Sort Selection
1. **`merge_sort`**: guarantees $O(n \log n)$ worst-case time (`quick_sort` has an $O(n^2)$ worst case).
2. **`insertion_sort`**: nearly sorted input runs in $O(n)$ linear time with minimal overhead.
3. **`insertion_sort`**: the only $O(1)$-space **stable** sort among the four! (Selection sort is unstable; merge sort needs $O(n)$ scratch space.)

---

## Part B: Coding Solutions

### Problem 5: `count_occurrences_sorted`

```c
// count_occurrences_sorted(a, len, target) counts copies of target in a
// using two binary searches (upper_bound - lower_bound).
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// time: O(log len)
int count_occurrences_sorted(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  return upper_bound_local(a, len, target) - lower_bound_local(a, len, target);
}
```

Why does naive "binary search to one match, then scan left and right" fail the $O(\log n)$ requirement? Because if all $n$ elements equal `target` (`{2, 2, 2, ..., 2}`), scanning left and right takes $O(n)$! Running `lower_bound` (first index `>= target`) and `upper_bound` (first index `> target`) stays strictly $O(\log n)$.

### Problem 6: `integer_sqrt_bsearch`

```c
// integer_sqrt_bsearch(n) returns floor(sqrt(n)) via binary search without
// multiplying mid * mid (uses mid <= n / mid to stay overflow-free!).
// requires: n >= 0
// time: O(log n)
int integer_sqrt_bsearch(int n) {
  assert(n >= 0);
  if (n <= 1) {
    return n;
  }
  int lo = 1;
  int hi = n;
  int ans = 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (mid <= n / mid) {
      ans = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return ans;
}
```

Checking `mid <= n / mid` (just like `is_prime` in Unit 01!) avoids signed overflow even when `n == INT_MAX` (`2147483647 -> 46340`).

### Problem 7: `find_peak_index`

```c
// find_peak_index(a, len) returns an index p where a[p] is not smaller
// than any existing neighbor in O(log len) time.
// requires: len >= 1, a != NULL
// time: O(log len)
int find_peak_index(const int a[], int len) {
  assert(len >= 1 && a != NULL);
  int lo = 0;
  int hi = len - 1;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < a[mid + 1]) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}
```

Wait: how can binary search work on an **unsorted** array here? Invariant: `[lo, hi]` always contains at least one index whose value rises above its outside border (`a[lo] >= a[lo - 1]` and `a[hi] >= a[hi + 1]`). If `a[mid] < a[mid + 1]`, stepping right to `lo = mid + 1` keeps that invariant alive on a strictly smaller window until `lo == hi` hits a genuine peak!

### Problem 8: `insertion_sort_desc`

```c
// insertion_sort_desc(a, len) sorts a[0..len-1] into non-increasing order.
// requires: len >= 0, (len == 0 || a != NULL)
// effects: mutates a[0..len-1]
// time: O(len^2) worst, O(len) if already descending
void insertion_sort_desc(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 1; i < len; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] < key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}
```

Flip `a[j] > key` to `a[j] < key`: smaller elements shift right, keeping larger ones on the left.

### Problem 9: `merge_sorted_arrays`

```c
// merge_sorted_arrays(a, na, b, nb, out) merges two sorted arrays into out.
// requires: na >= 0, nb >= 0, out has capacity >= na + nb
// effects: mutates out[0..na+nb-1]
// time: O(na + nb)
void merge_sorted_arrays(const int a[], int na,
                         const int b[], int nb, int out[]) {
  assert(na >= 0 && nb >= 0);
  assert(na == 0 || a != NULL);
  assert(nb == 0 || b != NULL);
  assert((na + nb) == 0 || out != NULL);
  int i = 0;
  int j = 0;
  int k = 0;
  while (i < na && j < nb) {
    if (a[i] <= b[j]) {
      out[k++] = a[i++];
    } else {
      out[k++] = b[j++];
    }
  }
  while (i < na) { out[k++] = a[i++]; }
  while (j < nb) { out[k++] = b[j++]; }
}
```

### Problem 10: `dutch_national_flag`

```c
// dutch_national_flag(a, len) partitions an array of 0s, 1s, and 2s into
// sorted order in a single O(len) pass and O(1) space.
// requires: len >= 0, (len == 0 || a != NULL), each a[i] in {0, 1, 2}
// effects: mutates a[0..len-1]
// time: O(len)
void dutch_national_flag(int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int mid = 0;
  int hi = len - 1;
  while (mid <= hi) {
    if (a[mid] == 0) {
      swap_val(&a[lo], &a[mid]);
      ++lo;
      ++mid;
    } else if (a[mid] == 1) {
      ++mid;
    } else {
      assert(a[mid] == 2);
      swap_val(&a[mid], &a[hi]);
      --hi;
    }
  }
}
```

Look carefully at the `a[mid] == 2` branch: notice `--hi` does **not** increment `mid`! Why? Because the element swapped in from `a[hi]` was never inspected yet (it could be `0`, `1`, or `2`). Every loop iteration either increases `mid` or decreases `hi`, so `hi - mid` strictly shrinks and the scan finishes in $O(\text{len})$!

### Problem 11: `pair_sum_sorted`

```c
// pair_sum_sorted(a, len, target, out_i, out_j) finds i < j with
// a[i] + a[j] == target using two pointers in O(len) time.
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing,
//           out_i != NULL, out_j != NULL, out_i != out_j
// effects: mutates *out_i and *out_j when returning true
// time: O(len)
bool pair_sum_sorted(const int a[], int len, int target,
                     int *out_i, int *out_j) {
  assert(len >= 0 && (len == 0 || a != NULL));
  assert(out_i != NULL && out_j != NULL && out_i != out_j);
  int lo = 0;
  int hi = len - 1;
  while (lo < hi) {
    long long sum = (long long)a[lo] + a[hi];
    if (sum == target) {
      *out_i = lo;
      *out_j = hi;
      return true;
    } else if (sum < target) {
      ++lo;
    } else {
      --hi;
    }
  }
  return false;
}
```

### Problem 12: `are_anagrams_ascii`

```c
// are_anagrams_ascii(s1, s2) returns true iff s1 and s2 have identical
// character frequencies (frequency bucket array of size 256).
// requires: s1 != NULL, s2 != NULL
// time: O(|s1| + |s2|), space: O(1) (fixed 256 ints)
bool are_anagrams_ascii(const char *s1, const char *s2) {
  assert(s1 != NULL && s2 != NULL);
  int counts[256] = {0};
  size_t i = 0;
  while (s1[i] != '\0' && s2[i] != '\0') {
    ++counts[(unsigned char)s1[i]];
    --counts[(unsigned char)s2[i]];
    ++i;
  }
  if (s1[i] != s2[i]) {
    return false; // different lengths
  }
  for (int c = 0; c < 256; ++c) {
    if (counts[c] != 0) {
      return false;
    }
  }
  return true;
}
```

Walking both strings simultaneously avoids calling `strlen` beforehand and detects mismatched lengths the instant one hits `'\0'` early. Note `(unsigned char)` prevents negative array indices if a signed `char` exceeds `127`.
