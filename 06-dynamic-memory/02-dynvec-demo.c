// 06-dynamic-memory/02-dynvec-demo.c
// Client using opaque DynVec ADT. Notice `v->len` would NOT compile here!
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic \
//          dynvec.c 02-dynvec-demo.c

#include <assert.h>
#include <stdio.h>
#include "dynvec.h"

int main(void) {
  DynVec *v = dynvec_create();
  assert(v != NULL);
  assert(dynvec_len(v) == 0);
  assert(dynvec_cap(v) == 4);

  // Push 20 values, triggering automatic capacity doublings: 4 -> 8 -> 16 -> 32
  for (int i = 0; i < 20; ++i) {
    dynvec_push(v, i * 10);
  }
  assert(dynvec_len(v) == 20);
  assert(dynvec_cap(v) == 32);
  assert(dynvec_get(v, 0) == 0);
  assert(dynvec_get(v, 19) == 190);

  dynvec_set(v, 5, 999);
  assert(dynvec_get(v, 5) == 999);

  assert(dynvec_pop(v) == 190);
  assert(dynvec_len(v) == 19);

  int final_len = dynvec_len(v);
  int final_cap = dynvec_cap(v);

  dynvec_destroy(v);
  v = NULL;

  printf("02-dynvec-demo.c: all assertions passed!\n");
  printf("DynVec grew len=%d, cap=%d and destroyed cleanly.\n",
         final_len, final_cap);
  return 0;
}
