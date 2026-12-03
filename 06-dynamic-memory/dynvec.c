// 06-dynamic-memory/dynvec.c
// Implementation of the opaque DynVec ADT. Notice struct dynvec is hidden
// completely inside this .c file so no client can inspect or break invariants!

#include "dynvec.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

#define DYNVEC_INIT_CAP 4

struct dynvec {
  int *data;
  int len;
  int cap;
};

DynVec *dynvec_create(void) {
  DynVec *v = malloc(sizeof(*v));
  if (v == NULL) {
    return NULL;
  }
  v->data = malloc(DYNVEC_INIT_CAP * sizeof(*(v->data)));
  if (v->data == NULL) {
    free(v); // avoid leaking v if inner malloc fails!
    return NULL;
  }
  v->len = 0;
  v->cap = DYNVEC_INIT_CAP;
  return v;
}

void dynvec_destroy(DynVec *v) {
  if (v == NULL) {
    return;
  }
  free(v->data); // free inner heap array FIRST, then the outer struct!
  v->data = NULL;
  free(v);
}

int dynvec_len(const DynVec *v) {
  assert(v != NULL);
  return v->len;
}

int dynvec_cap(const DynVec *v) {
  assert(v != NULL);
  return v->cap;
}

int dynvec_get(const DynVec *v, int idx) {
  assert(v != NULL && idx >= 0 && idx < v->len);
  return v->data[idx];
}

void dynvec_set(DynVec *v, int idx, int val) {
  assert(v != NULL && idx >= 0 && idx < v->len);
  v->data[idx] = val;
}

bool dynvec_push(DynVec *v, int val) {
  assert(v != NULL);
  if (v->len == v->cap) {
    if (v->cap > INT_MAX / 2) {
      return false; // doubling would overflow the int capacity
    }
    int new_cap = v->cap * 2;
    // Safe realloc idiom: assign to tmp BEFORE overwriting v->data so if
    // realloc returns NULL we do not lose the only pointer to old data!
    int *tmp = realloc(v->data, (size_t)new_cap * sizeof(*tmp));
    if (tmp == NULL) {
      return false; // v keeps its old buffer, len, and cap: still valid!
    }
    v->data = tmp;
    v->cap = new_cap;
  }
  v->data[v->len] = val;
  ++v->len;
  return true;
}

int dynvec_pop(DynVec *v) {
  assert(v != NULL && v->len > 0);
  --v->len;
  return v->data[v->len];
}
