#include "propagation.hpp"
#include <iostream>

using namespace sat;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    const Literal x(1), nx(-1), y(2), ny(-2), z(3), nz(-3);
    // Reverse implication order forces multiple passes.
    const Formula chain(4, {{ny, nz}, {nx, y}, {x, x}});
    const PartialAssignment start(4);
    const auto fixed = propagate_units(chain, start);
    check(!fixed.conflict_clause && fixed.assignment.value(1) == true &&
          fixed.assignment.value(2) == true && fixed.assignment.value(3) == false &&
          !fixed.assignment.value(4).has_value(), "incomplete chain or spurious decision");
    check(!start.value(1).has_value(), "input assignment modified");
    const auto again = propagate_units(chain, fixed.assignment);
    check(!again.conflict_clause, "conflict on second call");
    for (int i = 1; i <= 4; ++i)
        check(again.assignment.value(i) == fixed.assignment.value(i), "unstable fixed point");

    const auto contradiction = propagate_units(Formula(1, {{x}, {nx}}), PartialAssignment(1));
    check(contradiction.conflict_clause == 1, "contradictory units");
    PartialAssignment decision(3);
    decision.assign(3, true);
    const Formula branching(3, {{ny, nz}, {nx, y}, {x}});
    const auto conflict = propagate_units(branching, decision);
    check(conflict.conflict_clause.has_value(), "missed derived conflict");
    check(evaluate_clause(branching.clauses().at(*conflict.conflict_clause), conflict.assignment).status
          == ClauseStatus::conflict, "invalid conflict evidence");
    check(decision.value(3) == true && !decision.value(1), "changed starting decision");

    check(propagate_units(Formula(0, {{}}), PartialAssignment(0)).conflict_clause == 0,
          "empty clause");
    check(!propagate_units(Formula(0, {}), PartialAssignment(0)).conflict_clause,
          "empty formula");
    const Formula no_units(2, {{x, y}, {x, ny}, {nx, y}, {nx, ny}, {x, nx}});
    const auto open = propagate_units(no_units, PartialAssignment(2));
    check(!open.conflict_clause && !open.assignment.value(1) && !open.assignment.value(2),
          "propagation guessed a value or claimed a search verdict");
    try { propagate_units(chain, PartialAssignment(2)); }
    catch (const std::invalid_argument&) {
        std::cout << "Unit propagation checks passed\n";
        return 0;
    }
    throw std::runtime_error("accepted incompatible assignment");
}
