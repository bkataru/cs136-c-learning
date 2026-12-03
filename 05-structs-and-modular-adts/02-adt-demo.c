// 05-structs-and-modular-adts/02-adt-demo.c
// Client module demonstrating balanced-brackets validation via stack.h.
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic stack.c 02-adt-demo.c

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "stack.h"

bool brackets_balanced(const char *expr);

static int matching_open(char close) {
  if (close == ')') { return '('; }
  if (close == ']') { return '['; }
  if (close == '}') { return '{'; }
  return 0;
}

// brackets_balanced(expr) returns true iff (), [], {} brackets in expr are
// properly nested and matched, using stack.h strictly through its interface.
// requires: expr != NULL
// time: O(|expr|)
bool brackets_balanced(const char *expr) {
  assert(expr != NULL);
  struct int_stack st;
  stack_init(&st);
  for (size_t i = 0; expr[i] != '\0'; ++i) {
    char ch = expr[i];
    if (ch == '(' || ch == '[' || ch == '{') {
      if (stack_is_full(&st)) {
        return false;
      }
      stack_push(&st, ch);
    } else if (ch == ')' || ch == ']' || ch == '}') {
      if (stack_is_empty(&st) || stack_pop(&st) != matching_open(ch)) {
        return false;
      }
    }
  }
  return stack_is_empty(&st);
}

int main(void) {
  // 1. Direct Stack ADT operations
  struct int_stack s;
  stack_init(&s);
  assert(stack_is_empty(&s));
  stack_push(&s, 10);
  stack_push(&s, 20);
  stack_push(&s, 30);
  assert(stack_size(&s) == 3);
  assert(stack_peek(&s) == 30);
  assert(stack_pop(&s) == 30);
  assert(stack_pop(&s) == 20);
  assert(stack_pop(&s) == 10);
  assert(stack_is_empty(&s));

  // 2. Real application built strictly over the Stack ADT interface
  assert(brackets_balanced("(+ 1 (* 2 [3 4]))"));
  assert(brackets_balanced("{a(b[c]d)e}"));
  assert(brackets_balanced(""));
  assert(!brackets_balanced("(]"));
  assert(!brackets_balanced("((1 2)"));
  assert(!brackets_balanced("())"));

  printf("02-adt-demo.c: all assertions passed!\n");
  printf("balanced(\"{([])}\")=%d, balanced(\"(]\")=%d\n",
         brackets_balanced("{([])}"), brackets_balanced("(]"));
  return 0;
}
