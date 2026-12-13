#!/bin/sh
set -eu
solver=./build/sat-solver
test "$("$solver" instances/forced.cnf --algorithm dpll)" = 's SATISFIABLE
v -1 2 0'
test "$("$solver" --timeout-ms 60000 instances/conflict.cnf)" = 's UNSATISFIABLE'
test "$("$solver" instances/empty-formula.cnf)" = 's SATISFIABLE
v 0'
for name in forced conflict; do
    test "$("$solver" --timeout-ms 0 "instances/$name.cnf")" = 's UNKNOWN'
done
bad=$(mktemp)
trap 'rm -f "$bad"' EXIT
echo 'p cnf 1 1' > "$bad"
expect_error() {
    status=0
    output=$("$solver" "$@" 2>/dev/null) || status=$?
    test "$status" -eq 2 && test -z "$output"
}
expect_error "$bad" --timeout-ms 0
expect_error instances/forced.cnf --algorithm unsupported
expect_error instances/forced.cnf --timeout-ms -1
expect_error instances/forced.cnf --timeout-ms
expect_error instances/forced.cnf --timeout-ms 999999999999999999
echo 'CLI status checks passed'
