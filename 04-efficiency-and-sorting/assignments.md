# Unit 04 Assignments: Efficiency, Search, and Sorting

**Rules:**
- Attempt **Part A (Problems 1-4) on paper first** before writing code.
- Compile **Part B (Problems 5-12)** with `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`.
- Every line at most 80 characters. Include `// fn(...)`, `// requires:`, `// effects:`, and `// time:` contracts on every function.

---

## Part A: Big-O & Complexity Analysis (In-Class)

### Problem 1: Tight Big-O Bounds
Give the tightest Big-$O$ bound as a function of $n$ (assume $n \ge 1$) and briefly justify each:
1. Loop A:
   ```text
   for (int i = 1; i < n; i *= 2) { sum += i; }
   ```
2. Loop B:
   ```text
   for (int i = 0; i < n; ++i) {
     for (int j = 0; j < n; j += i + 1) { sum += 1; }
   }
   ```
   *(Hint: look up the harmonic sum $1 + \frac{1}{2} + \frac{1}{3} + \dots + \frac{1}{n}$!)*
3. Loop C:
   ```text
   for (int i = 0; i < n; ++i) {
     for (int j = i; j < i + 5 && j < n; ++j) { sum += a[j]; }
   }
   ```
4. Hidden string trap:
   ```text
   for (size_t i = 0; i < strlen(s); ++i) {
     if (s[i] == 'a') ++count;
   }
   ```
   *(Express time in terms of $L = \text{strlen}(s)$.)*

### Problem 2: CS 135 Scheme List Trap
In CS 135, why did naive `my-reverse` using `(append (my-reverse (rest lst)) (list (first lst)))` take $O(n^2)$ time, while `reverse-acc` with `(cons (first lst) acc)` took $O(n)$? Compare that directly with C's `reverse_array` in time AND space.

### Problem 3: Binary Search Midpoint Overflow
Suppose a 1-billion-element sorted array spans indices `lo = 1,200,000,000` to `hi = 1,900,000,000`. Show what `(lo + hi) / 2` evaluates to in 32-bit two's complement arithmetic vs `lo + (hi - lo) / 2`.

### Problem 4: Sort Selection Reasoning
Which sorting algorithm (selection, insertion, merge, or median-of-3 quicksort) best fits each situation, and why?
1. Sorting 500,000 items with a strict worst-case $O(n \log n)$ time guarantee (no $O(n^2)$ tail risk).
2. Sorting an array of 10,000 items where at most 5 elements are slightly out of place.
3. Sorting records by `name` first, then by `grade` so ties in `grade` preserve alphabetical `name` order, while using $O(1)$ extra memory.

---

## Part B: Coding Problems

### Problem 5: `count_occurrences_sorted` *(medium)*
Write `int count_occurrences_sorted(const int a[], int len, int target)` (`requires:` `a` sorted non-decreasing, `len >= 0`) counting how many times `target` appears in **`O(log len)` time**! (Hint: use `lower_bound` and `upper_bound`.)
- Example: `{1, 2, 2, 2, 2, 5, 9, 9}`, target `2` -> `4`; target `4` -> `0`.

### Problem 6: `integer_sqrt_bsearch` *(medium)*
Write `int integer_sqrt_bsearch(int n)` (`requires: n >= 0`) returning $\lfloor \sqrt{n} \rfloor$ in $O(\log n)$ time using binary search, **without** calling `<math.h>` and **without** multiplying `mid * mid` (which overflows for large `n` such as `INT_MAX = 2147483647`).
- Examples: `0 -> 0`, `15 -> 3`, `16 -> 4`, `2147483647 -> 46340`.

### Problem 7: `find_peak_index` *(medium-challenge)*
Given a non-empty array `a[0..len-1]`, an element `a[p]` is a *peak* if it is not smaller than its existing immediate neighbors (treat out-of-bounds neighbors as $-\infty$). Write `int find_peak_index(const int a[], int len)` returning *any* peak index in **$O(\log \text{len})$ time**! (Hint: if `a[mid] < a[mid + 1]`, at least one peak must lie strictly to the right in `[mid + 1, hi]`.)

### Problem 8: `insertion_sort_desc` *(easy)*
Write `void insertion_sort_desc(int a[], int len)` sorting `a` into non-increasing (descending) order in place.

### Problem 9: `merge_sorted_arrays` *(easy)*
Write `void merge_sorted_arrays(const int a[], int na, const int b[], int nb, int out[])` merging two sorted arrays into `out[0..na+nb-1]` in $O(na + nb)$ time.

### Problem 10: `dutch_national_flag` *(challenge)*
Write `void dutch_national_flag(int a[], int len)` (`requires:` every `a[i]` is `0`, `1`, or `2`) sorting `a` in **one single $O(\text{len})$ pass and $O(1)$ space** using three regions (`[0..lo-1]` zeros, `[lo..mid-1]` ones, `[hi+1..len-1]` twos). (Do not count `0`s/`1`s/`2`s in two passes; do it via 3-way swaps!)

### Problem 11: `pair_sum_sorted` *(medium)*
Given a sorted non-decreasing array `a[0..len-1]` and `target`, write `bool pair_sum_sorted(const int a[], int len, int target, int *out_i, int *out_j)` finding two distinct indices `i < j` with `a[i] + a[j] == target` in **$O(\text{len})$ time and $O(1)$ space** using inward pointers `lo` and `hi` (watch for `a[lo] + a[hi]` signed overflow!).

### Problem 12: `are_anagrams_ascii` *(medium)*
Write `bool are_anagrams_ascii(const char *s1, const char *s2)` returning `true` iff `s1` and `s2` are anagrams of each other (identical frequency for every ASCII byte `0..255`) in **$O(|s_1| + |s_2|)$ time and $O(1)$ space** without sorting!
