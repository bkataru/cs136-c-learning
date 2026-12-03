# 00-02: Struct Mutation, Vectors, Aliasing, and Memory Reuse

**File:** `02-mutable-structs-and-vectors.rkt` (verify: `racket 02-mutable-structs-and-vectors.rkt`) · **Language:** Advanced Student (ASL)

## Learning Goals

By the end of this lesson you can:

1. Mutate struct fields in place using ASL's `set-NAME-field!` mutators.
2. Draw accurate box-and-pointer diagrams distinguishing **aliasing** (sharing one box) from **copying** (two separate boxes).
3. Splicing a mutable linked node into a chain in $O(1)$ space using `set-mnode-next!`.
4. Create, read, and mutate Scheme **vectors** (`vector`, `build-vector`, `vector-length`, `vector-ref`, `vector-set!`) in $O(1)$ per access.
5. Contrast **in-place memory reuse** with **garbage collection (GC)** and explain why C requires manual memory management.

---

## 1. Mutable Structs in ASL: `set-NAME-field!`

In BSL, `(define-struct wallet (owner cents))` created a constructor (`make-wallet`), selectors (`wallet-owner`, `wallet-cents`), and a predicate (`wallet?`). To "add 250 cents" in BSL, you had to build an entirely new `Wallet` struct while keeping the old fields.

In ASL, `define-struct` generates one more set of functions: **mutators** named `set-NAME-field!`.

```racket
(define-struct wallet (owner cents))
;; A Wallet is a (make-wallet String Number)

(define w1 (make-wallet "Aaron" 500))
(wallet-cents w1)   ; => 500

;; Mutate w1 in place instead of allocating a brand-new Wallet struct:
(set-wallet-cents! w1 750)
(wallet-cents w1)   ; => 750
```

**Output:** `500`, then `750`.

The exclamation mark (`!`) is Scheme's polite warning flag: "this function mutates existing memory instead of returning a new value." Think of `set-wallet-cents!` as the Scheme twin of C's `w1->cents = 750;`.

---

## 2. Box-and-Pointer Diagrams: Alias vs. Copy

Watch what happens when you bind `w-alias` directly to `w1`, versus explicitly allocating a second `make-wallet`:

```racket
(define w-alias w1)
(set-wallet-cents! w-alias 1000)
(wallet-cents w1)      ; => 1000! w1 and w-alias point to the same box

;; Explicit copy creates an independent box in memory:
(define w-copy (make-wallet (wallet-owner w1) (wallet-cents w1)))
(set-wallet-cents! w-copy 0)
(wallet-cents w1)      ; => 1000 (unchanged!)
(wallet-cents w-copy)  ; => 0
```

**Output:** `1000`, `1000`, `0`.

Draw the box-and-pointer diagram on paper before moving on:

```text
w1 ------+
         |--> [ wallet | owner: "Aaron" | cents: 750 -> 1000 ]
w-alias -+

w-copy -----> [ wallet | owner: "Aaron" | cents: 1000 -> 0  ]
```

Two rules explain almost every pointer bug you will encounter in CS 136:
1. Assignment (`(define w-alias w1)` in Scheme, or `int *q = p;` in C) **copies the arrow**, not the box.
2. Constructing a fresh record (`make-wallet` in Scheme, `malloc` + copy in C) **allocates a new box**.

---

## 3. Splicing Mutable Linked Nodes (Preview of Unit 07)

Why did early C programmers love pointers inside structs? Because updating a pointer in the middle of a chain avoids rebuilding the entire chain ahead of it.

In CS 135, inserting `15` after the first element of `(list 10 20)` required allocating a brand-new `10` cell pointing to `(cons 15 (cons 20 empty))`. In ASL (and C), you allocate *one* new node `n-mid` and rewire `n1`'s `next` field in place:

