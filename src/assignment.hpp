#pragma once

#include "model.hpp"

namespace sat {

// Position i stores the truth value of DIMACS variable i + 1.
using Assignment = std::vector<bool>;

inline bool validates_model(const Formula& formula, const Assignment& assignment) {
    if (assignment.size() != static_cast<std::size_t>(formula.variable_count())) return false;
    for (const Clause& clause : formula.clauses()) {
        bool satisfied = false;
        for (const Literal& literal : clause) {
            if (assignment[literal.variable() - 1] == literal.positive()) {
                satisfied = true;
                break;
            }
        }
        if (!satisfied) return false;
    }
    return true;
}

} // namespace sat
