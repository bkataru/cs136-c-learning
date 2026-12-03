# Unit 00 Answers & Explanations

All ASL code below is copied verbatim from `solutions.rkt` (verified with `racket solutions.rkt`, all 23 `check-expect` tests passing).

---

## Part A: Paper Traces

### Problem 1: Broken Substitution
Left-to-right trace inside `(+ (step!) n (step!))`:
1. Start: `[ n: 2 ]`.
2. Evaluate first operand `(step!)`: `n` becomes `6`, returns `6`.
3. Evaluate second operand `n`: reads the updated box, returning `6`.
4. Evaluate third operand `(step!)`: `n` becomes `18`, returns `18`.
5. `(+ 6 6 18)` produces **`30`**, leaving `n = 18`.

Why substitution fails: substitution expects `n` in the middle to equal its initial value `2`, or expects both `(step!)` calls to return the same number (`6`). Neither holds once state changes mid-expression.

### Problem 2: Aliasing vs. Copies
```text
(1) a --+
        |--> [ box-num | val: 10 ]
    b --+

(2) c -----> [ box-num | val: 10 ]

(3) b changes shared box: 10 -> 42 (both a and b see 42)
(4) c changes its own box: 10 -> 99 (a and b stay 42)
```
Final three values: `42`, `42`, `99`.

### Problem 3: Lost Chain Bug
After `(set-lnode-next! node1 node-mid)`, `(lnode-next node1)` *already* points to `node-mid`. So `(set-lnode-next! node-mid (lnode-next node1))` sets `node-mid`'s `next` field **back to `node-mid` itself**!

```text
node1 ---> [ 1 | * ] ---> [ 99 | * ] --+
                          ^            |
                          +------------+   (infinite self-loop!)

node2 ---> [ 2 | empty ]   (orphaned! garbage!)
```
`node2` is unreachable garbage, and any recursive sum over `node1` enters an **infinite loop** cycling on `99`.

### Problem 4: Empty Vector Edge Case
When `v = (vector)`, `(vector-length v)` is `0`, so `(loop 0 -1)` runs. The very first `cond` test `(>= left right)` checks `(>= 0 -1)`, which is `#true`. It returns `(void)` immediately without ever calling `vector-ref` or `vector-set!`.

---

## Part B: Coding Solutions

### Problem 5: `make-countdown`

```racket
;; make-countdown : Nat -> (-> (union Nat Symbol))
;; Returns a zero-arg function that counts down from start to 0, then
;; returns 'done on every subsequent call.
(define (make-countdown start)
  (local [(define cur start)]
    (lambda ()
      (cond
        [(< cur 0) 'done]
        [else
         (local [(define out cur)]
           (begin
             (set! cur (- cur 1))
             out))]))))
```

Notice why `out` is bound *before* `(set! cur (- cur 1))`: if you mutated `cur` first, returning `cur` would skip `start` and return `start - 1`. Saving the old value in `out` before mutating is the post-decrement idiom (`cur--` in C!).

### Problem 6: `make-accumulator`

```racket
;; make-accumulator : Number -> (Number -> Number)
;; Maintains a running total starting at init; each call adds dx and
;; returns the new total.
(define (make-accumulator init)
  (local [(define total init)]
    (lambda (dx)
      (begin
        (set! total (+ total dx))
        total))))
```

Each call to `make-accumulator` allocates its own `local` box for `total`, so `acc1` and `acc2` stay completely independent.

### Problem 7: `swap-pair!`

```racket
(define-struct pair-box (left right))
;; A PairBox is a (make-pair-box Number Number)

;; swap-pair! : PairBox -> Void
;; Swaps the left and right fields of p in place.
;; effects: mutates p
(define (swap-pair! p)
  (local [(define tmp (pair-box-left p))]
    (begin
      (set-pair-box-left! p (pair-box-right p))
      (set-pair-box-right! p tmp))))
```

This is the exact Scheme blueprint for Unit 02's `swap(int *pa, int *pb)`: dereference one box into `tmp`, overwrite the first box with the second, then write `tmp` into the second.

### Problem 8: `vector-fill-squares!` and `vector-dot`

```racket
;; vector-fill-squares! : (vectorof Number) -> Void
;; Replaces each entry v[i] with v[i] * v[i] in place.
;; effects: mutates v
(define (vector-fill-squares! v)
  (local [(define n (vector-length v))
          (define (go i)
            (cond
              [(= i n) (void)]
              [else
               (begin
                 (vector-set! v i (sqr (vector-ref v i)))
                 (go (+ i 1)))]))]
    (go 0)))
```

```racket
;; vector-dot : (vectorof Number) (vectorof Number) -> Number
;; Computes the dot product of equal-length vectors u and v.
;; requires: (= (vector-length u) (vector-length v))
(define (vector-dot u v)
  (local [(define n (vector-length u))
          (define (go i acc)
            (cond
              [(= i n) acc]
              [else
               (go (+ i 1)
                   (+ acc (* (vector-ref u i) (vector-ref v i))))]))]
    (go 0 0)))
```

Notice how cleanly both index loops translate to C `for (int i = 0; i < n; ++i)` in Unit 01 and Unit 03.

### Problem 9: `vector-rotate-left!`

```racket
;; vector-rotate-left! : (vectorof X) -> Void
;; Shifts every element left by 1, moving element 0 to the end.
;; effects: mutates v
(define (vector-rotate-left! v)
  (local [(define n (vector-length v))]
    (cond
      [(<= n 1) (void)]
      [else
       (local [(define first-val (vector-ref v 0))
               (define (shift i)
                 (cond
                   [(= i (- n 1)) (vector-set! v (- n 1) first-val)]
                   [else
                    (begin
                      (vector-set! v i (vector-ref v (+ i 1)))
                      (shift (+ i 1)))]))]
         (shift 0))])))
```

Why left-to-right (`i = 0` up to `n - 2`)? Because `v[i]` is overwritten *after* it was already copied left into `v[i - 1]`, and `v[0]` was saved in `first-val` first. Try shifting right without thinking about direction and you overwrite every element with `v[n - 1]`.

### Problem 10: `make-bounded-stack`

```racket
;; make-bounded-stack : Nat -> (Symbol Number -> Any)
;; Returns a stack object with fixed capacity cap supporting
;; 'push, 'pop, 'peek, 'size, and 'empty?.
(define (make-bounded-stack cap)
  (local [(define data (make-vector cap 0))
          (define top 0)]
    (lambda (msg val)
      (cond
        [(symbol=? msg 'empty?) (= top 0)]
        [(symbol=? msg 'size) top]
        [(symbol=? msg 'push)
         (cond
           [(= top cap) (error "stack overflow")]
           [else
            (begin
              (vector-set! data top val)
              (set! top (+ top 1))
              top)])]
        [(symbol=? msg 'peek)
         (cond
           [(= top 0) (error "stack empty")]
           [else (vector-ref data (- top 1))])]
        [(symbol=? msg 'pop)
         (cond
           [(= top 0) (error "stack empty")]
           [else
            (begin
              (set! top (- top 1))
              (vector-ref data top))])]
        [else (error "unknown message")]))))
```

Look closely at `'pop`: we decrement `top` first, *then* read `(vector-ref data top)`, reusing that slot later on the next `'push` without touching or erasing the old byte. In Unit 05 (`stack.h` / `stack.c`), your C bounded stack ADT works identically: `s->data` + `s->top`!
