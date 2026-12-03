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
