// 06-dynamic-memory/dynvec.h
// Interface for a TRUE OPAQUE resizable integer vector ADT (DynVec).
// Clients see ONLY `struct dynvec;` (incomplete type) and CANNOT touch fields!

#ifndef DYNVEC_H
#define DYNVEC_H

#include <stdbool.h>

typedef struct dynvec DynVec;

// dynvec_create() allocates an empty resizable vector on the heap.
// effects: allocates heap memory; caller must call dynvec_destroy()
// time: O(1)
DynVec *dynvec_create(void);

// dynvec_destroy(v) frees all memory owned by v (no-op if v == NULL).
// effects: frees v and invalidates pointer v
// time: O(1)
void dynvec_destroy(DynVec *v);

// dynvec_len(v) returns the number of stored elements.
// requires: v != NULL
// time: O(1)
int dynvec_len(const DynVec *v);

// dynvec_cap(v) returns the current allocated capacity in elements.
// requires: v != NULL
// time: O(1)
int dynvec_cap(const DynVec *v);

// dynvec_get(v, idx) returns the element at index idx.
// requires: v != NULL, 0 <= idx < dynvec_len(v)
// time: O(1)
int dynvec_get(const DynVec *v, int idx);

// dynvec_set(v, idx, val) overwrites element at idx with val.
// requires: v != NULL, 0 <= idx < dynvec_len(v)
// effects: mutates *v
// time: O(1)
void dynvec_set(DynVec *v, int idx, int val);

// dynvec_push(v, val) appends val at the end, doubling capacity if full.
// Returns true on success. Returns false cleanly (leaving v valid and
// unchanged) when doubling would overflow int capacity or realloc fails!
// requires: v != NULL
// effects: on success mutates *v (may reallocate internal buffer);
//          on failure v is left completely untouched
// time: O(1) amortized, O(n) worst-case when resizing
bool dynvec_push(DynVec *v, int val);

// dynvec_pop(v) removes and returns the last element.
// requires: v != NULL, dynvec_len(v) > 0
// effects: mutates *v
// time: O(1)
int dynvec_pop(DynVec *v);

#endif
