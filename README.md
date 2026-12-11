# SAT Solver from Scratch

A C++17 project for deciding whether a Boolean formula in conjunctive normal form (CNF) admits a satisfying assignment.

## Day 1

The repository contains the literal, clause and formula representation, its invariant checks, and hand-solved DIMACS examples. See [the specification](docs/spec.md) for the input contract and worked solutions.

## Day 2

Include `dimacs.hpp` and call `sat::parse_dimacs(input)` with a C++ input stream to obtain a `sat::Formula`. The parser accepts whole-line comments, empty clauses and clauses spanning lines. Counts and literals must fit a signed int. Malformed input raises `sat::DimacsError` with a line number. The parser tests read all five worked instances.

## Day 3

Include `brute_force.hpp` and pass a parsed formula to `sat::solve_brute_force(formula)`. The oracle enumerates all bit patterns from zero through 2ⁿ − 1 until it finds a satisfying assignment. Each pattern represents one total assignment, so exhausting the search establishes UNSAT. A returned `std::optional<sat::Assignment>` contains a witness for SAT and is disengaged for UNSAT. The empty formula over zero variables returns an engaged, empty witness.

The independent checker `sat::validates_model(formula, assignment)` verifies the assignment length and checks every clause against the supplied Boolean values. Index zero is variable 1. The oracle checks every witness before returning it. The limit of 20 declared variables bounds exponential search work. Larger inputs raise `std::length_error`.

## Build and test

Install GNU Make and a C++17 compiler. The model uses only the standard library. From the repository root, run:

```sh
make test
```

The suite checks the model, DIMACS parser and brute-force oracle. Oracle tests cover the five worked instances and compare 512 two-variable formulas against hand-written truth tables. Use `make clean` to remove build products.

## Planned solver

The next milestones are partial assignment evaluation, unit propagation and DPLL. The solver CLI and benchmarks follow later.
