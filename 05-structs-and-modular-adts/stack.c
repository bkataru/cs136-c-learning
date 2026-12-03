// 05-structs-and-modular-adts/stack.c
// Implementation of the bounded integer Stack ADT.

#include "stack.h"
#include <assert.h>
#include <stddef.h>

// Private internal helper: static gives internal linkage so this symbol is
// invisible outside stack.c (C's module information-hiding mechanism).
static bool valid_stack_ptr(const struct int_stack *s) {
  return s != NULL && s->top >= 0 && s->top <= STACK_MAX_CAP;
}

void stack_init(struct int_stack *s) {
  assert(s != NULL);
  s->top = 0;
}

bool stack_is_empty(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top == 0;
}

bool stack_is_full(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top == STACK_MAX_CAP;
}

int stack_size(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  return s->top;
}

void stack_push(struct int_stack *s, int val) {
  assert(valid_stack_ptr(s));
  assert(s->top < STACK_MAX_CAP);
  s->data[s->top] = val;
  ++s->top;
}

int stack_peek(const struct int_stack *s) {
  assert(valid_stack_ptr(s));
  assert(s->top > 0);
  return s->data[s->top - 1];
}

int stack_pop(struct int_stack *s) {
  assert(valid_stack_ptr(s));
  assert(s->top > 0);
  --s->top;
  return s->data[s->top];
}