One language-level note: full `#lang racket` ships mutable pairs, so the same chain could be built from `mcons` cells and rewired with `set-mcar!` and `set-mcdr!`. HtDP teaching languages (ASL included) deliberately omit `mcons`, so this unit expresses a mutable list with `(define-struct mnode (val next))` plus the generated mutator `set-mnode-next!`. Both encodings carry the same idea: a mutable cell holding a value and a rewritable link to the next cell.

```racket
(define-struct mnode (val next))
;; An MList is one of:
;; - empty
;; - (make-mnode Number MList)

(define n2 (make-mnode 20 empty))
(define n1 (make-mnode 10 n2))

;; Splice a new node (make-mnode 15 ...) right between n1 and n2:
(define n-mid (make-mnode 15 (mnode-next n1)))
(set-mnode-next! n1 n-mid)

(mnode-val n1)                         ; => 10
(mnode-val (mnode-next n1))            ; => 15
(mnode-val (mnode-next (mnode-next n1))) ; => 20
```

Trace the arrows before and after `(set-mnode-next! n1 n-mid)`:

```text
Before:  n1 ---> [ 10 | * ] ---> [ 20 | empty ]  <--- n2

Step 1:  n-mid -> [ 15 | * ] --------^
                  (n-mid->next points to n2)

Step 2:  n1 ---> [ 10 | * ] ---> [ 15 | * ] ---> [ 20 | empty ]
```

**Order trap:** Notice we set `(mnode-next n1)` into `n-mid` *before* overwriting `n1`'s `next` field with `n-mid`! If you wrote `(set-mnode-next! n1 ...)` before saving `(mnode-next n1)`, the pointer to `n2` (`20`) would be lost forever. In Unit 07, that mistake causes both a corrupted list and a **memory leak**.

---

## 4. Vectors: $O(1)$ Indexed Arrays in Scheme

Lists are sequential chains: reaching the 10,000th item with `list-ref` walks 10,000 `rest` pointers ($O(n)$ time). A **vector** lays elements out in contiguous numbered slots `0, 1, ..., n-1`, so reading (`vector-ref`) or overwriting (`vector-set!`) any slot takes **$O(1)$ constant time**, regardless of vector size.

| Operation | List (CS 135) | Vector (ASL) | C Array (Unit 03) |
|---|---|---|---|
| Create fixed-size | `(list 10 20 30)` | `(vector 10 20 30)` | `int a[] = {10, 20, 30};` |
| Length | `(length lst)` ($O(n)$) | `(vector-length v)` ($O(1)$) | Passed separately as `len` |
| Read index `i` | `(list-ref lst i)` ($O(i)$) | `(vector-ref v i)` ($O(1)$) | `a[i]` ($O(1)$) |
| Write index `i` | Rebuild list ($O(i)$ space) | `(vector-set! v i val)` ($O(1)$) | `a[i] = val;` ($O(1)$) |

```racket
(define vec (vector 10 20 30 40))
(vector-length vec)   ; => 4
(vector-ref vec 0)    ; => 10  (zero-based indexing, just like C)
(vector-ref vec 2)    ; => 30

(vector-set! vec 2 999)
(vector-ref vec 2)    ; => 999

;; Build a vector of size n with build-vector (like a C loop initializer):
(define squares (build-vector 5 (lambda (i) (* i i))))
(vector-ref squares 0)   ; => 0
(vector-ref squares 4)   ; => 16
```

**Output:** `4`, `10`, `30`, `999`, `0`, `16`.

Notice the bounds: a vector of length `4` has valid indices `0, 1, 2, 3`. In Scheme, `(vector-ref vec 4)` halts loudly with an out-of-bounds error. In C, `vec[4]` does **not** raise a friendly error; it reads whatever random neighbor memory sits past the array (**undefined behavior**). Build your off-by-one instincts in ASL now while the guardrails still catch you.

---

## 5. In-Place Reversal and Index Loops

Because `vector-ref` and `vector-set!` are $O(1)$, you can reverse an entire vector without creating a new vector by swapping mirrored indices from the outside inward (`left = 0`, `right = n - 1`, walking inward until `left >= right`):

