// scripts/leak_guard.c
// Linker-wrapped allocation counter (--wrap=malloc,calloc,realloc,free) for
// verifying zero heap leaks on Linux/WSL without modifying unit source files.

#include <stdio.h>
#include <stdlib.h>

void *__real_malloc(size_t size);
void *__real_calloc(size_t nmemb, size_t size);
void *__real_realloc(void *ptr, size_t size);
void __real_free(void *ptr);

static long g_live_allocs = 0;

void *__wrap_malloc(size_t size) {
  void *p = __real_malloc(size);
  if (p != NULL) {
    ++g_live_allocs;
  }
  return p;
}

void *__wrap_calloc(size_t nmemb, size_t size) {
  void *p = __real_calloc(nmemb, size);
  if (p != NULL) {
    ++g_live_allocs;
  }
  return p;
}

void *__wrap_realloc(void *ptr, size_t size) {
  if (size == 0 && ptr != NULL) {
    --g_live_allocs;
    return __real_realloc(ptr, size);
  }
  void *q = __real_realloc(ptr, size);
  if (ptr == NULL && q != NULL) {
    ++g_live_allocs;
  }
  return q;
}

void __wrap_free(void *ptr) {
  if (ptr != NULL) {
    --g_live_allocs;
  }
  __real_free(ptr);
}

__attribute__((destructor)) static void leak_guard_report(void) {
  if (g_live_allocs != 0) {
    fprintf(stderr, "LEAK_GUARD FAIL: %ld active heap allocation(s)\n",
            g_live_allocs);
    _Exit(99);
  }
}
