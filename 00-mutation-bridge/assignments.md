# Unit 00 Assignments: Mutation, State, and Vectors (ASL)

**Rules:**
- Attempt **Problems 1-4 on paper first** (do not run DrRacket until you have written your predicted trace and box-and-pointer diagram).
- Code **Problems 5-10** in DrRacket using **Advanced Student Language** (`htdp-advanced-reader.ss`).
- Include full CS 135/136 contracts (`;; fn : ...`, `;; requires:`, `;; effects:`) and `check-expect` tests on fresh object instances.

---

## Part A: Paper Traces & Diagrams (In-Class Warmup)

### Problem 1: Broken Substitution
Trace what `r` evaluates to under ASL left-to-right evaluation, and explain why CS 135's substitution rule predicts the wrong answer:

```racket
(define n 2)
(define (step!)
  (begin
    (set! n (* n 3))
    n))
(define r (+ (step!) n (step!)))
```

### Problem 2: Aliasing vs. Copies
Draw the box-and-pointer diagram after each numbered line executes, and predict the final three values:

```racket
(define-struct box-num (val))
(define a (make-box-num 10))
(define b a)                        ; (1)
(define c (make-box-num 10))        ; (2)
(set-box-num-val! b 42)             ; (3)
(set-box-num-val! c 99)             ; (4)
(box-num-val a)
(box-num-val b)
(box-num-val c)
```

### Problem 3: Lost Chain Bug
Someone tries to splice `node-mid` between `node1` (value `1`) and `node2` (value `2`):

```racket
(define-struct lnode (val next))
(define node2 (make-lnode 2 empty))
(define node1 (make-lnode 1 node2))
(define node-mid (make-lnode 99 empty))
(set-lnode-next! node1 node-mid)
(set-lnode-next! node-mid (lnode-next node1))
```

Draw the box-and-pointer diagram after those last two lines! What structure did they accidentally build, and what happens if you try to sum `(lnode-next node1)`?

### Problem 4: The Empty Vector Edge Case
Consider `(vector-reverse! (vector))` from Lesson 02. Trace `left` and `right` on entry to `loop` and explain why it does not crash even though `(- (vector-length (vector)) 1)` is `-1`.

---

## Part B: ASL Coding Exercises

### Problem 5: `make-countdown` *(easy)*
Write `make-countdown : Nat -> (-> (union Nat Symbol))` that takes a starting natural number `start` and returns a zero-argument function. Each call returns the current count and decrements it by 1 down to `0`. Once the countdown passes `0`, every future call returns `'done`.
Example: for `(define cd (make-countdown 2))`, successive calls `(cd)` return `2`, `1`, `0`, `'done`, `'done`.

### Problem 6: `make-accumulator` *(easy)*
Write `make-accumulator : Number -> (Number -> Number)` taking an initial total `init`. It returns a function taking a number `dx`, adding `dx` to its private running total, and returning the updated total. Confirm two accumulators stay independent.

### Problem 7: `swap-pair!` *(easy)*
Define `(define-struct pair-box (left right))` and write `swap-pair! : PairBox -> Void` that swaps `left` and `right` inside the given struct in place. (Think ahead: what C function in Unit 02 mirrors this exact pattern?)

### Problem 8: `vector-fill-squares!` and `vector-dot` *(medium)*
1. Write `vector-fill-squares! : (vectorof Number) -> Void` that replaces every entry `v[i]` in place with `(sqr v[i])`. Example: `#(2 -3 5)` becomes `#(4 9 25)`.
2. Write `vector-dot : (vectorof Number) (vectorof Number) -> Number` returning the dot product $\sum_{i=0}^{n-1} u[i] \cdot v[i]$ without mutating either vector (`requires: (= (vector-length u) (vector-length v))`).

### Problem 9: `vector-rotate-left!` *(medium)*
Write `vector-rotate-left! : (vectorof X) -> Void` that cyclically shifts every element left by one index in place, moving slot `0` to the end (`n - 1`). Handle vectors of length `0` and `1` cleanly. Example: `#(10 20 30 40)` becomes `#(20 30 40 10)`.

### Problem 10: `make-bounded-stack` *(challenge)*
Using a fixed-size vector `(make-vector cap 0)` and a `top` index hidden inside `local`, write `make-bounded-stack : Nat -> (Symbol Number -> Any)` supporting messages:
- `'empty?`: returns `#true` iff `top = 0`
- `'size`: returns `top`
- `'push`: stores `val` at `top`, increments `top`, returns new `top` (errors if full)
- `'peek`: returns the top item without popping (errors if empty)
- `'pop`: decrements `top` and returns the popped item (errors if empty)
