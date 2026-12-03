# 05-02: Modules, Information Hiding, and Separate Compilation

**Files:** `stack.h`, `stack.c`, `02-adt-demo.c` (compile together: `clang -std=c99 -Wall -Wextra -Werror -pedantic stack.c 02-adt-demo.c`)

## Learning Goals

By the end of this lesson you can:

1. Split a C module into an **interface (`.h`)** and an **implementation (`.c`)**.
2. Guard every `.h` file with `#ifndef / #define / #endif` include guards.
3. Hide private helper functions and file-level variables inside a `.c` file using **`static`**.
4. Build and test a **Stack ADT** and a client (`brackets_balanced`) that never touches internal fields directly.
5. Compile `.c` files into `.o` object files separately and explain how the linker combines them.

---

## 1. What Is an Abstract Data Type (ADT)?

Remember `make-account` and `make-bounded-stack` from Unit 00? Clients did not poke into `data` or `top`; they sent `'push`, `'pop`, and `'empty?` messages. If you switched `make-bounded-stack` from a fixed vector to a linked list later, client code kept working untouched.

An **Abstract Data Type (ADT)** is a data type defined strictly by:
1. **What operations exist** and their contracts (`requires`, `effects`, `time`), NOT how fields are stored in memory.
2. **Invariants** preserved by every operation (for instance, `0 <= s->top <= STACK_MAX_CAP`).

---

## 2. The Header File (`.h`): Public Contract Only

Look at `stack.h`. Anything a client needs to *call* the module lives here, guarded by `#ifndef STACK_H`:

```c
// 05-structs-and-modular-adts/stack.h
// Interface for a bounded integer Stack ADT (stack-allocated struct version).

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

#define STACK_MAX_CAP 64

// Clients may declare `struct int_stack s;`, then interact ONLY through the
// functions below (never read or mutate s.data or s.top directly!).
struct int_stack {
  int data[STACK_MAX_CAP];
  int top;
};

// stack_init(s) initializes *s as an empty stack.
// requires: s != NULL
// effects: mutates *s
// time: O(1)
void stack_init(struct int_stack *s);

// stack_is_empty(s) returns true iff *s holds zero items.
// requires: s != NULL
// time: O(1)
bool stack_is_empty(const struct int_stack *s);

// stack_is_full(s) returns true iff *s has reached STACK_MAX_CAP items.
// requires: s != NULL
// time: O(1)
bool stack_is_full(const struct int_stack *s);

// stack_size(s) returns the number of items currently on *s.
// requires: s != NULL
// time: O(1)
int stack_size(const struct int_stack *s);

// stack_push(s, val) pushes val onto the top of *s.
// requires: s != NULL, !stack_is_full(s)
// effects: mutates *s
// time: O(1)
void stack_push(struct int_stack *s, int val);

// stack_peek(s) returns the top item on *s without removing it.
// requires: s != NULL, !stack_is_empty(s)
// time: O(1)
int stack_peek(const struct int_stack *s);

// stack_pop(s) removes and returns the top item on *s.
// requires: s != NULL, !stack_is_empty(s)
// effects: mutates *s
// time: O(1)
int stack_pop(struct int_stack *s);

#endif
```

Why `#ifndef STACK_H` / `#define STACK_H` / `#endif`? Because `#include "stack.h"` performs raw textual copy-paste! If `main.c` includes both `"parser.h"` and `"stack.h"`, and `"parser.h"` *also* includes `"stack.h"`, pasting `struct int_stack { ... };` twice triggers a redefinition error. On the second paste, `STACK_H` is already defined, so the preprocessor skips the entire body cleanly.

**Why are `data` and `top` visible in `stack.h` right now?** Because `02-adt-demo.c` allocates `struct int_stack s;` on the stack, and C needs `sizeof(struct int_stack)` at compile time to reserve stack bytes! Even when visible, CS 136's **interface discipline** forbids clients from touching `s.top` directly (clients violate abstraction if they write `s.top = 0;` instead of `stack_init(&s);`). In Unit 06, `malloc` lets you hide struct fields behind opaque pointers (`struct dynvec;` in `.h` with the struct fields moved completely inside `.c`!).

---

## 3. The Implementation File (`.c`): Private Helpers via `static`

Now open `stack.c`:

```c
// 05-structs-and-modular-adts/stack.c
// Implementation of the bounded integer Stack ADT.

#include "stack.h"
#include <assert.h>
#include <stddef.h>

// Private internal helper: static gives internal linkage so this symbol is
// invisible outside stack.c (C's module information-hiding mechanism).
static bool valid_stack_ptr(const struct int_stack *s) {
  return s != NULL && s->top >= 0 && s->top <= STACK_MAX_CAP;
}

void stack_init(struct int_stack *s) {
  assert(s != NULL);
  s->top = 0;
}

bool stack_is_empty(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top == 0;
}

bool stack_is_full(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top == STACK_MAX_CAP;
}

int stack_size(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top;
}

void stack_push(struct int_stack *s, int val) {
  assert(valid_stack_ptr(s));
  assert(s->top < STACK_MAX_CAP);
  s->data[s->top] = val;
  ++s->top;
}

int stack_peek(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  assert(s->top > 0);
  return s->data[s->top - 1];
}

int stack_pop(struct int_stack *s) {
  assert(valid_stack_ptr(s));
  assert(s->top > 0);
  --s->top;
  return s->data[s->top];
}
```

