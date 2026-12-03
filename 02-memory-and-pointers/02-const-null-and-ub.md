# 02-02: `NULL`, `const` Contracts, Double Pointers, and Dangling Traps

**File:** `02-const-null-and-ub.c` (compile with `clang -std=c99 -Wall -Wextra -Werror -pedantic`)

## Learning Goals

By the end of this lesson you can:

1. Distinguish `const int *p`, `int * const p`, and `const int * const p` instantly using the right-to-left reading rule.
2. Use `NULL` safely for preconditions and optional out-parameters (`divide_with_opt_rem`).
3. Distinguish pointer identity (`a == b`) from value equality (`*a == *b`).
4. Modify a pointer variable inside another function using a pointer-to-pointer (`const int **pa`).
5. Explain why returning `&local_var` creates a **dangling pointer** (Undefined Behavior), whereas returning a caller-owned pointer does not.

---

## 1. Pointer Identity vs. Value Equality

In CS 135, `(equal? a b)` compared *values*. In C, two variables holding the same number live at **different memory addresses**, whereas two pointers to the same variable share the **exact same address**:

```c
// same_address(a, b) checks pointer identity (do a and b alias the same box?).
bool same_address(const int *a, const int *b) {
  return a == b;
}

// same_value(a, b) checks value equality across possibly distinct boxes.
// requires: a != NULL, b != NULL
bool same_value(const int *a, const int *b) {
  assert(a != NULL && b != NULL);
  return *a == *b;
}
```

Trace the test block in `02-const-null-and-ub.c`:

```c
  int first = 10;
  int second = 10;
  int third = 25;

  // 1. Pointer identity (==) vs pointed-to value equality (*a == *b)
  const int *p1 = &first;
  const int *p1_alias = &first;
  const int *p2 = &second;
  assert(same_address(p1, p1_alias));
  assert(!same_address(p1, p2));
  assert(same_value(p1, p2));
```

```text
first  (0x1000): 10   <--- p1, p1_alias
second (0x1004): 10   <--- p2
```

`p1 == p2` checks `0x1000 == 0x1004` (`false`). `*p1 == *p2` checks `10 == 10` (`true`). Knowing which question you are asking prevents nasty bugs in Unit 03 strings (`s1 == s2` vs `strcmp(s1, s2) == 0`!) and Unit 07 linked lists.

---

## 2. Reading `const` Pointers: The Right-to-Left Rule

In CS 136 assignments, every read-only pointer parameter carries `const`. Why? Because `const` turns accidental mutations into **compile-time errors** instead of mystery runtime bugs.

To decode any pointer declaration, read **right-to-left** starting from the variable name:

| Declaration | Read right-to-left | Can `p` be reassigned? | Can `*p` be mutated? |
|---|---|---|---|
| `int *p` | `p` is a pointer to `int` | Yes | Yes |
| `const int *p` | `p` is a pointer to `int` that is `const` | **Yes** | **No** |
| `int const *p` | Same as `const int *p` | **Yes** | **No** |
| `int * const p` | `p` is a `const` pointer to `int` | **No** | **Yes** |
| `const int * const p` | `p` is a `const` pointer to `int` that is `const` | **No** | **No** |

Watch all three `const` forms in `02-const-null-and-ub.c`:

```c
  // 2. Three flavors of const pointers
  const int *ptr_to_const = &first;
  ptr_to_const = &third;              // OK: pointer itself can move
  assert(*ptr_to_const == 25);

  int * const const_ptr = &first;     // fixed pointer to mutable int
  *const_ptr = 15;                    // OK: target can mutate
  assert(first == 15);

  const int * const locked = &first;  // neither pointer nor target moves
  assert(*locked == 15);
```

And look at `read_plus_offset`:

```c
// read_plus_offset(p, offset) reads *p through a pointer-to-const.
// Writing *p = 99 inside this function would be a compile error.
// requires: p != NULL
int read_plus_offset(const int *p, int offset) {
  assert(p != NULL);
  return *p + offset;
}
```

A subtle rule CS 136 tests: you can *always* pass a mutable `int *` (`&first`) into a function expecting `const int *` (adding a read-only promise is safe!). You can **never** pass a `const int *` into a function expecting `int *` without triggering a compiler warning/error (dropping `const` breaks the promise!).

---

## 3. `NULL` and Optional Out-Parameters

`NULL` (defined in `<stddef.h>` and `<stdio.h>`) is the sentinel pointer value meaning "points nowhere".
- **Every** function dereferencing a pointer parameter must either require `p != NULL` (and `assert(p != NULL)`), or explicitly check `if (p != NULL)` before touching `*p`.
- Checking `if (out_rem != NULL)` lets a caller opt out of an extra return value cleanly by passing `NULL`:

