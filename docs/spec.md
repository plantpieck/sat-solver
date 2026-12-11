# CNF model and solver contract

Variables have one-based IDs. A literal is a positive ID for a variable or a negative ID for its negation. Its magnitude must fit a positive C++ int. A clause is an ordered sequence interpreted as a disjunction. A formula records the declared variable count and a sequence of clauses interpreted as a conjunction. Construction rejects negative counts and out-of-range variables. The representation retains order, repetitions, complementary literals, empty clauses and unused declared variables.

## DIMACS input (parser milestone)

Skip blank lines and comment lines beginning with c. Require one header `p cnf n m` with nonnegative counts, followed by signed decimal literals. A zero ends the current clause, including an empty one. Clause boundaries depend on zero delimiters, so a clause can span lines. Require exactly m terminated clauses and reject an unfinished clause, malformed tokens and out-of-range IDs. Report input errors separately from solver outcomes.

## Expected solver outcomes

SAT requires an assignment for all declared variables satisfying every clause. UNSAT means no assignment exists. A timeout yields UNKNOWN. The planned CLI invocation is `sat-solver input.cnf --algorithm dpll`.

## Worked examples

| Instance | Result | Hand solution |
| --- | --- | --- |
| [forced.cnf](../instances/forced.cnf) | SAT | The unit clause forces x1=false. The first clause then requires x2=true. Both clauses hold. |
| [conflict.cnf](../instances/conflict.cnf) | UNSAT | The first unit requires x1=true and the second requires x1=false. Neither value satisfies both. |
| [empty-formula.cnf](../instances/empty-formula.cnf) | SAT | The empty assignment satisfies all zero clauses. |
| [empty-clause.cnf](../instances/empty-clause.cnf) | UNSAT | The sole clause has no literal that could be true. |
| [tautology.cnf](../instances/tautology.cnf) | SAT | x1=false and x2=false works via the negative literal. When x1=true the positive literal holds. The duplicate occurrence and unused x2 do not affect truth. |
