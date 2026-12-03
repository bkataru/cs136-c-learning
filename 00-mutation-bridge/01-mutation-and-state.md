# 00-01: Mutation, Sequencing, and Why Substitution Breaks

**File:** `01-mutation-and-state.rkt` (verify: `racket 01-mutation-and-state.rkt`) · **Language:** Advanced Student (ASL)

## Learning Goals

By the end of this lesson you can:

1. Explain what **referential transparency** is and how `set!` destroys it.
2. Sequence side effects with `begin` and predict what a `begin` block returns.
3. Prove by trace why CS 135's substitution model fails once evaluation order and mutation interact.
4. Perform basic console output with `display` and `newline`.
5. Encapsulate private mutable state inside `local` + `lambda` (primitive objects) and distinguish two independent objects from two **aliases** pointing to the same box.

---

## 1. Time Enters the Program: `set!` and `begin`

Throughout CS 135, every function behaved like a mathematical equation. If `(withdraw 30)` returned `70` on line 10, calling `(withdraw 30)` again on line 500 returned `70` as well. That property is called **referential transparency**: an expression's meaning depends only on its inputs, never on when you evaluate it.

In Advanced Student Language (ASL), `set!` introduces time. Calling `(set! id expr)` evaluates `expr` and overwrites the value stored inside `id`'s box. Calling `(begin e1 e2 ... en)` runs `e1` through `en` strictly left to right, throws away the results of `e1` through `en-1`, and returns only the value of `en`.

```racket
(define balance 100)

;; withdraw : Number -> Number
;; Subtracts amount from global balance and returns the updated balance.
;; effects: mutates balance
(define (withdraw amount)
  (begin
    (set! balance (- balance amount))
    balance))

(withdraw 30)   ; => 70
(withdraw 30)   ; => 40  (same call, DIFFERENT answer!)

(check-expect (begin (set! balance 100) (withdraw 25)) 75)
(check-expect (withdraw 25) 50)
```

Look at the comment line `;; effects: mutates balance`. In CS 135, your design-recipe contracts listed only inputs and outputs (`Number -> Number`). In CS 136 (first in ASL, then in C), functions have a second channel: **side effects**. Any function that mutates state, prints to the screen, or reads input must declare an `effects:` clause in its contract.

### Tracing state over time

Instead of substituting values for `balance`, draw a **named box** in memory and cross out old values as time ticks forward:

```text
Initial:      [ balance: 100 ]
(withdraw 30) [ balance: 100 -> 70 ]   returns 70
(withdraw 30) [ balance:  70 -> 40 ]   returns 40
```

Same expression `(withdraw 30)`, two different answers. That single shift is the doorway into C.

---

## 2. What Does `set!` Return?

New students often write `(define (bump x) (set! counter (+ counter x)))` without adding `counter` at the end of a `begin`. When you test `(bump 5)` in the Interactions window, DrRacket prints `(void)`.

In C, a procedure that exists solely for its side effect returns `void`. In ASL, `set!` returns a special internal `#<set!-result>` marker that DrRacket displays as `(void)`. Notice an ASL quirk worth testing once so it never surprises you:

```racket
(void? (void))                                  ; => #true
(void? (set! balance 100))                      ; => #false
(equal? (set! balance 100) (set! balance 100))  ; => #true
(check-expect (void? (void)) #true)
(check-expect (void? (set! balance 100)) #false)
(check-expect (equal? (set! balance 100) (set! balance 100)) #true)
```

**Output:** `#true`, `#false`, `#true`.

The rule is simple: `set!` changes a box; it does not return the new value. If a caller needs the updated value back, put it as the final expression in `begin`.

---

## 3. Why Mutation Destroys CS 135's Substitution Model

In CS 135, DrRacket's Stepper solved every problem by textual replacement: take a defined name and plug its value wherever the name appears. Watch that model collapse on two tiny functions in `01-mutation-and-state.rkt`:

