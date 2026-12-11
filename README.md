# SAT Solver from Scratch

A C++17 project for deciding whether a Boolean formula in conjunctive normal form (CNF) admits a satisfying assignment.

## Day 1

The repository contains the literal, clause and formula representation, its invariant checks, and hand-solved DIMACS examples. See [the specification](docs/spec.md) for the input contract and worked solutions.

## Build and test

Install GNU Make and a C++17 compiler. The model uses only the standard library. From the repository root, run:

```sh
make test
```

A successful run prints `Model checks passed`. Use `make clean` to remove build products.

## Planned solver

The next milestones are a DIMACS parser, a brute-force reference solver and DPLL with unit propagation. The solver CLI, model validation and benchmarks are planned for later milestones.
