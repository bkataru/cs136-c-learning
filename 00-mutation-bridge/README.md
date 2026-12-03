# Unit 00: Mutation, State, and the Bridge to C

**Time budget:** ~2 h (two 1 hr concept walkthroughs + paper trace practice) · **Language:** Advanced Student Language (ASL) · **Prerequisites:** CS 135 (BSL, ISL+, recursion, structs, `local`, `lambda`).

## What This Unit Is About

In CS 135, every value is frozen at birth. Calling `(f 5)` at line 10 and `(f 5)` at line 900 produces the exact same result, because nothing can change an existing binding or struct field. This unit flips that switch in Racket's Advanced Student Language (ASL) so you see *why* mutation forces us to leave CS 135's substitution model behind and adopt the **memory box model** used by C.

Note on Waterloo CS 136: modern CS 136 teaches imperative programming directly in C rather than spending three weeks in ASL. This short bridge unit preserves the core ideas of the legacy Section 1 outline (`set!`, `begin`, I/O, closure objects, mutable structs, vectors, box-and-pointer diagrams, memory reuse vs. GC) so Lecture 1 of C makes complete sense on Day 1.

## Files in This Unit

| File | What it is | Verify |
|---|---|---|
| `01-mutation-and-state.md` | Lesson 1: `set!`, `begin`, I/O, why substitution breaks, private state with `local` + `lambda`, aliasing | Read alongside `.rkt` |
| `01-mutation-and-state.rkt` | All Lesson 1 code, verified (11 tests pass) | `racket 01-mutation-and-state.rkt` |
| `02-mutable-structs-and-vectors.md` | Lesson 2: `set-X-field!`, aliasing copies vs. references, mutable linked nodes, vectors, GC vs. reuse | Read alongside `.rkt` |
| `02-mutable-structs-and-vectors.rkt` | All Lesson 2 code, verified (8 tests pass) | `racket 02-mutable-structs-and-vectors.rkt` |
| `assignments.md` | 10 problems: 4 paper trace drills + 6 ASL coding exercises (no solutions) | Attempt on paper & DrRacket |
| `answers.md` | Full solutions, box-and-pointer diagrams, and trace walkthroughs | Check after attempting |
| `solutions.rkt` | Every coding solution, verified (23 tests pass) | `racket solutions.rkt` |

Two teaching choices worth flagging: console I/O is covered with `display` writing one datum to standard output and `read` consuming the next datum from standard input, and mutable linked nodes are built with `define-struct` (`mnode`) plus `set-mnode-next!` rather than `mcons`, which the ASL teaching language omits.

## Suggested Route (~2 h)

1. **`01-mutation-and-state.md`** (~45 min). Trace `order-test-a` and `order-test-b` on paper before running `01-mutation-and-state.rkt`. Draw boxes for `c1` and `c2` to see aliasing visually.
2. **`02-mutable-structs-and-vectors.md`** (~45 min). Compare `w-alias` against `w-copy` with box-and-arrow diagrams, then trace `vector-reverse!` step by step.
3. **`assignments.md`** (~30 min). Complete the four paper traces first, then code Problems 5-10 in DrRacket (Language: Advanced Student).

## Key Terms Checklist

Referential transparency · side effect · `set!` · `begin` · `(void)` / `set!-result` · order of evaluation · state encapsulation · primitive object / dispatcher · aliasing · `set-X-field!` · vector (`vector-ref`, `vector-set!`) · garbage collection vs. in-place reuse

**Next:** Unit 01 (`01-c-foundations/`) translates everything here into static types, C99 syntax, loops, and `clang`.