Notice two details in `stack.c`:
1. **`#include "stack.h"` goes FIRST!** Including your own header first proves `stack.h` is self-contained (remember `stack.h` itself needed `#include <stdbool.h>`!).
2. **`static bool valid_stack_ptr(...)`:** Putting `static` on a top-level function (or global variable) inside a `.c` file gives it **internal linkage** (invisible outside `stack.c`). That is C's direct equivalent of putting helpers inside `(local ...)` in Scheme! Without `static`, another `.c` file defining a function with the same helper name causes a **duplicate symbol linker error**.

---

## 4. The Client File (`02-adt-demo.c`): Using Only the Interface

Watch `brackets_balanced` in `02-adt-demo.c` treat `struct int_stack` strictly as a black box:

```c
// brackets_balanced(expr) returns true iff (), [], {} brackets in expr are
// properly nested and matched, using stack.h strictly through its interface.
// requires: expr != NULL
// time: O(|expr|)
bool brackets_balanced(const char *expr) {
  assert(expr != NULL);
  struct int_stack st;
  stack_init(&st);
  for (size_t i = 0; expr[i] != '\0'; ++i) {
    char ch = expr[i];
    if (ch == '(' || ch == '[' || ch == '{') {
      if (stack_is_full(&st)) {
        return false;
      }
      stack_push(&st, ch);
    } else if (ch == ')' || ch == ']' || ch == '}') {
      if (stack_is_empty(&st) || stack_pop(&st) != matching_open(ch)) {
        return false;
      }
    }
  }
  return stack_is_empty(&st);
}
```

Even if tomorrow you rewrote `stack.c` to store items reversed from index `63` downwards instead of `0` upwards, `brackets_balanced` would not change a single line!

---

## 5. How Separate Compilation Works

When a program grows to 20 modules, recompiling everything after a one-line fix wastes time. C separates **compilation** (`.c` -> `.o` machine code with unresolved cross-module calls) from **linking** (`.o` + `.o` -> final executable):

```text
stack.c -------(clang -c)------> stack.o ----+
                                              +--(linker)--> app
02-adt-demo.c -(clang -c)------> 02-adt-demo.o-+
```

Try running the two steps explicitly in your shell:

```sh
clang -std=c99 -Wall -Wextra -Werror -pedantic -c stack.c -o /tmp/stack.o
clang -std=c99 -Wall -Wextra -Werror -pedantic -c 02-adt-demo.c -o /tmp/demo.o
clang /tmp/stack.o /tmp/demo.o -o /tmp/u5_demo && /tmp/u5_demo
```

`Makefile` (Unit 09) automates this: if you edit only `02-adt-demo.c`, `make` recompiles only `02-adt-demo.o` and relinks without touching `stack.o`!

---

## 6. Information Hiding in Scheme (`module`, `provide`, `require`) and C Libraries (`-l`, `-L`)

Racket modules and C's compile-and-link split answer the same question: how do you publish a contract while keeping the implementation private? A Racket file is itself a `(module ...)` form: `provide` lists the exported names (the `.h` role) and every definition left off that list plays `static` (the `.c` role):

```text
;; Inside rat.rkt: one module mirrors rat.h (provide) + rat.c (definitions)
#lang racket

(define (gcd-pos a b) ...)      ; private: never listed in provide
(define (make-rat n d) ...)     ; implementation, like rat_make in rat.c
(define (rat-add a b) ...)

(provide make-rat               ; the public contract, like rat.h
         rat-add)

;; Inside client.rkt (mirrors a .c file that #includes "rat.h"):
#lang racket
(require "rat.rkt")             ; imports only the provided names
(define r (make-rat 3 4))       ; (gcd-pos 9 6) here: unresolved error
```

`(require "rat.rkt")` plays the role of `#include "rat.h"` plus linking the compiled module: the client sees the contract, never the private helpers.

C libraries scale the same idea to precompiled code. `-lNAME` tells the linker to search for `libNAME.a` (a static archive, an `ar`-packed bundle of `.o` files) or `libNAME.so` (a shared object) and pull in the symbols your code references. `-L/some/dir` adds a directory to that search, the link-time twin of the compile-time `-I/some/dir` include path. You have already met one library: `01-structs-and-typedef.c` calls `sqrt` from the math library, which on Linux/macOS needs an explicit `-lm` on the link command.

---

## Gotchas Checklist

1. **Forgetting `#include "stack.h"` inside `stack.c`:** Causes silent type mismatch bugs between header and implementation. Always include your own `.h` first.
2. **Putting function bodies (non-`static`) or global variable definitions inside a `.h` file:** When two `.c` files include that `.h`, the linker screams `multiple definition`! Headers carry declarations, `typedef`s, and `#define` constants; `.c` files carry definitions.
3. **Compiling only `02-adt-demo.c` without `stack.c`:** Produces `undefined reference to stack_init` from the **linker** (not the compiler!). Whenever you see `undefined reference` or `unresolved external symbol`, you forgot to link a `.c` or `.o` file.
4. **Calling `stack_pop` without checking `stack_is_empty` first:** Violates `stack_pop`'s `requires:` precondition and aborts on `assert(s->top > 0)`.

## Fun Hook

In 1972, David Parnas published a paper comparing two ways to split a small indexing program into modules: splitting by **execution steps** (flowchart order) versus splitting around **design decisions likely to change** (data representation, called **information hiding**). Every `.h`/`.c` boundary you write in CS 136 is Parnas's 1972 insight running on your compiler.