```c
// divide_with_opt_rem(a, b, out_rem) returns a / b and optionally writes the
// remainder if out_rem is non-NULL.
// requires: b != 0
// requires: !(a == INT_MIN && b == -1) (that division overflows int)
// effects: mutates *out_rem when out_rem != NULL
int divide_with_opt_rem(int a, int b, int *out_rem) {
  assert(b != 0);
  assert(!(a == INT_MIN && b == -1));
  if (out_rem != NULL) {
    *out_rem = a % b;
  }
  return a / b;
}
```

In `main`: `divide_with_opt_rem(23, 5, NULL)` returns `4` without crashing, and `divide_with_opt_rem(23, 5, &rem)` returns `4` while setting `rem = 3`. Because `INT_MIN / -1` is the one signed division that overflows `int`, the second `requires:` line rules that pair out and the `assert` enforces it at runtime.

---

## 4. Pointers to Pointers (`**`): Changing Which Address a Caller Points To

Wait: what if a function needs to swap **two pointer variables** in `main`, rather than swapping the integers they point to?

Just apply the rule from Lesson 01 one level up: to mutate a `T` box in the caller, pass `T *`. When `T` itself is `const int *`, a pointer to `T` has type **`const int **`**!

```c
// swap_ptrs(pa, pb) swaps two (const int *) pointer variables in the caller.
// Note: pa holds the address of a pointer variable (two stars: **).
// requires: pa != NULL, pb != NULL
// effects: mutates *pa and *pb
void swap_ptrs(const int **pa, const int **pb) {
  assert(pa != NULL && pb != NULL);
  const int *tmp = *pa;
  *pa = *pb;
  *pb = tmp;
}
```

Draw the two-hop memory diagram for `swap_ptrs(&pa, &pb)`:

```text
+--- main() -------------------+     +--- swap_ptrs() -----+
| first (0x1000): 15           |     |                     |
| third (0x1008): 25           |     |                     |
|                              |     |                     |
| pa (0x1010): 0x1000 -> 0x1008| <-- | pa (0x0FA0): 0x1010 |
| pb (0x1018): 0x1008 -> 0x1000| <-- | pb (0x0FA8): 0x1018 |
+------------------------------+     +---------------------+
```

Notice `first` and `third` never moved! Only the addresses stored inside `main`'s `pa` and `pb` swapped. You will use `**` again in Unit 06 (dynamic 2D arrays) and Unit 07 (inserting at the head of a linked list via `struct lnode **head`).

---

## 5. Dangling Stack Pointers and Lifetime Rules (Exam Favorite!)

Look at what is **legal** in `02-const-null-and-ub.c`:

```c
// pick_larger_ptr(a, b) returns whichever pointer targets the larger value.
// Notice both inputs point into the caller's stack frame (which outlives
// pick_larger_ptr), so returning a or b never creates a dangling pointer!
// requires: a != NULL, b != NULL
const int *pick_larger_ptr(const int *a, const int *b) {
  assert(a != NULL && b != NULL);
  if (*a >= *b) {
    return a;
  }
  return b;
}
```

Why is `pick_larger_ptr` safe? Because `a` and `b` point to `first` and `third` inside `main`'s stack frame, which is **still alive** after `pick_larger_ptr` returns!

Now contrast that with the classic **dangling pointer trap**:

```text
int *broken_make_int(int v) {
  int local = v;
  return &local;   /* WRONG! local dies when this frame pops! */
}
```

Once `broken_make_int` returns, its stack frame is reclaimed. The caller gets a stale address pointing into dead stack space. Dereferencing that address is **Undefined Behavior** (sometimes it appears to print `v` if nothing reused those bytes yet, then breaks completely the moment you call `printf`!). Compile with `-Werror` and `-fsanitize=address` and `clang` catches this immediately.

If you need a function to create brand-new data that survives after `return`, either:
1. Return the value directly (e.g. `return v;`),
2. Have the caller pass an out-pointer to a variable in the *caller's* frame (`int ans; make_int(v, &ans);`), or
3. Allocate on the **heap** with `malloc` (Unit 06).

---

## Gotchas Checklist

1. **Dereferencing `NULL`:** `(int *)0` is never a valid object; always `assert(p != NULL)` before `*p`.
2. **Returning `&local` or `&param`:** Function parameters and local variables live in the callee's stack frame and die on `return`.
3. **Comparing pointers with `==` thinking it compares values:** `a == b` checks whether they point to the same address; `*a == *b` compares values.
4. **Assuming `const int *p` freezes the underlying variable `x`:** `const int *p = &x;` promises only that you won't mutate `x` *through `p`*. If `x` itself wasn't `const`, `x = 20;` still changes what `*p` reads!

## Fun Hook

In 2009, Tony Hoare apologized publicly at a software conference for inventing the null reference (`NULL`) in ALGOL W back in 1965, calling it his "billion-dollar mistake" because it caused decades of crashes and security holes. Every time you write `assert(p != NULL);` at the top of a C function, you are paying a tiny insurance premium against Hoare's billion-dollar bug.
