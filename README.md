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

Use `--expr` for a propositional formula with uppercase `NOT`, `AND` and `OR` (highest precedence first). Parentheses override precedence.

```sh
./build/sat-solver --expr '(p OR q) AND NOT p'
# s SATISFIABLE
# v p=false q=true
```

The Tseitin encoder introduces one auxiliary variable per operator and asserts the root. A truth assignment to the named variables satisfies the expression exactly when it extends to a model of the generated CNF. Expression mode prints the named variables of that model.

## Generate DIMACS instances

With Python 3.7 or later, generate a pigeonhole instance or an undirected graph coloring instance:

```sh
python3 instances/generate.py pigeonhole 3 2 > pigeons.cnf
python3 instances/generate.py coloring 3 3 1,2 2,3 3,1 > triangle.cnf
./build/sat-solver triangle.cnf
```

The first example asks whether three pigeons fit into two distinct holes (UNSAT). The second asks whether the triangle has a proper three-coloring (SAT). Supply the vertex count, color count and edges as one-based endpoint pairs. Isolated vertices are included in the vertex count. In either encoding, positive variable `(u - 1) * k + c` selects hole or color `c` for pigeon or vertex `u`, with `k` choices per item.

## Algorithm

DPLL uses [two watched literals](docs/watched-literals.md) to propagate assignments. When a literal becomes false, the solver revisits clauses watching that literal. It moves the watch when possible, enqueues a forced assignment when only one literal remains, and backtracks if a clause becomes false.

Decisions and implications share a single assignment trail. After a conflict, the solver removes assignments made since the last decision boundary and tries the other truth value. Watch positions remain valid across backtracking.

## Testing

Run `make test` from the repository root. The suite covers DIMACS parsing, clause evaluation, propagation, backtracking and command-line results.

The differential suite compares DPLL with brute force on 2,018 bounded formulas and validates both assignments for every satisfiable input. It includes 500 three-literal CNFs with distinct variables in each clause to exercise propagation after branching. The [differential testing report](docs/differential-testing.md) describes the original 1,518-case corpus.

## License

[MIT](LICENSE)
