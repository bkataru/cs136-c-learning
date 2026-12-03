// 08-hashing-and-dictionaries/hashset.h
// Interface for an opaque dynamic HashSet of strings (separate chaining +
// automatic rehashing when load factor exceeds 0.75).

#ifndef HASHSET_H
#define HASHSET_H

#include <stdbool.h>

typedef struct hashset HashSet;

// hashset_create() allocates an empty string hash set on the heap.
// effects: allocates heap memory; caller must call hashset_destroy()
HashSet *hashset_create(void);

// hashset_destroy(hs) frees all nodes, copied keys, buckets, and hs itself.
void hashset_destroy(HashSet *hs);

// hashset_contains(hs, key) returns true iff key is present in hs.
// requires: hs != NULL, key != NULL
// time: O(1) expected, O(n) worst-case
bool hashset_contains(const HashSet *hs, const char *key);

// hashset_insert(hs, key) inserts a heap copy of key if absent.
// Returns true if inserted, false if key was already present.
// requires: hs != NULL, key != NULL
// effects: mutates hs (may rehash)
// time: O(1) amortized expected
bool hashset_insert(HashSet *hs, const char *key);

// hashset_remove(hs, key) deletes key if present and frees its memory.
// Returns true if removed, false if key was absent.
// requires: hs != NULL, key != NULL
// effects: mutates hs
// time: O(1) expected
bool hashset_remove(HashSet *hs, const char *key);

// hashset_size(hs) returns the number of unique keys currently stored.
// requires: hs != NULL
int hashset_size(const HashSet *hs);

// hashset_buckets(hs) returns current bucket array length (to inspect rehash).
// requires: hs != NULL
int hashset_buckets(const HashSet *hs);

#endif
