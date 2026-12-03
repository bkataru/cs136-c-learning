#reader(lib "htdp-advanced-reader.ss" "lang")((modname 02-mutable-structs-and-vectors) (read-case-sensitive #t) (teachpacks ()) (htdp-settings #(#t constructor repeating-decimal #t #t none #f () #f)))

;; =====================================================================
;; 00-02: Struct Mutation, Vectors, Aliasing, and Memory Reuse (ASL)
;; Companion file: 02-mutable-structs-and-vectors.md
;; Language: Advanced Student Language (ASL)
;; Verify:   racket 02-mutable-structs-and-vectors.rkt
;; =====================================================================

;; ---------------------------------------------------------------------
;; 1. Mutable structs in ASL: set-NAME-field!
;; ---------------------------------------------------------------------
;; In BSL, define-struct gave you make-X, X-field, and X?.
;; In ASL, define-struct ALSO generates mutators: set-X-field!

(define-struct wallet (owner cents))
;; A Wallet is a (make-wallet String Number)

(define w1 (make-wallet "Aaron" 500))
(wallet-cents w1)   ; => 500

;; Mutate w1 in place instead of allocating a brand-new Wallet struct:
(set-wallet-cents! w1 750)
(wallet-cents w1)   ; => 750

;; ---------------------------------------------------------------------
;; 2. Box-and-pointer aliasing with mutable structs
;; ---------------------------------------------------------------------
;; Suppose two variables (or two structs) refer to the SAME struct box.
;; Changing a field through one reference immediately changes what the
;; other sees. Compare that against copying into a fresh struct.

(define w-alias w1)
(set-wallet-cents! w-alias 1000)
(wallet-cents w1)      ; => 1000! w1 and w-alias point to the same box

;; Explicit copy creates an independent box in memory:
(define w-copy (make-wallet (wallet-owner w1) (wallet-cents w1)))
(set-wallet-cents! w-copy 0)
(wallet-cents w1)      ; => 1000 (unchanged!)
(wallet-cents w-copy)  ; => 0

(check-expect (wallet-cents w1) 1000)
(check-expect (wallet-cents w-copy) 0)

;; ---------------------------------------------------------------------
;; 3. Mutable linked node preview (why shared/cyclic graphs exist)
;; ---------------------------------------------------------------------
;; A mutable node struct previews Unit 07's C linked list nodes.
;; Remember: in ASL, mutating next lets you rewire chains in O(1) space.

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

(check-expect (mnode-val (mnode-next n1)) 15)

;; ---------------------------------------------------------------------
;; 4. Vectors: O(1) indexed mutable arrays in Scheme
;; ---------------------------------------------------------------------
;; A list requires O(i) steps to reach index i via rest chains.
;; A vector stores elements side-by-side so vector-ref and vector-set!
;; jump to any index in O(1) time. This is the exact bridge to C arrays.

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

(check-expect (vector-ref squares 3) 9)
(check-expect (vector-ref vec 2) 999)

;; ---------------------------------------------------------------------
;; 5. In-place vector swap and reversal (preview of C loops!)
;; ---------------------------------------------------------------------
;; Notice: reversing a vector in place allocates ZERO new vectors.
;; It reuses the same memory slots by swapping mirrored positions.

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

(check-expect (equal? arr (vector 5 4 3 2 1)) #true)

;; ---------------------------------------------------------------------
;; 6. Memory reuse vs. garbage collection
;; ---------------------------------------------------------------------
;; Look at vector-reverse! above: aside from one temporary value tmp,
;; it reuses the 5 existing slots of arr. In BSL/ISL, reversing a 5-item
;; list creates 5 brand-new cons cells and leaves the old cells for the
;; garbage collector (GC) to sweep up later.
;; C has NO garbage collector: you manage reuse and freeing explicitly.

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
(check-expect (vector-sum (vector 10 20 30 40)) 100)
(check-expect (vector-sum (vector)) 0)
