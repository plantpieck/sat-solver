# Day 7: DPLL cross-check against exhaustive search

| Input family | Cases | SAT | UNSAT | Verdict mismatches |
| --- | ---: | ---: | ---: | ---: |
| Named edge cases | 6 | 4 | 2 | 0 |
| Subsets of nine clauses over two variables | 512 | 95 | 417 | 0 |
| Seeded random CNFs | 1,000 | 349 | 651 | 0 |
| Total | 1,518 | 448 | 1,070 | 0 |

For each input, the test compares DPLL with the brute-force solver. For each SAT verdict, it evaluates both full assignments against the original clauses. All 896 returned assignments passed. Different satisfying assignments are allowed.

The six named cases also have hand-set expected verdicts. They exercise empty formulas and clauses, duplicates, unused variables, a tautology, contradictory units and backtracking. The exhaustive group enumerates every subset of the empty clause, the four signed units and the four binary clauses containing both variables. The random group uses std::mt19937 with seed 20261213, 1–8 variables, 0–32 clauses and 1–4 literals per clause, sampled with replacement. These results cover the tested input families.

## Reproduce

Tested with GCC 14.2.0 in C++17 mode. From the repository root:

```sh
make clean
make test
```

To rerun only the comparison, use `make build/differential_test && ./build/differential_test`. A failure prints the case identifier and DIMACS input to standard error. Random cases include the seed and zero-based case number.
