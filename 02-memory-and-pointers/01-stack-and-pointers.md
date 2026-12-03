# 02-01: The Stack Memory Model and Pointers

**File:** `01-stack-and-pointers.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Model RAM as a sequence of byte addresses and read variable storage using `sizeof`.
2. Draw stack frames for nested function calls and explain when frames are pushed and popped.
3. Explain `&x` (address-of) and `*p` (dereference) cleanly without confusing declarations (`int *p`) and expressions (`*p = 99`).
4. Explain why `bad_swap(x, y)` fails while `swap(&x, &y)` succeeds.
5. Return multiple outputs or status flags using pointer out-parameters (`divmod`, `minmax3`, `safe_div`).
6. Spot self-aliasing bugs (`swap(&x, &x)`, `add_into(&val, &val)`).

---

## 1. Memory Is One Long Street of Numbered Mailboxes

Forget "variables hold names" for a minute. Inside hardware, RAM is a giant sequence of 1-byte cells, each numbered by an address (`0x1000`, `0x1001`, ...). When `main` runs `int box = 42;`, C reserves 4 adjacent bytes (`sizeof(int) == 4` on modern 64-bit systems) inside `main`'s **stack frame** and stores `42` there:

```text
+--- main() stack frame -------------------------+
| name  | address   | size    | value            |
| box   | 0x1000    | 4 bytes | 42               |
| p     | 0x1008    | 8 bytes | 0x1000  (&box)   |
+------------------------------------------------+
```

Look at the two printed sizes at the bottom of `01-stack-and-pointers.c`: `sizeof(int)=4`, `sizeof(int*)=8`. On a 64-bit machine, *every* pointer holds a 64-bit (8-byte) memory address, no matter whether it points to a 1-byte `char` or a 1,000-byte struct.

Now read the three lines of `main` that wire up `box` and `p`:

```c
  // 1. Address operator (&) and dereference operator (*)
  int box = 42;
  int *p = &box;
  assert(*p == 42);
  *p = 99;
  assert(box == 99);
```

Notice the two completely different roles of `*`:
- **In a declaration (`int *p = &box;`):** `*` is part of the **type**. Read right-to-left: "`p` is a pointer to an `int`." Its initial value is `&box` ("the address of `box`").
- **In an expression (`*p = 99;` or `assert(*p == 42);`):** `*` is an **operator** meaning "follow the address inside `p` to reach the `int` box it targets." Writing `*p = 99;` overwrites `box` itself!

---

## 2. Stack Frames: Why `bad_swap` Fails and `swap` Works

In CS 135, every argument passed into a function was evaluated to a value. C does the exact same thing (**pass-by-value**): calling `bad_swap(x, y)` copies `x`'s `10` and `y`'s `25` into fresh parameter boxes `a` and `b` inside `bad_swap`'s own stack frame:

```c
// bad_swap(a, b) fails to swap caller variables because C passes by value.
void bad_swap(int a, int b) {
  int tmp = a;
  a = b;
  b = tmp;
}
```

Trace the stack memory right before `bad_swap` returns:

```text
+--- main() ---------+     +--- bad_swap() --------+
| x (0x1000): 10     |     | a (0x0FC0): 10 -> 25  |
| y (0x1004): 25     |     | b (0x0FC4): 25 -> 10  |
+--------------------+     | tmp (0x0FC8): 10      |
                           +-----------------------+ (popped on return!)
```

When `bad_swap` reaches `}`, its entire stack frame is popped and discarded. `main`'s `x` and `y` never moved.

Now pass **addresses** instead of integer copies:

```c
// swap(pa, pb) exchanges the ints stored at addresses pa and pb.
// requires: pa != NULL, pb != NULL
// effects: mutates *pa and *pb
void swap(int *pa, int *pb) {
  assert(pa != NULL);
  assert(pb != NULL);
  int tmp = *pa;
  *pa = *pb;
  *pb = tmp;
}
```

Look at the stack diagram for `swap(&x, &y)`:

```text
+--- main() ---------+     +--- swap() ------------+
| x (0x1000): 25     | <-- | pa (0x0FB8): 0x1000   |
| y (0x1004): 10     | <-- | pb (0x0FC0): 0x1004   |
+--------------------+     | tmp (0x0FB4): 10      |
                           +-----------------------+
```

C *still* used pass-by-value here! `pa` is a local copy of `0x1000`, and `pb` is a local copy of `0x1004`. Because `pa` and `pb` hold the **addresses** of `main`'s boxes, `*pa = *pb;` reaches up out of `swap`'s frame and mutates `main`'s `x` and `y` directly.

---

## 3. Out-Parameters: Returning Multiple Outputs (and Status Flags)

In Racket, a function needing to return both quotient and remainder could return `(list q r)` or `(make-div-res q r)`. In C, functions return **one** value, or return `bool` success/failure while writing results into caller-provided **out-parameters**.

Look at `divmod`, `minmax3`, and `safe_div` in `01-stack-and-pointers.c`:

```c
// divmod(a, b, out_q, out_r) computes quotient and remainder via pointers.
// requires: b != 0, out_q != NULL, out_r != NULL, out_q != out_r
// requires: !(a == INT_MIN && b == -1) (that division overflows int)
// effects: mutates *out_q and *out_r
void divmod(int a, int b, int *out_q, int *out_r) {
  assert(b != 0);
  assert(!(a == INT_MIN && b == -1));
  assert(out_q != NULL);
  assert(out_r != NULL);
  assert(out_q != out_r);
  *out_q = a / b;
  *out_r = a % b;
}

