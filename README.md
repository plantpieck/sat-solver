# SAT Solver from Scratch

A C++17 project for deciding whether a Boolean formula in conjunctive normal form (CNF) admits a satisfying assignment.

## Day 1

The repository contains the literal, clause and formula representation, its invariant checks, and hand-solved DIMACS examples. See [the specification](docs/spec.md) for the input contract and worked solutions.

## Day 2

Include `dimacs.hpp` and call `sat::parse_dimacs(input)` with a C++ input stream to obtain a `sat::Formula`. The parser accepts whole-line comments, empty clauses and clauses spanning lines. Counts and literals must fit a signed int. Malformed input raises `sat::DimacsError` with a line number. The parser tests read all five worked instances.

## Day 3

Include `brute_force.hpp` and pass a parsed formula to `sat::solve_brute_force(formula)`. The oracle enumerates all bit patterns from zero through 2ⁿ − 1 until it finds a satisfying assignment. Each pattern represents one total assignment, so exhausting the search establishes UNSAT. A returned `std::optional<sat::Assignment>` contains a witness for SAT and is disengaged for UNSAT. The empty formula over zero variables returns an engaged, empty witness.

The independent checker `sat::validates_model(formula, assignment)` verifies the assignment length and checks every clause against the supplied Boolean values. Index zero is variable 1. The oracle checks every witness before returning it. The limit of 20 declared variables bounds exponential search work. Larger inputs raise `std::length_error`.

## Day 4

Use `PartialAssignment(n)` to track one-based variables. Each starts unassigned. Assigning the same value again succeeds, a conflicting assignment returns false and preserves the old value, and `unassign` clears one variable. IDs outside 1 through n raise `std::out_of_range`.

Call `evaluate_clause(clause, assignment)` to classify a clause. A satisfied clause holds under every extension of the assignment. A conflicting clause holds under none. A unit clause forces the returned signed literal. An unresolved clause still has multiple distinct ways to satisfy it. Repetitions count once, complementary literals make a tautology, and an empty clause is always conflicting.

## Day 5

Include `propagation.hpp` and call `propagate_units(formula, starting_assignment)` with matching variable counts. The function scans clauses, assigns each forced literal immediately, and repeats until a full pass makes no changes. Each successful inference assigns a previously unset variable, so the scan terminates.

The result holds the extended assignment and an optional zero-based index of a falsified clause. A conflict rules out the starting branch. A conflict-free fixed point may still require search. The caller retains the original assignment for backtracking.

## Day 6

Build and run the recursive DPLL solver on a DIMACS file:

```sh
make solver
./build/sat-solver instances/forced.cnf
```

Expected output:

```text
s SATISFIABLE
v -1 2 0
```

Each recursive call propagates units to a fixed point. On conflict it backtracks. Otherwise it branches on the first unassigned variable in the first unresolved clause, trying true and then false with separate assignments. If every clause is satisfied, remaining variables default to false and the complete witness is checked. Exhausting both branches proves the current branch unsatisfiable. Worst-case search is exponential and recursion depth grows with branching decisions.

The library entry point is `sat::solve_dpll(formula)`. The executable exits with 0 for either verdict and 2 for input or execution errors.

## Day 7

DPLL and brute force agreed on all 1,518 bounded test cases. The [differential testing report](docs/differential-testing.md) records input families, witness checks, results and reproduction commands.

## Day 8

Run the CLI demo from the repository root:

```sh
make solver
./build/sat-solver instances/forced.cnf --algorithm dpll --timeout-ms 1000
./build/sat-solver instances/conflict.cnf
./build/sat-solver instances/forced.cnf --timeout-ms 0
```

The first command after the build prints `s SATISFIABLE` and the model `v -1 2 0`. The second prints `s UNSATISFIABLE`. The third prints `s UNKNOWN`. Only SAT includes a model. All three statuses exit with 0. Invalid DIMACS, unreadable files and option errors exit with 2 and a diagnostic on stderr.

DPLL is the default algorithm. Omitting the timeout runs the search to completion. The timeout accepts whole milliseconds from 0 to 2147483647 on the supported build. Its clock starts after parsing. A zero budget expires immediately. Positive budgets are cooperative: the solver checks a monotonic clock during propagation, recursive search and before returning the final result. An individual clause evaluation or model check may finish after the deadline before control returns. Library callers may supply a deadline to `solve_dpll` and catch `sat::SearchTimeout`.

## Day 9

The [watchlist design](docs/watched-literals.md) describes the two-watch invariant, updates and backtracking. Twelve reusable fixtures are checked against the scan-based propagator.

## Build and test

Install GNU Make and a C++17 compiler. The model uses only the standard library. From the repository root, run:

```sh
make test
```

The suite checks the model, DIMACS parser, brute-force oracle, partial-assignment evaluator, unit propagation and DPLL. Oracle tests cover the five worked instances and compare 512 two-variable formulas against hand-written truth tables. Use `make clean` to remove build products.

## Planned solver

The next milestone implements watch initialization and movement.
