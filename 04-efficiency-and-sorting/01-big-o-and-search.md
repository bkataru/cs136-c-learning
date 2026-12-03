# 04-01: Big-O Analysis, Racket Lists vs. C Arrays, and Binary Search

**File:** `01-big-o-and-search.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Compute the tight Big-$O$ bound of any single, nested, triangular, or halving loop.
2. Explain why indexing a Racket list takes $O(n)$ while indexing a C array takes $O(1)$.
3. Spot hidden $O(n^2)$ bugs caused by calling `strlen(s)` inside loop headers or `append` inside list recursion.
4. Write **overflow-safe binary search** (`lo + (hi - lo) / 2`) from memory with zero off-by-one errors.
5. Write `lower_bound` using half-open `[lo, hi)` bounds to locate the first index $\ge$ `target`.

---

## 1. Counting Operations: What Big-O Measures

Hardware speeds double every few years, so counting nanoseconds tells you little about whether an algorithm survives 1,000,000 inputs. **Big-$O$ notation** measures how the number of basic operations ($+, <, =$, array lookup) scales as input size $n$ grows huge.

Formal CS 136 rule: $f(n) \in O(g(n))$ if there exist constants $c > 0$ and $n_0$ such that $f(n) \le c \cdot g(n)$ for all $n \ge n_0$. Practically, keep only the **fastest-growing term** and **drop its constant multiplier**:

| Operation count | Tight Big-$O$ | Work at $n = 1,000$ | Work at $n = 1,000,000$ |
|---|---|---|---|
| $12$ | $O(1)$ | $12$ | $12$ |
| $3 \log_2 n + 5$ | $O(\log n)$ | $\approx 35$ | $\approx 65$ |
| $4n + 100$ | $O(n)$ | $4,100$ | $4,000,100$ |
| $2n \log_2 n + n$ | $O(n \log n)$ | $\approx 21,000$ | $\approx 41,000,000$ |
| $\frac{1}{2}n(n - 1)$ | $O(n^2)$ | $\approx 500,000$ | $\approx 500,000,000,000$ |

Look at that bottom-right number: half a trillion steps takes minutes instead of milliseconds. Big-$O$ is not academic hairsplitting; it separates code that finishes before you blink from code that times out on Marmoset.

---

## 2. Racket Lists vs. C Arrays: Same Idea, Different Costs

Because CS 136 asks Big-$O$ questions on both Scheme/Racket list code and C code, keep this table close:

| Operation | Racket List | C Stack Array (or ASL Vector) |
|---|---|---|
| Access element `i` (`list-ref` vs `a[i]`) | $O(i) \subseteq O(n)$ | **$O(1)$** |
| Prepend (`cons x lst` vs shifting array) | **$O(1)$** | $O(n)$ (must shift every element) |
| Append onto end (`append` vs full array) | $O(n)$ | $O(1)$ amortized (Unit 06 dynamic array) |
| Length (`length lst` vs tracked `len`) | $O(n)$ | **$O(1)$** |

In CS 135, `(append (reverse (rest lst)) (list (first lst)))` (naive recursive reverse) ran $O(n^2)$ because every `append` walked to the end of the growing result! An accumulator in CS 135 fixed that to $O(n)$. In C, **`strlen(s)` inside a `for` loop condition** is the exact same silent trap:

```c
// count_vowels_linear(s) counts lowercase vowels in O(|s|) time.
// Contrast with writing "for (i = 0; i < strlen(s); ++i)", which calls
// O(|s|) strlen on EVERY step and silently degrades to O(|s|^2)!
// requires: s != NULL
// time: O(|s|)
int count_vowels_linear(const char *s) {
  assert(s != NULL);
  int count = 0;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    char c = s[i];
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
      ++count;
    }
  }
  return count;
}
```

Watch why `i < strlen(s)` breaks: each call to `strlen(s)` walks to `'\0'` ($n$ steps), and the `for` header calls it $n$ times ($n \times n = O(n^2)$). Testing `s[i] != '\0'` directly checks one byte in $O(1)$, restoring $O(|s|)$ total time!

---

## 3. Triangular Loops and Halving Loops

Do not guess Big-$O$ from indentation alone! Always sum the inner loop iterations:

1. **Triangular nested loop (`triangular_pairs_sum`):**

```c
// triangular_pairs_sum(a, len) sums a[i] * a[j] over all 0 <= i < j < len.
// Even though j shrinks as i grows, total pairs = len*(len - 1)/2 = O(len^2).
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len^2)
long long triangular_pairs_sum(const int a[], int len) {
  assert(len >= 0 && (len == 0 || a != NULL));
  long long total = 0;
  for (int i = 0; i < len; ++i) {
    for (int j = i + 1; j < len; ++j) {
      total += (long long)a[i] * a[j];
    }
  }
  return total;
}
```

Total iterations: $(n - 1) + (n - 2) + \dots + 1 + 0 = \frac{n(n - 1)}{2} = \frac{1}{2}n^2 - \frac{1}{2}n \in O(n^2)$.

2. **Halving loop (`log2_floor`):**

```c
// log2_floor(n) computes floor(log2(n)) by halving n until 1.
// Demonstrates O(log n) step count directly.
// requires: n >= 1
// time: O(log n)
int log2_floor(int n) {
  assert(n >= 1);
  int k = 0;
  while (n > 1) {
    n /= 2;
    ++k;
  }
  return k;
}
```

After $k$ steps, `n` shrinks to $\lfloor n / 2^k \rfloor$. Stopping at `1` takes $\lfloor \log_2 n \rfloor$ iterations: $O(\log n)$.

---

## 4. Linear Search vs. Binary Search

Unsorted arrays give you no clue where `target` sits, so `linear_search` inspects elements one by one until it finds a match or hits the end ($O(n)$):

```c
// linear_search(a, len, target) returns first index of target, or -1.
// requires: len >= 0, (len == 0 || a != NULL)
// time: O(len)
int linear_search(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  for (int i = 0; i < len; ++i) {
    if (a[i] == target) {
      return i;
    }
  }
  return -1;
}
```

If `a` is **sorted**, checking the middle element `a[mid]` immediately cuts the remaining search interval in half:

```c
// binary_search(a, len, target, out_steps) searches sorted a[0..len-1].
// Returns an index where a[idx] == target, or -1 if absent.
// If out_steps != NULL, records how many loop comparisons ran.
// Note: mid = lo + (hi - lo) / 2 avoids (lo + hi) signed overflow!
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// effects: mutates *out_steps when out_steps != NULL
// time: O(log len)
int binary_search(const int a[], int len, int target, int *out_steps) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int hi = len - 1;
  int steps = 0;
  while (lo <= hi) {
    ++steps;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == target) {
      if (out_steps != NULL) { *out_steps = steps; }
      return mid;
    } else if (a[mid] < target) {
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  if (out_steps != NULL) { *out_steps = steps; }
  return -1;
}
```

Trace `binary_search(sorted, 10, 23, &steps)` where `sorted = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91}`:

| Step | `lo` | `hi` | `mid` | `a[mid]` | Action |
|---|---|---|---|---|---|
| 1 | `0` | `9` | `4` | `16` | `16 < 23` -> `lo = 5` |
| 2 | `5` | `9` | `7` | `56` | `56 > 23` -> `hi = 6` |
| 3 | `5` | `6` | `5` | `23` | match -> return `5` |

Look at `main`: searching a 1,024-element array `big` finds index `1023` in at most **11** checks (`steps <= 11`), where linear search took `1024`.

**Why `lo + (hi - lo) / 2` instead of `(lo + hi) / 2`?** Suppose `lo = 1,500,000,000` and `hi = 2,000,000,000`. Both are valid 32-bit `int`s, yet `lo + hi` overflows `INT_MAX` (`2.14e9`), yielding a negative index (**Undefined Behavior**)! Computing `lo + (hi - lo) / 2` finds the exact same midpoint without ever exceeding `hi`.

---

## 5. `lower_bound`: Finding the *First* Match in Sorted Data

Standard `binary_search` stops on whichever copy of `20` it hits first. What if you need the **first** index $\ge$ `target` (for instance, in `{10, 20, 20, 20, 30, 50}`, index `1` for `20`, or index `4` for `25`)?

Use a half-open search interval `[lo, hi)` initialized to `lo = 0, hi = len`:

```c
// lower_bound(a, len, target) returns the smallest index i in [0, len]
// such that a[i] >= target (returns len if all elements < target).
// Invariant: answer is in [lo, hi], all indices < lo have a[k] < target,
// all indices >= hi have a[k] >= target.
// requires: len >= 0, (len == 0 || a != NULL), a sorted non-decreasing
// time: O(log len)
int lower_bound(const int a[], int len, int target) {
  assert(len >= 0 && (len == 0 || a != NULL));
  int lo = 0;
  int hi = len;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] < target) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}
