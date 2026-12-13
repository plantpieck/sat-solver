# SAT Solver from Scratch

A C++17 implementation of the Davis–Putnam–Logemann–Loveland (DPLL) algorithm for Boolean satisfiability. The solver reads a formula in DIMACS CNF format and determines whether all its clauses can be satisfied at once. For a satisfiable formula, it returns a complete assignment and checks it against the original clauses.

## Build and run

The solver uses the C++ standard library. Build it with GNU Make and a C++17 compiler, then run one of the included instances.

```sh
make solver
./build/sat-solver instances/forced.cnf
```

The example encodes `(x1 OR x2) AND (NOT x1)`. The second clause forces `x1` to be false, so the first requires `x2` to be true. The solver prints:

```text
s SATISFIABLE
v -1 2 0
```

On the model line, a negative identifier assigns false, a positive identifier assigns true, and zero ends the assignment. An unsatisfiable input produces `s UNSATISFIABLE`. To limit the search to one second, add `--timeout-ms 1000`. The timer starts after parsing, and an expired search returns `s UNKNOWN`. See the [input specification and worked examples](docs/spec.md).

## Algorithm

DPLL repeatedly scans the clauses and propagates unit literals until no more assignments are forced. It then selects the first unassigned variable in an unresolved clause and searches both truth values as needed. A conflict triggers backtracking. Each recursive branch has its own partial assignment.

Repeated scans and branch-local copies keep the implementation straightforward to inspect, but can be expensive on large inputs. A [design note on two-watched literals](docs/watched-literals.md) describes a proposed alternative to full clause scans.

## Testing

Run `make test` from the repository root. The suite covers DIMACS parsing, clause evaluation, propagation, backtracking and command-line results.

DPLL agreed with a separate brute-force solver on all 1,518 bounded test cases, including 1,000 reproducible random formulas. For each of the 448 satisfiable cases, the tests checked both solvers’ assignments against the input. The [differential testing report](docs/differential-testing.md) gives the input ranges, seed and reproduction commands.

## License

[MIT](LICENSE)
