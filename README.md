# SAT Solver from Scratch

A C++17 project for deciding whether a Boolean formula in conjunctive normal form (CNF) admits a satisfying assignment.

## Day 1

The repository contains the literal, clause and formula representation, its invariant checks, and hand-solved DIMACS examples. See [the specification](docs/spec.md) for the input contract and worked solutions.

## Day 2

Include `dimacs.hpp` and call `sat::parse_dimacs(input)` with a C++ input stream to obtain a `sat::Formula`. The parser accepts whole-line comments, empty clauses and clauses spanning lines. Counts and literals must fit a signed int. Malformed input raises `sat::DimacsError` with a line number. The parser tests read all five worked instances.

## Build and test

Install GNU Make and a C++17 compiler. The model uses only the standard library. From the repository root, run:

```sh
make test
```

A successful run prints `Model checks passed` and `DIMACS parser checks passed`. Use `make clean` to remove build products.

## Planned solver

The next milestones are a brute-force reference solver and DPLL with unit propagation. The solver CLI, model validation and benchmarks are planned for later milestones.