```racket
;; vector-swap! : (vectorof X) Nat Nat -> Void
;; Swaps the elements at indices i and j inside v.
;; requires: 0 <= i < (vector-length v), 0 <= j < (vector-length v)
;; effects: mutates v[i] and v[j]
(define (vector-swap! v i j)
  (local [(define tmp (vector-ref v i))]
    (begin
      (vector-set! v i (vector-ref v j))
      (vector-set! v j tmp))))

;; vector-reverse! : (vectorof X) -> Void
;; Reverses v in place by swapping indices from the outside inward.
;; effects: mutates v
(define (vector-reverse! v)
  (local [(define (loop left right)
            (cond
              [(>= left right) (void)]
              [else
               (begin
                 (vector-swap! v left right)
                 (loop (+ left 1) (- right 1)))]))]
    (loop 0 (- (vector-length v) 1))))

(define arr (vector 1 2 3 4 5))
(vector-reverse! arr)
(vector-ref arr 0)   ; => 5
(vector-ref arr 1)   ; => 4
(vector-ref arr 4)   ; => 1
```

Look closely at the local helper `(loop left right)`:
1. It tests a stopping condition (`(>= left right)`).
2. It runs an effect (`vector-swap!`).
3. It tail-recurses immediately with updated indices (`left + 1`, `right - 1`).

That recursive helper *is* a C `while (left < right)` loop wearing Racket clothes. In Unit 03 (`01-arrays-and-pointer-math.c`), you will write `reverse_array` with the exact same `tmp`, `left++`, and `right--`.

---

## 6. Memory Reuse vs. Garbage Collection

Compare two ways to process a million-element sequence:
- **CS 135 immutable list style:** Every update allocates fresh `cons` boxes. Old `cons` boxes become unreachable garbage, and Racket's **garbage collector (GC)** periodically pauses to scan live pointers and reclaim dead boxes.
- **In-place vector / C style:** `vector-reverse!` and `vector-sum` reuse the existing slots without allocating extra memory (`O(1)` auxiliary space):

```racket
;; vector-sum : (vectorof Number) -> Number
;; Computes the sum of all elements in v without allocating anything.
(define (vector-sum v)
  (local [(define n (vector-length v))
          (define (go i acc)
            (cond
              [(= i n) acc]
              [else (go (+ i 1) (+ acc (vector-ref v i)))]))]
    (go 0 0)))

(vector-sum (vector 10 20 30 40))   ; => 100
```

C gives you raw speed and zero GC pauses precisely because it puts **you** in charge of memory reuse and manual allocation (`malloc` / `free`). There is no background janitor cleaning up forgotten nodes.

---

## Gotchas Checklist

1. **Swapping without `tmp`:** Writing `(vector-set! v i (vector-ref v j))` first clobbers `v[i]` before you copy it to `v[j]`. Always save `tmp` first.
2. **Off-by-one on `(- (vector-length v) 1)`:** Valid indices stop at `length - 1`. An empty vector `(vector)` has length `0`, so `right` starts at `-1`, making `(>= 0 -1)` true immediately! Never skip testing the empty vector.
3. **Aliasing during slice/splice:** When rewiring linked nodes, save the old `next` pointer before mutating `next`, or you orphan the rest of the chain.
4. **Assuming `equal?` checks identity:** `(equal? (make-wallet "A" 10) (make-wallet "A" 10))` compares contents (`#true`), whereas two distinct `make-wallet` boxes do *not* share mutations. Aliasing is about box identity, not content equality.

## Fun Hook

In 1958-1959, John McCarthy invented Lisp and its **garbage collector** so programmers would stop spending half their week tracking down dropped pointers by hand. Twelve years later, Dennis Ritchie designed **C** right after Unix outgrew assembly, deliberately leaving the garbage collector *out* so the operating system kernel could control every byte of hardware memory directly. CS 135 lived in McCarthy's world; CS 136 hands you Ritchie's keys.
