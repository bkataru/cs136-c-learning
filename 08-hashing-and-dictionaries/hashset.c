// 08-hashing-and-dictionaries/hashset.c
// Implementation of the opaque string HashSet using separate chaining.

#include "hashset.h"
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_BUCKETS 8

struct hnode {
  char *key;
  struct hnode *next;
};

struct hashset {
  struct hnode **buckets;
  int num_buckets;
  int size;
};

// djb2 hash over unsigned long: unsigned wraparound is well-defined mod 2^w
// in C99 (unlike signed int overflow, which is Undefined Behavior!).
static unsigned long hash_str(const char *s) {
  unsigned long h = 5381UL;
  for (size_t i = 0; s[i] != '\0'; ++i) {
    h = ((h << 5) + h) + (unsigned char)s[i]; // h * 33 + ch
  }
  return h;
}

static char *dup_str(const char *s) {
  size_t len = strlen(s);
  char *copy = malloc(len + 1);
  assert(copy != NULL);
  for (size_t i = 0; i <= len; ++i) {
    copy[i] = s[i];
  }
  return copy;
}

HashSet *hashset_create(void) {
  HashSet *hs = malloc(sizeof(*hs));
  if (hs == NULL) {
    return NULL;
  }
  hs->buckets = calloc(INITIAL_BUCKETS, sizeof(*(hs->buckets)));
  if (hs->buckets == NULL) {
    free(hs);
    return NULL;
  }
  hs->num_buckets = INITIAL_BUCKETS;
  hs->size = 0;
  return hs;
}

void hashset_destroy(HashSet *hs) {
  if (hs == NULL) {
    return;
  }
  for (int b = 0; b < hs->num_buckets; ++b) {
    struct hnode *cur = hs->buckets[b];
    while (cur != NULL) {
      struct hnode *next = cur->next;
      free(cur->key);
      free(cur);
      cur = next;
    }
  }
  free(hs->buckets);
  free(hs);
}

static void rehash_double(HashSet *hs) {
  int new_cap = hs->num_buckets * 2;
  struct hnode **new_buckets = calloc((size_t)new_cap, sizeof(*new_buckets));
  assert(new_buckets != NULL);
  for (int b = 0; b < hs->num_buckets; ++b) {
    struct hnode *cur = hs->buckets[b];
    while (cur != NULL) {
      struct hnode *next = cur->next;
      int idx = (int)(hash_str(cur->key) % (unsigned long)new_cap);
      cur->next = new_buckets[idx];
      new_buckets[idx] = cur; // move existing node directly, zero key copies!
      cur = next;
    }
  }
  free(hs->buckets);
  hs->buckets = new_buckets;
  hs->num_buckets = new_cap;
}

bool hashset_contains(const HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  for (const struct hnode *cur = hs->buckets[idx];
       cur != NULL; cur = cur->next) {
    if (strcmp(cur->key, key) == 0) {
      return true;
    }
  }
  return false;
}

bool hashset_insert(HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  if (hashset_contains(hs, key)) {
    return false;
  }
  // Rehash when load factor (size + 1) / num_buckets > 0.75 (3/4)
  if ((hs->size + 1) * 4 > hs->num_buckets * 3) {
    rehash_double(hs);
  }
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  struct hnode *node = malloc(sizeof(*node));
  assert(node != NULL);
  node->key = dup_str(key);
  node->next = hs->buckets[idx];
  hs->buckets[idx] = node;
  ++hs->size;
  return true;
}

bool hashset_remove(HashSet *hs, const char *key) {
  assert(hs != NULL && key != NULL);
  int idx = (int)(hash_str(key) % (unsigned long)hs->num_buckets);
  struct hnode **pp = &hs->buckets[idx];
  while (*pp != NULL) {
    if (strcmp((*pp)->key, key) == 0) {
      struct hnode *victim = *pp;
      *pp = victim->next;
      free(victim->key);
      free(victim);
      --hs->size;
      return true;
    }
    pp = &((*pp)->next);
  }
  return false;
}

int hashset_size(const HashSet *hs) {
  assert(hs != NULL);
  return hs->size;
}

int hashset_buckets(const HashSet *hs) {
  assert(hs != NULL);
  return hs->num_buckets;
}