```

Check why `hi = mid` (not `mid - 1`!) is right:
- Whenever `a[mid] >= target`, `mid` itself might be the very first index `>= target`, so we must keep `mid` inside `[lo, hi]` by setting `hi = mid`.
- Whenever `a[mid] < target`, `mid` definitely cannot be the answer, so `lo = mid + 1` safely skips it.
- Because `lo < hi` ensures `mid = lo + (hi - lo) / 2 < hi`, setting `hi = mid` strictly shrinks the gap `hi - lo` on every step, guaranteeing termination when `lo == hi`!

---

## 6. Logarithmic-Time List & Sequence Operations

Why can Racket's `list-ref` never beat $O(i)$? A Racket list is a chain of `cons` nodes, so reaching element `i` means following `i` first/rest hops one at a time: there is no shortcut from node `0` to node `500` that skips the `499` nodes in between. A C array instead computes the element's address with one multiplication (`base + i * sizeof *p`), which is what makes the very same access $O(1)$.

$O(\log n)$ time comes from a different shape of algorithm entirely: **each step throws away half of the remaining candidates**. Every halving function in this lesson shares that shape:

- `binary_search` and `lower_bound` cut the search interval in half per comparison, so even a 1,000,000-element array needs at most about 20 comparisons.
- `log2_floor` halves `n` until it reaches `1`, looping exactly $\lfloor \log_2 n \rfloor$ times.
- A balanced binary search tree (Unit 07) halves the candidate subtree at every node, so searching $n$ keys costs $O(\text{height}) = O(\log n)$.

That halving structure also explains why CS 135-style recursion over a **balanced** tree runs in time proportional to the tree's height, $O(\log n)$: each recursive call descends into one subtree of half the size and never touches the other half. Traversing a linear list, by contrast, must visit every node, so it stays $O(n)$ no matter how the calls are arranged. The practical payoff of sorting first: pay $O(n \log n)$ once, then every later search drops from $O(n)$ to $O(\log n)$.

---

## Gotchas Checklist

1. **Calling `binary_search` on unsorted data:** Binary search silently fails if even one pair is out of order.
2. **Writing `while (lo < hi)` in standard exact `binary_search` with `hi = len - 1`:** Skips testing the single-element case `lo == hi`! Use `while (lo <= hi)` with `hi = len - 1`, OR `while (lo < hi)` with `hi = len` and `hi = mid` (as in `lower_bound`). Mixing the two styles causes off-by-one misses.
3. **Dropping non-constant multipliers or mixing independent variables:** A loop running $O(n)$ steps over array A followed by a loop running $O(m)$ steps over array B is $O(n + m)$, NOT $O(n)$!
4. **Overflowing `(lo + hi) / 2`:** Write `lo + (hi - lo) / 2` automatically.

## Fun Hook

In 2006, Joshua Bloch revealed that Java's built-in `Arrays.binarySearch` had shipped with the `(low + high) / 2` signed integer overflow bug for nearly **nine years** before anyone noticed it on billion-element arrays! Even textbook algorithms written by compiler authors bite back when integers have fixed widths.
