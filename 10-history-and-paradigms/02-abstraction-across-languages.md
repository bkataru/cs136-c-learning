# 10-02: Abstraction and Code Reuse Across C, C++, Java, ML, and Haskell

**File:** `02-paradigm-demo.c` (compile: `clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined 02-paradigm-demo.c`)

## Learning Goals

By the end of this lesson you can:

1. Write **function pointers** (`int (*fn)(int)`) in C99 to pass behavior (`map`, `fold`, comparators) as arguments.
2. Implement polymorphic algorithms in C using **`void *`** and `size_t elem_size` (`generic_count_if`, `qsort`).
3. Explain why C99 forbids arithmetic directly on `void *` (`(const char *)base + i * elem_size` instead) and why `qsort` comparators must avoid `*pa - *pb` overflow.
4. Compare how **C99**, **C++**, **Java**, **ML**, and **Haskell** express ADTs, polymorphism, and memory management.

---

## 1. Higher-Order Functions in C: Function Pointers

In CS 135 (`08-hof-abstraction`), you passed functions directly to `map` and `foldr`. Can C99 pass a function as an argument too?

Yes! Functions live in code memory at fixed addresses, so a variable can store the **address of a function** (**function pointer**):

```c
typedef int (*IntUnaryFn)(int);
typedef int (*IntFoldFn)(int elem, int acc);
```

Read `IntUnaryFn` right-to-left around the name: a pointer to a function taking `int` and returning `int`. Look at `int_map_inplace` and `int_fold` in `02-paradigm-demo.c`:

```c
// int_map_inplace(a, len, fn) applies fn to every element in place (like map!).
// requires: len >= 0, (len == 0 || a != NULL), fn != NULL
// effects: mutates a[0..len-1]
void int_map_inplace(int a[], int len, IntUnaryFn fn) {
  assert(len >= 0 && (len == 0 || a != NULL) && fn != NULL);
  for (int i = 0; i < len; ++i) {
    a[i] = fn(a[i]);
  }
}

// int_fold(a, len, init, combine) folds a[0..len-1] using combine(elem, acc).
// requires: len >= 0, (len == 0 || a != NULL), combine != NULL
int int_fold(const int a[], int len, int init, IntFoldFn combine) {
  assert(len >= 0 && (len == 0 || a != NULL) && combine != NULL);
  int acc = init;
  for (int i = 0; i < len; ++i) {
    acc = combine(a[i], acc);
  }
  return acc;
}
```

Passing `square_int` into `int_map_inplace(nums, 4, square_int)` mutates `{1, 2, 3, 4}` to `{1, 4, 9, 16}`, and `int_fold(nums, 4, 0, add_ints)` sums them to `30`. Notice the limitation compared to CS 135 ISL+: C99 has **no `lambda` and no closures**, so functions cannot capture surrounding `local` variables!

---

## 2. Parametric Polymorphism in C: `void *` and `qsort`

In CS 135, `(my-map f lst)` worked on `(listof X)` for *any* type `X` without rewriting `my-map`. How does C write one function that works on `int[]`, `double[]`, and `Record[]`?

C uses **`void *`** (a generic typeless memory address) plus an explicit **`size_t elem_size`** (so C knows how many bytes each element occupies!).

Look at `generic_count_if` in `02-paradigm-demo.c`:

```c
// generic_count_if(base, len, elem_size, pred) works on ANY element type T!
// Uses byte pointer arithmetic (const char *)base + i * elem_size because
// pointer arithmetic on void * is illegal in strict ISO C99 (-pedantic!).
// requires: len >= 0, (len == 0 || base != NULL), elem_size >= 1, pred != NULL
int generic_count_if(const void *base, int len, size_t elem_size,
                     bool (*pred)(const void *)) {
  assert(len >= 0 && elem_size >= 1 && pred != NULL);
  assert(len == 0 || base != NULL);
  const char *bytes = (const char *)base;
  int count = 0;
  for (int i = 0; i < len; ++i) {
    if (pred(bytes + (size_t)i * elem_size)) {
      ++count;
    }
  }
  return count;
}
```

Why cast `base` to `const char *bytes` before adding `i * elem_size`? Applying `sizeof` to `void` is an ISO C99 constraint violation, and `base + 1` triggers a `-pedantic` warning that `-Werror` turns into an error! Converting to `const char *` (1 byte per step) lets us compute exact byte offsets portably across both `int[]` (`elem_size = 4`) and `double[]` (`elem_size = 8`).

