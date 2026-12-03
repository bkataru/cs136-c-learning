// 08-hashing-and-dictionaries/01-hash-tables.c
// Client exercising HashSet ADT (separate chaining + rehashing).
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic \
//          hashset.c 01-hash-tables.c

#include <assert.h>
#include <stdio.h>
#include "hashset.h"

int main(void) {
  HashSet *hs = hashset_create();
  assert(hs != NULL && hashset_size(hs) == 0 && hashset_buckets(hs) == 8);

  // 1. Insert 10 keys (load factor > 0.75 at 7th key -> triggers rehash 8->16)
  const char *words[] = {
    "apple", "banana", "cherry", "date", "elderberry",
    "fig", "grape", "honeydew", "kiwi", "lemon"
  };
  for (int i = 0; i < 10; ++i) {
    assert(hashset_insert(hs, words[i]));
  }
  assert(hashset_size(hs) == 10);
  assert(hashset_buckets(hs) == 16);

  // 2. Duplicate insert returns false and keeps size unchanged
  assert(!hashset_insert(hs, "cherry"));
  assert(hashset_size(hs) == 10);

  // 3. Key lookup checks contents, NOT string pointer addresses!
  char stack_copy[] = "grape";
  assert(hashset_contains(hs, stack_copy));
  assert(!hashset_contains(hs, "mango"));

  // 4. Removal frees the node and its key copy
  assert(hashset_remove(hs, "date"));
  assert(!hashset_contains(hs, "date"));
  assert(!hashset_remove(hs, "date"));
  assert(hashset_size(hs) == 9);

  // Re-inserting removed key works cleanly
  assert(hashset_insert(hs, "date"));
  assert(hashset_contains(hs, "date"));

  int final_sz = hashset_size(hs);
  int final_bk = hashset_buckets(hs);
  hashset_destroy(hs);

  printf("01-hash-tables.c: all assertions passed!\n");
  printf("HashSet final size=%d, buckets=%d, freed cleanly.\n",
         final_sz, final_bk);
  return 0;
}
