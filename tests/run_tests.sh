#!/bin/sh
# Runs the analyzer on every sample in tests/ and compares the output with
# the expected result stored in tests/expected/<name>.out.
#
# Usage: tests/run_tests.sh [--update]
#   --update  regenerates the expected outputs instead of comparing them.

BIN=./html_analyzer
DIR=tests
EXPECTED=$DIR/expected

if [ ! -x "$BIN" ]; then
    echo "Binary $BIN not found. Run 'make' first." >&2
    exit 1
fi

mkdir -p "$EXPECTED"
passed=0
failed=0

for input in "$DIR"/*.html; do
    name=$(basename "$input" .html)
    expected="$EXPECTED/$name.out"
    actual=$(mktemp)

    "$BIN" "$input" > "$actual" 2>&1

    if [ "$1" = "--update" ]; then
        cp "$actual" "$expected"
        echo "updated  $name"
    elif [ -f "$expected" ] && cmp -s "$actual" "$expected"; then
        echo "PASS     $name"
        passed=$((passed + 1))
    else
        echo "FAIL     $name"
        [ -f "$expected" ] && diff -u "$expected" "$actual" | head -n 20
        failed=$((failed + 1))
    fi
    rm -f "$actual"
done

# Reading from standard input must give the same result as reading the file.
if [ "$1" != "--update" ]; then
    if "$BIN" < "$DIR/complete.html" 2>&1 | cmp -s - "$EXPECTED/complete.out"; then
        echo "PASS     stdin"
        passed=$((passed + 1))
    else
        echo "FAIL     stdin"
        failed=$((failed + 1))
    fi
    echo
    echo "$passed passed, $failed failed"
fi

[ "$failed" -eq 0 ]