```racket
(define x 1)

(define (order-test-a)
  (begin
    (set! x 1)
    (+ x (begin (set! x 10) x))))

(order-test-a)   ; => 1 + 10 = 11 (left x read BEFORE set!, right x AFTER)

(define (order-test-b)
  (begin
    (set! x 1)
    (+ (begin (set! x 10) x) x)))

(order-test-b)   ; => 10 + 10 = 20 (set! ran BEFORE the right x was read!)

(check-expect (order-test-a) 11)
(check-expect (order-test-b) 20)
```

Under naive CS 135 substitution, `x` is replaced with `1` at the start of the `(+ ...)`, so both `(+ x (begin (set! x 10) x))` and `(+ (begin (set! x 10) x) x)` would predict `(+ 1 1) = 2` if `set!` could not reach the already-substituted `1`s. Left-to-right box mutation instead produces `11` in `order-test-a` and `20` in `order-test-b`.

Racket evaluates `(+ arg1 arg2)` left to right:
1. In `order-test-a`, `arg1` reads `x`'s box (`1`) *before* `arg2` executes `(set! x 10)` (`10`). Result: `11`.
2. In `order-test-b`, `arg1` mutates `x`'s box to `10` *before* `arg2` reads `x`'s box (`10`). Result: `20`.

**Why this matters:** The moment variables can change, a name is no longer an alias for a fixed value. A name is an address of a **mutable box**. C makes that truth explicit on every line (`int x = 1;`, `x = 10;`).

---

## 4. Basic I/O in Scheme: Output and Input

Printing to the terminal does not produce a mathematical value either; it sends characters to standard output (`stdout`) as a side effect.

```racket
;; announce-step : String Number -> Number
;; Prints a labelled trace line and returns val unchanged.
;; effects: writes to stdout
(define (announce-step label val)
  (begin
    (display label)
    (display ": ")
    (display val)
    (newline)
    val))

(announce-step "checkpoint" 42)
(check-expect (announce-step "quiet-check" 7) 7)
```