// minmax3(a, b, c, out_min, out_max) finds both min and max of three ints.
// requires: out_min != NULL, out_max != NULL, out_min != out_max
// effects: mutates *out_min and *out_max
void minmax3(int a, int b, int c, int *out_min, int *out_max) {
  assert(out_min != NULL);
  assert(out_max != NULL);
  assert(out_min != out_max);
  int lo = a;
  int hi = a;
  if (b < lo) { lo = b; }
  if (b > hi) { hi = b; }
  if (c < lo) { lo = c; }
  if (c > hi) { hi = c; }
  *out_min = lo;
  *out_max = hi;
}
```

And look at the **status-return idiom** in `safe_div`:

```c
// safe_div(num, den, out_quot) computes num / den and returns true when
// the division is safe; returns false and leaves *out_quot untouched if
// den == 0 or (num == INT_MIN && den == -1), the one division that
// overflows int.
// requires: out_quot != NULL
// effects: mutates *out_quot when returning true
bool safe_div(int num, int den, int *out_quot) {
  assert(out_quot != NULL);
  if (den == 0 || (num == INT_MIN && den == -1)) {
    return false;
  }
  *out_quot = num / den;
  return true;
}
```

Why is `safe_div` so idiomatic in C?
- Instead of crashing with division-by-zero or picking an ambiguous sentinel value like `-1` (what if `num / den` legitimately equals `-1`?!), `safe_div` keeps the success flag (`bool`) completely separate from the computed output (`*out_quot`).
- Notice `assert(ans == 123)` after `safe_div(10, 0, &ans)` fails: good C functions promise not to touch `*out_quot` on failure.
- The guard also covers `(num == INT_MIN && den == -1)`: `INT_MIN / -1` is the lone signed division whose quotient (`2,147,483,648`) exceeds `INT_MAX`, so it is Undefined Behavior on every platform. `safe_div(INT_MIN, -1, &ans)` returns `false` cleanly instead, and `divmod` blocks the same trap with its own `assert`.

---

## 4. Pointer Aliasing: Same Box, Two Names

Remember `c1` and `c2` aliasing the same `count` box in Unit 00? Pointers bring that exact trap into C.

Test every pointer function mentally with **self-aliasing**: what happens if a caller passes the same address twice?
1. Look at `swap(&x, &x)` in `01-stack-and-pointers.c`:
   - `tmp = *pa` reads `25`
   - `*pa = *pb` writes `25` into `x`
   - `*pb = tmp` writes `25` into `x`
   Result: `x` stays `25`. Safe! (By contrast, the "clever" XOR swap `*pa ^= *pb; *pb ^= *pa; *pa ^= *pb;` **zeros `x` to `0`** when `pa == pb`! Always use `tmp`.)
2. Look at `add_into(int *dst, const int *src)` when called as `add_into(&val, &val)`:

```c
// add_into(dst, src) adds *src into *dst.
// Notice aliasing behavior: add_into(&x, &x) doubles x cleanly, whereas
// storing intermediate results directly in *dst before reading *src fails.
// requires: dst != NULL, src != NULL
// effects: mutates *dst
void add_into(int *dst, const int *src) {
  assert(dst != NULL);
  assert(src != NULL);
  int rhs = *src;
  *dst += rhs;
}
```

Why bother copying `int rhs = *src;` first? If a function did multiple writes to `*dst` before finishing all reads from `*src` (for instance, setting `*dst = 0;` first and looping over `*src`), `dst == src` would wipe out `*src` before reading it! Copying inputs into stack locals or asserting `out_q != out_r` makes aliasing contracts crystal clear.

---

## Gotchas Checklist

1. **`int *a, b;` declares ONE pointer and ONE plain `int`!** In C, the `*` binds to the variable name `a`, not `int`. Write `int *a = NULL; int *b = NULL;` on separate lines so you never accidentally create a non-pointer `b`.
2. **Writing `*p` on an uninitialized pointer:** `int *p; *p = 5;` writes `5` to whatever random garbage address sat in `p`'s stack slot. Always initialize pointers immediately (`= &box` or `= NULL`).
3. **Forgetting `assert(p != NULL)` on pointer parameters:** Dereferencing `NULL` crashes; asserting early turns a confusing segfault ten lines later into an exact line number.
4. **Assuming `*out` pointers cannot alias:** Either require `out_q != out_r` explicitly in `requires:` and `assert`, or compute results into local variables first before writing out-parameters.

## Why This Matters

C gives you direct access to memory addresses because passing a 4-byte or 8-byte pointer is $O(1)$ even if it points to a megabyte array or a giant struct, and because mutation through pointers lets functions update caller state without allocating heap objects.

## Fun Hook

In the early 2000s, job interviews loved asking candidates to write a "clever" temporary-variable-free swap using XOR (`a ^= b; b ^= a; a ^= b;`). Aside from being slower on modern CPUs than a 3-line `tmp` swap, passing `swap(&x, &x)` silently erases `x` to `0`. Boring code that handles aliasing cleanly beats clever tricks every single time.
