#pragma once

#include "assignment.hpp"
#include "propagation.hpp"

namespace sat {
namespace detail {

inline std::optional<Assignment> search_dpll(const Formula& formula, PartialAssignment branch,
                                             Deadline deadline) {
    check_deadline(deadline);
    auto state = propagate_units(formula, std::move(branch), deadline);
    if (state.conflict_clause) return std::nullopt;

    for (const Clause& clause : formula.clauses()) {
        check_deadline(deadline);
        if (evaluate_clause(clause, state.assignment).status != ClauseStatus::unresolved)
            continue;
        for (const Literal& literal : clause) {
            const int variable = literal.variable();
            if (state.assignment.value(variable).has_value()) continue;
            for (bool choice : {true, false}) {
                auto child = state.assignment;
                child.assign(variable, choice);
                auto witness = search_dpll(formula, std::move(child), deadline);
                if (witness) return witness;
            }
            return std::nullopt;
        }
    }

    Assignment model(formula.variable_count());
    for (int i = 0; i < formula.variable_count(); ++i)
        model[i] = state.assignment.value(i + 1).value_or(false);
    if (!validates_model(formula, model))
        throw std::logic_error("DPLL produced an invalid witness");
    return model;
}

} // namespace detail

inline std::optional<Assignment> solve_dpll(const Formula& formula, Deadline deadline = std::nullopt) {
    check_deadline(deadline);
    auto model = detail::search_dpll(formula, PartialAssignment(formula.variable_count()), deadline);
    check_deadline(deadline);
    return model;
}

} // namespace sat
