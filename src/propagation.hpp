#pragma once

#include "clause_evaluator.hpp"
#include "deadline.hpp"

namespace sat {

struct PropagationResult {
    PartialAssignment assignment;
    // Zero-based index of the first falsified clause, if encountered.
    std::optional<std::size_t> conflict_clause;
};

// Work on the current branch's copy so a caller can reuse its starting decisions.
inline PropagationResult propagate_units(const Formula& formula, PartialAssignment assignment,
                                         Deadline deadline = std::nullopt) {
    if (formula.variable_count() != assignment.variable_count())
        throw std::invalid_argument("formula and assignment variable counts differ");

    bool changed;
    do {
        changed = false;
        for (std::size_t i = 0; i < formula.clauses().size(); ++i) {
            check_deadline(deadline);
            const auto evaluation = evaluate_clause(formula.clauses()[i], assignment);
            if (evaluation.status == ClauseStatus::conflict)
                return {std::move(assignment), i};
            if (evaluation.status == ClauseStatus::unit) {
                const auto literal = *evaluation.unit_literal;
                assignment.assign(literal.variable(), literal.positive());
                changed = true;
            }
        }
    } while (changed);

    return {std::move(assignment), std::nullopt};
}

} // namespace sat
