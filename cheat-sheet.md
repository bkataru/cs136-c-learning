# CS 136 Quick Reference: Racket to C99

Every rule and idiom below appears in verified files across this repository. Run `python3 scripts/verify_cs136.py` or `make test` from the root to compile and test every example.

## 1. Paradigm Shift (CS 135 to CS 136)

| Concept | CS 135 (Racket) | CS 136 (C99) |
|---|---|---|
| Execution model | Substitution of expressions | Statements mutating memory in sequence |
| Typing | Dynamic, runtime-checked | Static, unchecked at runtime (UB on abuse) |
| Declarations | Functions in any order | Prototypes (or definitions) before first call |
| Iteration | Structural / tail recursion | `for` / `while` loops (no guaranteed TCO) |
| Multiple returns | Return a `struct` or `list` | Return 1 value + mutate `*out` pointer params |
| Testing | `(check-expect ...)` | `assert(...)` + `stdin`/`stdout` diffing |
| Memory cleanup | Garbage collector | Manual `malloc` / `free` (every byte tracked) |

## 2. Format Specifiers (`printf` / `scanf`)

| Type | `printf` | `scanf` | Notes |
|---|---|---|---|
| `int` | `%d` | `%d` | `scanf("%d", &x)` needs `&` |
| `long long` | `%lld` | `%lld` | Use for intermediate products / Collatz spikes |
| `size_t` | `%zu` | `%zu` | Returned by `sizeof` and `strlen` |
| `double` | `%f` or `%.2f` | `%lf` | `printf` promotes `float`->`double`; `scanf` needs `%lf` |
| `char` | `%c` | `" %c"` | Leading space skips leftover `\n` and spaces |
| `char *` (string) | `%s` | `%99s` | Always bound width; array name decays to address |
| `void *` (address) | `%p` | - | Cast pointer: `printf("%p", (void *)p);` |

Always check `scanf`: `if (scanf("%d", &x) != 1) { ... }` (returns items matched, or `EOF`).

## 3. Pointer & `const` Decoder

Read pointer declarations right-to-left around the `*`:

| Expression / Declaration | Meaning | Verified in |
|---|---|---|
| `&x` | Address of `x` (produces `T *` for `T x`) | `02-memory-and-pointers/01-stack-and-pointers.c` |
| `*p` | Dereference `p` (read/write the box at address `p`) | `02-memory-and-pointers/01-stack-and-pointers.c` |
| `const int *p` | Pointer to read-only `int` (`*p` frozen; `p` mutable) | `02-memory-and-pointers/02-const-null-and-ub.c` |
| `int * const p` | Fixed pointer to mutable `int` (`p` frozen; `*p` mutable) | `02-memory-and-pointers/02-const-null-and-ub.c` |
| `const int * const p` | Both `p` and `*p` are read-only | `02-memory-and-pointers/02-const-null-and-ub.c` |
| `p->field` | Shorthand for `(*p).field` | `05-structs-and-modular-adts/01-structs-and-typedef.c` |

## 4. Heap Allocation Idioms

```c
  int *arr = malloc((size_t)n * sizeof(*arr));
  if (arr == NULL) {
    return NULL;
  }
```

- `malloc(bytes)`: uninitialized heap memory (garbage until written).
- `calloc(count, elem_size)`: zero-initialized heap memory.
- `realloc(ptr, new_bytes)`: store result in a `tmp` pointer first so `NULL` failure never leaks `ptr`.
- Never `free` stack addresses, string literals, or an already-freed pointer.

## 5. Complexity Targets (Know These Cold)

| Operation | Array (unsorted) | Array (sorted) | Linked list (head) | Hash table (avg) | BST (balanced) |
|---|---|---|---|---|---|
| Access by index | `O(1)` | `O(1)` | `O(n)` | - | - |
| Search by value | `O(n)` | `O(log n)` | `O(n)` | `O(1)` | `O(log n)` |
| Insert at front | `O(n)` | `O(n)` | `O(1)` | `O(1)` | `O(log n)` |
| Append at end | `O(1)` amortized (dynvec) | `O(n)` | `O(1)` with tail ptr | `O(1)` | `O(log n)` |
| Sort `n` items | - | - | - | - | `O(n log n)` merge / quick |

## 6. Top 10 CS 136 Exam & Assignment Traps (Undefined Behavior!)

1. **Integer division:** `5 / 2 == 2`. Cast before dividing: `(double)5 / 2`.
2. **Chained comparisons:** `1 < x < 5` parses as `(1 < x) < 5` (`0` or `1 < 5`, always true). Write `1 < x && x < 5`.
3. **Assignment in condition:** `if (x = 0)` assigns `0` and tests false. Compile with `-Wall -Werror`.
4. **Uninitialized stack locals:** Local variables hold garbage until assigned.
5. **Dangling stack pointer:** Never return `&local_var`; its frame vanishes on `return`.
6. **Array decay amnesia:** `sizeof(arr)` inside a function gives pointer size (`8` on 64-bit), not array length. Pass `len`.
7. **Missing `'\0'`:** A `char` array without a null terminator is not a C string; `strlen` walks out of bounds. Watch `strncpy(dst, src, n)` too: it writes no `'\0'` if `strlen(src) >= n` (force `dst[n - 1] = '\0';` or use a bounded helper).
8. **Signed integer overflow:** `INT_MAX + 1` is UB in C99 (unlike wraparound). Use `long long` for spikes or `lo + (hi - lo) / 2` for binary search midpoints.
9. **Side effects inside `assert(...)`:** `NDEBUG` strips `assert` in release builds; never put `scanf` or mutations inside `assert`.
10. **Leaks, double-free, and use-after-free:** Every `malloc`/`calloc` needs one `free`, and `free(p)` does **not** clear `p`: explicitly write `p = NULL;` afterward so accidental re-use or double-free fails safely.
