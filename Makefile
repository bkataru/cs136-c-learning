CC = clang
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined
BUILD_DIR = build

ifeq ($(OS),Windows_NT)
  LM :=
  EXE := .exe
else
  LM := -lm
  EXE :=
endif

C_TARGETS = \
	$(BUILD_DIR)/u01_01$(EXE) \
	$(BUILD_DIR)/u01_02$(EXE) \
	$(BUILD_DIR)/u01_sol$(EXE) \
	$(BUILD_DIR)/u02_01$(EXE) \
	$(BUILD_DIR)/u02_02$(EXE) \
	$(BUILD_DIR)/u02_sol$(EXE) \
	$(BUILD_DIR)/u03_01$(EXE) \
	$(BUILD_DIR)/u03_02$(EXE) \
	$(BUILD_DIR)/u03_sol$(EXE) \
	$(BUILD_DIR)/u04_01$(EXE) \
	$(BUILD_DIR)/u04_02$(EXE) \
	$(BUILD_DIR)/u04_sol$(EXE) \
	$(BUILD_DIR)/u05_01$(EXE) \
	$(BUILD_DIR)/u05_02$(EXE) \
	$(BUILD_DIR)/u05_sol$(EXE) \
	$(BUILD_DIR)/u06_01$(EXE) \
	$(BUILD_DIR)/u06_02$(EXE) \
	$(BUILD_DIR)/u06_sol$(EXE) \
	$(BUILD_DIR)/u07_01$(EXE) \
	$(BUILD_DIR)/u07_02$(EXE) \
	$(BUILD_DIR)/u07_sol$(EXE) \
	$(BUILD_DIR)/u08_01$(EXE) \
	$(BUILD_DIR)/u08_sol$(EXE) \
	$(BUILD_DIR)/u09_02$(EXE) \
	$(BUILD_DIR)/u09_sol$(EXE) \
	$(BUILD_DIR)/u10_02$(EXE) \
	$(BUILD_DIR)/u10_sol$(EXE)

.PHONY: all test test-c test-racket style clean

all: $(C_TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/u01_01$(EXE): 01-c-foundations/01-racket-to-c.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u01_02$(EXE): 01-c-foundations/02-io-loops-and-recursion.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u01_sol$(EXE): 01-c-foundations/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ $(LM) -o $@

$(BUILD_DIR)/u02_01$(EXE): 02-memory-and-pointers/01-stack-and-pointers.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u02_02$(EXE): 02-memory-and-pointers/02-const-null-and-ub.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u02_sol$(EXE): 02-memory-and-pointers/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u03_01$(EXE): 03-arrays-and-strings/01-arrays-and-pointer-math.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u03_02$(EXE): 03-arrays-and-strings/02-c-strings.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u03_sol$(EXE): 03-arrays-and-strings/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u04_01$(EXE): 04-efficiency-and-sorting/01-big-o-and-search.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u04_02$(EXE): 04-efficiency-and-sorting/02-sorting-algorithms.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u04_sol$(EXE): 04-efficiency-and-sorting/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u05_01$(EXE): 05-structs-and-modular-adts/01-structs-and-typedef.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ $(LM) -o $@

$(BUILD_DIR)/u05_02$(EXE): 05-structs-and-modular-adts/stack.c 05-structs-and-modular-adts/02-adt-demo.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u05_sol$(EXE): 05-structs-and-modular-adts/rat.c 05-structs-and-modular-adts/cqueue.c 05-structs-and-modular-adts/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u06_01$(EXE): 06-dynamic-memory/01-heap-malloc-and-free.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u06_02$(EXE): 06-dynamic-memory/dynvec.c 06-dynamic-memory/02-dynvec-demo.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u06_sol$(EXE): 06-dynamic-memory/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u07_01$(EXE): 07-linked-structures/01-singly-linked-lists.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u07_02$(EXE): 07-linked-structures/lqueue.c 07-linked-structures/bst.c 07-linked-structures/02-structures-demo.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u07_sol$(EXE): 07-linked-structures/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u08_01$(EXE): 08-hashing-and-dictionaries/hashset.c 08-hashing-and-dictionaries/01-hash-tables.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u08_sol$(EXE): 08-hashing-and-dictionaries/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u09_02$(EXE): 09-cs136l-tooling/02-debug-and-args.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u09_sol$(EXE): 09-cs136l-tooling/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u10_02$(EXE): 10-history-and-paradigms/02-paradigm-demo.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/u10_sol$(EXE): 10-history-and-paradigms/solutions.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

test-c: $(C_TARGETS)
	@for t in $(C_TARGETS); do echo "=== RUN $$t ==="; ./$$t || exit 1; done

test-racket:
	racket 00-mutation-bridge/01-mutation-and-state.rkt
	racket 00-mutation-bridge/02-mutable-structs-and-vectors.rkt
	racket 00-mutation-bridge/solutions.rkt

style:
	@awk 'length > 80 { print FILENAME ":" FNR ":" length; err=1 } END { exit err }' [01][0-9]-*/*.c [01][0-9]-*/*.h && echo "All .c/.h lines <= 80 chars"

test: style test-c test-racket
	@echo "ALL CS136 TESTS AND STYLE CHECKS PASSED."

clean:
	rm -rf $(BUILD_DIR)