And C's built-in `<stdlib.h>` `qsort` uses the **exact same `void *` + `elem_size` + function pointer design**:

```c
// Standard qsort comparators (careful: NEVER return *pa - *pb directly,
// because subtracting INT_MIN and +1 overflows UB! Use < and > instead.)
int cmp_int_asc(const void *a, const void *b) {
  int va = *(const int *)a;
  int vb = *(const int *)b;
  if (va < vb) { return -1; }
  if (va > vb) { return 1; }
  return 0;
}

int cmp_int_desc(const void *a, const void *b) {
  return cmp_int_asc(b, a);
}
```

Look closely at the overflow warning inside `cmp_int_asc`: students often write `return va - vb;`, which breaks whenever `va = INT_MIN` and `vb = 1` (`INT_MIN - 1` overflows signed `int`!). Writing `<` / `>` returning `-1` / `1` / `0` is completely overflow-proof.

---

## 3. Five Languages, One Problem: How Paradigms Handle Abstraction

Suppose you need two things: (1) an opaque `Stack` ADT, and (2) a polymorphic sort function `sort` working on any ordered type `T`. Compare how the five languages named in Waterloo's CS 136 syllabus handle them:

| Language | How it hides ADT internals | How it makes `sort` generic | Memory model |
|---|---|---|---|
| **C99** (CS 136) | `.h` incomplete `struct s;` + `.c` implementation + `static` helpers | `void *`, `elem_size`, `int (*cmp)(const void *, const void *)` (**no compile-time type safety on `void *`**) | Manual `malloc` / `free` |
| **C++** (CS 246!) | `class` with `private:` fields and `public:` methods | **Templates** (`template <typename T>`): compiler stamps out type-safe specialized machine code per `T` (zero `void *` casts) | Stack RAII destructors + smart pointers (`unique_ptr`) |
| **Java** | `interface` + `class` with `private` fields | **Generics** (`List<T>`, `Comparable<T>`): type-checked at compile time, single runtime erased reference (`Object`) | Garbage collector (JVM) |
| **ML / OCaml** | Module **`signature`** + **`structure`** (`functor` parameterized modules!) | Hindley-Milner parametric polymorphism (`'a list -> 'a list`) inferred automatically without type annotations | Garbage collector |
| **Haskell** | Module export list (`module Stack (Stack, push, pop) where`) | **Typeclasses** (`sort :: Ord a => [a] -> [a]`): pure, lazy, compiler passes comparison dictionary cleanly | Pure immutability + lazy GC |

Look at why CS 135 and CS 136 sit back-to-back before **CS 246 (C++)** and **CS 240 (Algorithms)**:
- **CS 135** taught you algebraic types, `local`, `lambda`, `map`/`foldr`, and recursion without side effects (pointing straight toward **ML** and **Haskell**).
- **CS 136** stripped away the safety net in **C99** so you feel *why* `malloc`/`free`, `.h`/`.c` encapsulation, and `void *` function pointers work at machine level, motivating why **C++** (RAII, templates) and **Java** (GC, interfaces) invented automated mechanisms on top!

---

## Gotchas Checklist

1. **Writing `return *(const int *)a - *(const int *)b;` in a `qsort` comparator:** Signed integer overflow UB for large negative/positive gaps! Always write explicit `<` and `>` checks returning `-1`, `1`, `0`.
2. **Casting `int *` to `double *` through `void *`:** `void *` erases compiler type checking! Pass `sizeof(double)` to `qsort` on an `int[]` array or hand `is_even_ptr` a `double *`, and the compiler stays silent while runtime corrupts data.
3. **Arithmetic directly on `void *` (`base + i`):** Non-standard GCC extension rejected by `-std=c99 -pedantic`. Cast to `const char *` first.

## Fun Hook

In C99, you write `(const void *base, size_t n, size_t elem_size, int (*cmp)(const void *, const void *))` to sort arrays generically without knowing `T`. In C++ (next semester in CS 246!), `std::sort(v.begin(), v.end())` generates custom inline machine code per type `T` that is often noticeably faster because the compiler inlines the comparison directly instead of making an indirect function-pointer call on every element! Seeing how painful `void *` + `elem_size` is in C makes C++ templates and Haskell typeclasses feel like pure magic when you meet them.
