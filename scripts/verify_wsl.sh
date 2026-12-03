#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

TMPD="$(mktemp -d)"
cleanup() {
  rm -rf "$TMPD"
  make -C "$ROOT" clean >/dev/null 2>&1 || true
}
trap cleanup EXIT

echo "=== 1. Verifying course inside Linux / POSIX ==="
python3 "$ROOT/scripts/verify_cs136.py"

echo "=== 2. Verifying Makefile POSIX targets (style + test-c + ASan/LSan) ==="
make CC=gcc CFLAGS="-std=c99 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined" style test-c
make clean

echo "=== 3. Verifying Unit 09 CLI args, overflow guard, stderr, and diff ==="
gcc -std=c99 -Wall -Wextra -Werror -pedantic -g 09-cs136l-tooling/02-debug-and-args.c -o "$TMPD/args_app"
"$TMPD/args_app" 10 20 -5 > "$TMPD/actual.out"
printf "sum=25\n" > "$TMPD/expect.out"
diff -u "$TMPD/expect.out" "$TMPD/actual.out"

if "$TMPD/args_app" 10 bad > "$TMPD/bad.out" 2> "$TMPD/bad.err"; then
  echo "ERROR: expected non-zero exit on invalid integer"
  exit 1
fi
[ ! -s "$TMPD/bad.out" ]
grep -q "invalid integer 'bad'" "$TMPD/bad.err"

if "$TMPD/args_app" 99999999999999999999 > "$TMPD/ovf.out" 2> "$TMPD/ovf.err"; then
  echo "ERROR: expected non-zero exit on integer overflow argument"
  exit 1
fi
[ ! -s "$TMPD/ovf.out" ]
grep -q "invalid integer '99999999999999999999'" "$TMPD/ovf.err"

echo "=== 4. Verifying GDB batch breakpoint & backtrace ==="
gdb -batch \
  -ex "break run_sum_args" \
  -ex "run 10 20 -5" \
  -ex "backtrace" \
  -ex "continue" \
  -ex "print argc" \
  -ex "continue" \
  "$TMPD/args_app" > "$TMPD/gdb.out" 2>&1
grep -q "Breakpoint 1, run_sum_args" "$TMPD/gdb.out"
grep -q "sum=25" "$TMPD/gdb.out"

echo "ALL WSL LINUX CHECKS PASSED."
