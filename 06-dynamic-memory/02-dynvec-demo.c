// 06-dynamic-memory/02-dynvec-demo.c
// Client using opaque DynVec ADT. Notice `v->len` would NOT compile here!
// Compile: clang -std=c99 -Wall -Wextra -Werror -pedantic
//          dynvec.c 02-dynvec-demo.c

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "dynvec.h"

static int **demo_grid_create(int rows, int cols);
static void demo_grid_destroy(int **grid, int rows);

// demo_grid_create(rows, cols) returns a zeroed rows x cols heap grid
// (spine of row pointers). If any row calloc fails, frees every earlier
// row and the spine before returning NULL (partial-failure rollback!).
// requires: rows >= 1, cols >= 1
// effects: allocates heap memory; caller must call demo_grid_destroy()
// time: O(rows * cols)
static int **demo_grid_create(int rows, int cols) {
  assert(rows >= 1 && cols >= 1);
  int **grid = malloc((size_t)rows * sizeof(*grid));
  if (grid == NULL) {
    return NULL;
  }
  for (int r = 0; r < rows; ++r) {
    grid[r] = calloc((size_t)cols, sizeof(*(grid[r])));
    if (grid[r] == NULL) {
      demo_grid_destroy(grid, r); // free ONLY rows [0..r-1] so far!
      return NULL;
    }
  }
  return grid;
}

// demo_grid_destroy(grid, rows) frees rows 0..rows-1, then the spine.
// requires: rows >= 0
// effects: frees grid and every row array it owns
// time: O(rows)
static void demo_grid_destroy(int **grid, int rows) {
  if (grid == NULL) {
    return;
  }
  for (int r = 0; r < rows; ++r) {
    free(grid[r]);
  }
  free(grid);
}

int main(void) {
  DynVec *v = dynvec_create();
  assert(v != NULL);
  assert(dynvec_len(v) == 0);
  assert(dynvec_cap(v) == 4);

  // Push 20 values, triggering capacity doublings: 4 -> 8 -> 16 -> 32
  for (int i = 0; i < 20; ++i) {
    assert(dynvec_push(v, i * 10));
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

  // 2D heap grid: zeroed 3x4 grid, write, read, destroy inside-out
  int **grid = demo_grid_create(3, 4);
  assert(grid != NULL);
  assert(grid[0][0] == 0 && grid[2][3] == 0);
  grid[1][2] = 99;
  assert(grid[1][2] == 99);
  demo_grid_destroy(grid, 3);

  printf("02-dynvec-demo.c: all assertions passed!\n");
  printf("DynVec grew len=%d, cap=%d and destroyed cleanly.\n",
         final_len, final_cap);
  return 0;
}
