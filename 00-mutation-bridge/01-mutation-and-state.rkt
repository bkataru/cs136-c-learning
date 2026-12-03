#reader(lib "htdp-advanced-reader.ss" "lang")((modname 01-mutation-and-state) (read-case-sensitive #t) (teachpacks ()) (htdp-settings #(#t constructor repeating-decimal #t #t none #f () #f)))

;; =====================================================================
;; 00-01: Mutation, Sequencing, I/O, and State Encapsulation (ASL)
;; Companion file: 01-mutation-and-state.md
;; Language: Advanced Student Language (ASL)
;; Verify:   racket 01-mutation-and-state.rkt
;; =====================================================================

;; ---------------------------------------------------------------------
;; 1. set! and begin: time enters the program
;; ---------------------------------------------------------------------
;; In BSL and ISL+, (f 5) on line 10 and (f 5) on line 900 ALWAYS give
;; the same value. In ASL, set! mutates the binding of a defined name,
;; and begin evaluates expressions left-to-right for their side effects,
;; returning ONLY the value of the last expression.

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

;; Reset balance for later examples
(set! balance 100)

;; ---------------------------------------------------------------------
;; 2. What does set! return? An uninformative void-like result
;; ---------------------------------------------------------------------
;; Calling (set! balance 100) changes the box for balance and returns an
;; internal set!-result value that DrRacket displays as (void). Notice
;; an ASL quirk: it is NOT the same object as (void), so
;; (void? (set! ...)) is #false, whereas two (set! ...) results are
;; equal? to each other. Either way, if a function ends in set! without
;; returning a value, callers receive an uninformative placeholder.

(void? (void))                                  ; => #true
(void? (set! balance 100))                      ; => #false
(equal? (set! balance 100) (set! balance 100))  ; => #true
(check-expect (void? (void)) #true)
(check-expect (void? (set! balance 100)) #false)
(check-expect (equal? (set! balance 100) (set! balance 100)) #true)

;; ---------------------------------------------------------------------
;; 3. Why mutation breaks CS135's substitution model
;; ---------------------------------------------------------------------
;; Substitution says: replace every occurrence of a name with its value.
;; Watch what happens when an expression mutates x in the middle of an
;; addition: left-to-right argument order suddenly changes the answer.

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

;; ---------------------------------------------------------------------
;; 4. Basic I/O in Scheme: display and newline
;; ---------------------------------------------------------------------
;; Output is a side effect too. You do not see "return values" for I/O;
;; you see text written to stdout in the exact order begin runs things.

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

;; ---------------------------------------------------------------------
;; 5. State encapsulation: primitive objects with local + lambda + set!
;; ---------------------------------------------------------------------
;; Global variables (like balance above) are fragile because ANY function
;; anywhere can mutate them. Wrapping a variable inside local and returning
;; a lambda creates a private box that only the returned function can touch.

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

;; ---------------------------------------------------------------------
;; 6. Aliasing: two names pointing to the SAME box
;; ---------------------------------------------------------------------
;; (define c2 c1) does NOT copy the counter. It creates an alias: two
;; names wired to the exact same local count box.

(define c2 c1)
(c1)   ; => 4
(c2)   ; => 5  (mutating through c1 affected c2, and vice versa!)

;; ---------------------------------------------------------------------
;; 7. A multi-message primitive object (dispatcher pattern)
;; ---------------------------------------------------------------------
;; In Scheme, an object with multiple operations is a function taking a
;; command symbol ('deposit, 'withdraw, 'balance) and returning an answer.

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

;; check-expect blocks run AFTER top-level expressions in ASL, so give
;; them their own fresh account instance (test-acct) separate from acct:
(define test-acct (make-account 200))
(check-expect (test-acct 'deposit 50) 250)
(check-expect (test-acct 'withdraw 80) 170)
(check-expect (test-acct 'balance 0) 170)

;; Top-level proof output from acct (already mutated above):
(acct 'balance 0)          ; => 45
