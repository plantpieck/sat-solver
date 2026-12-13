# Two-watched-literal propagation design

## Baseline and cost

The current propagate_units scans every clause until a pass adds no assignment. For L literal occurrences and k passes, it visits up to kL occurrences. The clause evaluator also builds a temporary hash map to handle repetitions. This makes the reference straightforward to test, but a long implication chain can trigger several scans of unrelated clauses.

The proposed engine revisits the bucket for the literal just made false. A replacement search can still inspect an entire clause, and a popular literal can have a large bucket. The design adds watch positions, bucket storage and a pending-assignment queue. Compare the engines on the same inputs before drawing runtime conclusions.

## Data layout and initialization

Keep the original Formula immutable for witness validation and conflict reporting. Build an ordered propagation copy per active clause, removing duplicate signed literals and dropping tautologies. Retain the original zero-based clause index. An empty clause signals conflict immediately. Queue unit clauses separately and reject inconsistent assignments. For each longer clause watch positions 0 and 1 initially.

Store two positions per long clause. A bucket contains (clause index, watch slot) pairs, so a moved entry identifies its own slot. Allocate two buckets per variable and index a signed literal by twice its zero-based variable index plus one for negative polarity, using size_t arithmetic. A watch at position p has exactly one entry in the bucket for clause[p]. The two positions are distinct.

## Processing an assignment

Queue the literals made true by starting decisions and root units. Consume entries in order using a head index. When literal t is made true, inspect the bucket for its opposite. For each entry:

1. If its other watch is true, keep the entry.
2. Otherwise search the remaining positions for a true or unassigned literal. On success move the watch and append its entry to the new bucket. Remove the old entry by swapping with the last element and popping. Recheck the same index to process the swapped entry.
3. Without a replacement, a false other watch identifies a conflicting original clause. An unassigned other watch is forced. Assign and queue it once; keep the two current watches.

When the queue drains, each active non-unit clause is satisfied or has two unassigned watches. Check the existing deadline during propagation and long replacement searches. Return the existing PropagationResult shape to callers.

## Branches and test protocol

Build the index once per solve. Enter a decision branch only at a propagation fixed point. With chronological backtracking, watch moves can persist: undoing assignments only relaxes literal values, and all lower-level pending events were already consumed. Restore the parent assignment and queue head/tail before seeding the sibling decision; discard unfinished child events even after conflict. Keep this mutable index local to one search.

The fixtures in tests/watch_fixtures.hpp specify full closures or conflicts. Run make test to verify them against scan propagation today. For the watched implementation, also assert these internal transitions:

- In “move first watch”, assigning -1 moves slot 0 from +1 to +3 while slot 1 stays on +2.
- In “shared bucket move twice and force”, processing -1 must move two entries and force +6 from the binary clause. No swapped entry may be skipped.
- Run “sibling A” and “sibling B” in sequence on the same index, restoring the empty parent between them. The +3 inference from A must disappear before B. Assert bucket membership and distinct watched positions after each move.

Compare complete closures on conflict-free runs. On a conflict, verify the returned original clause is false under the returned assignment; multiple conflict clauses or implication orders can be valid. Day 10 implements initialization and movement; Day 11 connects propagation to DPLL.
