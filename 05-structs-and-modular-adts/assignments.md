# Unit 05 Assignments: Structs, Modules, and ADTs

**Rules:**
- Attempt **Part A (Problems 1-3) on paper first**.
- Implement **Part B (Problems 4-10)** using clean C99 (`clang -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined`), splitting ADT implementations into separate `.h` and `.c` modules.
- Every line in `.c` and `.h` at most 80 characters. Include include guards, `static` internal helpers, and full contracts (`// fn(...)`, `// requires:`, `// effects:`, `// time:`).

---

## Part A: Paper Traces & Module Audits (In-Class)

### Problem 1: Padding & Alignment Prediction
Assuming 4-byte `int` (4-byte aligned), 8-byte `double` (8-byte aligned), and 1-byte `char`, predict `sizeof` for each struct:
```text
struct A { char c; double d; char e; };
struct B { double d; char c; char e; };
```
Why did reordering fields save a full third of the struct's memory?

### Problem 2: Separate Compilation Error Detective
Diagnose each build error without compiling:
1. `stack.c` defines `bool helper(int x) { return x > 0; }` (without `static`), and `client.c` ALSO defines `bool helper(int x) { return x < 0; }`. When does the error strike (compile or link) and why?
2. You run `clang -std=c99 -Wall -Werror 02-adt-demo.c -o demo` (omitting `stack.c`) and get `undefined reference to stack_push`. Why did `clang` wait until linking to fail?
3. Someone puts `int global_count = 0;` inside `foo.h`, and both `a.c` and `b.c` include `"foo.h"`. What fails?

### Problem 3: Ring Buffer Wraparound Trace
Consider a 4-slot circular queue (`cap = 4`, `head = 0`, `len = 0`):
1. Enqueue `10`, `20`, `30`. Draw `data[0..3]`, `head`, and `len`.
2. Dequeue twice. Draw `head` and `len`.
3. Enqueue `40`, `50`. Where in `data[0..3]` do `40` and `50` land using `(head + len) % cap`?

---

## Part B: Coding Problems

### Problem 4: `Rect` Area and Overlap *(easy)*
Define `typedef struct { int x; int y; int w; int h; } Rect;` and write:
- `int rect_area(const Rect *r)`
- `bool rects_overlap(const Rect *a, const Rect *b)` returning `true` iff `a` and `b` share **positive intersection area** (rectangles merely touching on an edge return `false`; zero-width/height rectangles return `false`).

### Problem 5 & 6: Normalized `Rat` ADT (`rat.h` + `rat.c`) *(medium)*
Create a multi-file Rational Number ADT (`typedef struct { int num; int den; } Rat;`):
- `Rat rat_make(int num, int den)`: enforces `den != 0`, keeps `den > 0` (flipping signs if `den < 0`), reduces to lowest terms using a **`static` `gcd_pos`** helper, and normalizes `0/x` to `0/1`.
- `Rat rat_add(Rat a, Rat b)` and `Rat rat_mul(Rat a, Rat b)` returning reduced results.
- `bool rat_equal(Rat a, Rat b)` checking mathematical equality cleanly.

### Problem 7 & 8: Bounded `CircularQueue` ADT (`cqueue.h` + `cqueue.c`) *(medium-challenge)*
Create a separate `cqueue.h` + `cqueue.c` module implementing a FIFO queue backed by a fixed array of capacity `CQUEUE_CAP = 16` with `int head` and `int len`:
- `cq_init`, `cq_is_empty`, `cq_is_full`, `cq_size`
- `cq_enqueue(q, val)` in $O(1)$ using `(q->head + q->len) % CQUEUE_CAP`
- `cq_front(q)` and `cq_dequeue(q)` in $O(1)$, advancing `q->head = (q->head + 1) % CQUEUE_CAP`
- Test wraparound thoroughly in `solutions.c`: enqueue 12 items, dequeue 8, enqueue 12 more to force the ring buffer across the end of `data[]`, then drain all 16!

### Problem 9: `BoundedSet` Sorted Array ADT *(medium)*
Define `BoundedSet` holding up to `32` unique integers kept strictly sorted:
- `void bset_init(BoundedSet *s)`
- `bool bset_contains(const BoundedSet *s, int x)` in **$O(\log \text{len})$** using binary search!
- `bool bset_insert(BoundedSet *s, int x)` returning `false` if duplicate or full; otherwise inserting in sorted order and returning `true`.
- `bool bset_remove(BoundedSet *s, int x)` deleting `x` if present while keeping sorted order.

### Problem 10: `eval_rpn_tokens` *(challenge)*
Using a stack, write `int eval_rpn_tokens(const int tokens[], int len, const bool is_op[])` evaluating Reverse Polish Notation (postfix) expressions supporting `+`, `-`, `*`! When `is_op[i]` is `true`, `tokens[i]` holds `'+'`, `'-'`, or `'*'`; otherwise `tokens[i]` is an integer operand. (Careful with subtraction order: `10 2 -` means `10 - 2 = 8`, NOT `2 - 10`!)