Notice `announce-step` prints `checkpoint: 42` on its own line *and* returns `42` because `val` is the final expression of `begin`. In Unit 01, `printf("checkpoint: %d\n", val);` does the same job in C (except C's `printf` returns how many characters were printed, which almost nobody uses).

Console **input** completes the pair: `(read)` pulls the next Scheme datum (a number, symbol, string, or list) from standard input and returns it, the mirror image of `display` pushing one datum out to standard output. Together `read` and `display` cover both halves of basic I/O, and Unit 01's `scanf` / `strtol` loops are their C counterparts.

---

## 5. State Encapsulation: Primitive Objects (`local` + `lambda` + `set!`)

Putting `(define balance 100)` at the top level creates a **global variable**. Any function anywhere in the program can overwrite `balance`, making bugs awful to track down.

How can a function keep its *own* private mutable box that nobody else can touch directly? Combine `local` and `lambda`:

```racket
;; make-counter : Number -> (-> Number)
;; Produces a zero-argument counter starting at start.
(define (make-counter start)
  (local [(define count start)]
    (lambda ()
      (begin
        (set! count (+ count 1))
        count))))

(define c1 (make-counter 0))
(define c-other (make-counter 100))

(c1)        ; => 1
(c1)        ; => 2
(c-other)   ; => 101  (independent private box!)
(c1)        ; => 3
```

Every call to `(make-counter ...)` allocates a brand-new `local` box for `count` and returns a `lambda` wired to that box:

```text
c1      ---> [ lambda () ] ---> [ count: 0 -> 1 -> 2 -> 3 ]
c-other ---> [ lambda () ] ---> [ count: 100 -> 101 ]
```

Note also a language-level detail: in ISL+ (CS 135), `(lambda () ...)` with zero arguments was rejected. ASL permits zero-argument functions so stateful "thunks" like `(c1)` can advance without dummy arguments.

---

## 6. Aliasing: Two Names, One Box

What happens if you write `(define c2 c1)` instead of calling `(make-counter 0)` again?

```racket
(define c2 c1)
(c1)   ; => 4
(c2)   ; => 5  (mutating through c1 affected c2, and vice versa!)
```

Look at the box-and-pointer diagram:

```text
c1 --+
     |--> [ lambda () ] ---> [ count: 3 -> 4 -> 5 ]
c2 --+
```

`c1` and `c2` are **aliases**: two distinct names pointing to the **exact same box**. Neither name "owns" a private copy. Calling `(c1)` bumps `count` from `3` to `4`, and calling `(c2)` bumps that exact same `count` from `4` to `5`.

In CS 135, aliasing never hurt anyone because immutable data cannot change behind another name's back. In CS 136, aliasing is the source of half the subtle bugs in C: pass two pointers `&a` and `&a` into `swap(int *pa, int *pb)` or `add_into(int *dst, int *src)`, and mutating `*pa` silently overwrites `*pb` before you finish reading it.

---

## 7. Multi-Message Primitive Objects (Dispatcher Pattern)

A real object usually supports several operations on its private state. In Scheme, you represent that with a `lambda` taking a symbol tag (just like mixed data in CS 135):

```racket
;; make-account : Number -> (Symbol Number -> Number)
;; Produces a bank account object protecting its own private balance.
(define (make-account initial)
  (local [(define bal initial)]
    (lambda (msg amt)
      (cond
        [(symbol=? msg 'deposit)
         (begin (set! bal (+ bal amt)) bal)]
        [(symbol=? msg 'withdraw)
         (cond
           [(> amt bal) (error "insufficient funds")]
           [else (begin (set! bal (- bal amt)) bal)])]
        [(symbol=? msg 'balance) bal]
        [else (error "unknown message")]))))

(define acct (make-account 50))
(acct 'balance 0)     ; => 50
(acct 'deposit 25)    ; => 75
(acct 'withdraw 40)   ; => 35
(acct 'balance 0)     ; => 35

(define acct-alias acct)
(acct-alias 'deposit 10)   ; => 45
(acct 'balance 0)          ; => 45 (both names share the same bal box)
```

Look closely at what `make-account` buys you:
1. Nobody outside `make-account` can write `(set! bal -9999)`. The invariant `bal >= 0` holds because `'withdraw` checks `(> amt bal)` before mutating.
2. You have already reinvented the core idea of **encapsulation** and **Abstract Data Types (ADTs)** before writing a single line of C. In Unit 05, C hides `struct` fields behind `.h` and `.c` files for the exact same reason.

---

## Gotchas Checklist

1. **Forgetting `begin`:** A branch in `cond` takes *one* answer expression. Writing two expressions without `begin` triggers a syntax error (or in some contexts silently breaks).
2. **Returning the result of `set!`:** `(begin (set! count (+ count 1)))` returns `(void)`-like `set!-result`, not the updated number.
3. **Global state pollution in tests:** If `check-expect` tests run after top-level code (remember DrRacket defers `check-expect` until after top-level evaluation!), sharing one global variable between top-level examples and `check-expect` tests creates order-dependent test failures. Give tests their own fresh instance, as `01-mutation-and-state.rkt` does with `test-acct`.
4. **Assuming evaluation order doesn't matter:** As `order-test-a` and `order-test-b` prove, once `set!` exists, expression order changes answers. (In C, `f(x++, x)` is even worse: C does not guarantee argument evaluation order, making it **undefined behavior**!)

---

## Why This Matters for CS 136

In C, *every* local variable is a mutable box, `=` is `set!`, `{ s1; s2; }` is `begin`, and pointers are explicit arrows between boxes. Nothing in Unit 01 or Unit 02 introduces a completely foreign concept if you already understand why `(c1)` and `(c2)` interfere when aliased, and why substitution fails when `set!` runs.

## Fun Hook

In pure functional CS 135, two expressions with the same text always mean the same thing, so you can rewrite code like high-school algebra. The day you add `set!`, algebra breaks: `x - x` is no longer guaranteed to be `0` if `x` happens to be a stateful call like `(c1) - (c1)` (which gives `1 - 2 = -1`)! Anytime someone tells you imperative programming is "easier" than functional programming, show them `(c1) - (c1)` returning `-1`.
