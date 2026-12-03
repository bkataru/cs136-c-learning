#reader(lib "htdp-advanced-reader.ss" "lang")((modname solutions-00) (read-case-sensitive #t) (teachpacks ()) (htdp-settings #(#t constructor repeating-decimal #t #t none #f () #f)))

;; =====================================================================
;; Unit 00 Solutions: Mutation, State, Mutable Structs, and Vectors (ASL)
;; Verify: racket solutions.rkt
;; =====================================================================

;; ---------------------------------------------------------------------
;; Problem 5: make-countdown
;; ---------------------------------------------------------------------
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

(define cd (make-countdown 2))
(check-expect (cd) 2)
(check-expect (cd) 1)
(check-expect (cd) 0)
(check-expect (cd) 'done)
(check-expect (cd) 'done)

;; ---------------------------------------------------------------------
;; Problem 6: make-accumulator
;; ---------------------------------------------------------------------
;; make-accumulator : Number -> (Number -> Number)
;; Maintains a running total starting at init; each call adds dx and
;; returns the new total.
(define (make-accumulator init)
  (local [(define total init)]
    (lambda (dx)
      (begin
        (set! total (+ total dx))
        total))))

(define acc1 (make-accumulator 10))
(define acc2 (make-accumulator 0))
(check-expect (acc1 5) 15)
(check-expect (acc1 -3) 12)
(check-expect (acc2 4) 4)
(check-expect (acc1 8) 20)

;; ---------------------------------------------------------------------
;; Problem 7: make-pair and swap-pair!
;; ---------------------------------------------------------------------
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

(define pb (make-pair-box 3 9))
(swap-pair! pb)
(check-expect (pair-box-left pb) 9)
(check-expect (pair-box-right pb) 3)

;; ---------------------------------------------------------------------
;; Problem 8: vector-fill-squares! and vector-dot
;; ---------------------------------------------------------------------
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

(define sqv (vector 2 -3 5))
(vector-fill-squares! sqv)
(check-expect (equal? sqv (vector 4 9 25)) #true)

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

(check-expect (vector-dot (vector 1 2 3) (vector 4 5 6)) 32)
(check-expect (vector-dot (vector) (vector)) 0)

;; ---------------------------------------------------------------------
;; Problem 9: vector-rotate-left! (in-place cyclic shift by 1)
;; ---------------------------------------------------------------------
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

(define rot (vector 10 20 30 40))
(vector-rotate-left! rot)
(check-expect (equal? rot (vector 20 30 40 10)) #true)

;; ---------------------------------------------------------------------
;; Problem 10: make-bounded-stack (encapsulated vector + top index)
;; ---------------------------------------------------------------------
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

(define st (make-bounded-stack 3))
(check-expect (st 'empty? 0) #true)
(check-expect (st 'push 10) 1)
(check-expect (st 'push 20) 2)
(check-expect (st 'peek 0) 20)
(check-expect (st 'pop 0) 20)
(check-expect (st 'size 0) 1)
(check-expect (st 'pop 0) 10)
(check-expect (st 'empty? 0) #true)

;; Top-level proof outputs for CLI verification:
(define cd-proof (make-countdown 1))
(cd-proof)
(cd-proof)
(cd-proof)
(define acc-proof (make-accumulator 5))
(acc-proof 7)
(pair-box-left pb)
(pair-box-right pb)
(vector-ref sqv 1)
(vector-dot (vector 1 2 3) (vector 4 5 6))
(vector-ref rot 3)
(st 'push 99)
(st 'pop 0)
