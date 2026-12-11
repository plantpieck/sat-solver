#pragma once

#include "partial_assignment.hpp"
#include <unordered_map>

namespace sat {

enum class ClauseStatus { satisfied, conflict, unit, unresolved };

struct ClauseEvaluation {
    ClauseStatus status;
    std::optional<Literal> unit_literal;
};

inline ClauseEvaluation evaluate_clause(const Clause& clause, const PartialAssignment& assignment) {
    std::unordered_map<int, bool> unknown_signs;
    bool satisfied = false;
    for (const Literal& literal : clause) {
        const int variable = literal.variable();
        const auto value = assignment.value(variable);
        if (value.has_value()) {
            if (*value == literal.positive()) satisfied = true;
        } else {
            const auto [it, inserted] = unknown_signs.emplace(variable, literal.positive());
            if (!inserted && it->second != literal.positive()) satisfied = true;
        }
    }
    if (satisfied) return {ClauseStatus::satisfied, std::nullopt};
    if (unknown_signs.empty()) return {ClauseStatus::conflict, std::nullopt};
    if (unknown_signs.size() == 1) {
        const auto [variable, positive] = *unknown_signs.begin();
        return {ClauseStatus::unit, Literal(positive ? variable : -variable)};
    }
    return {ClauseStatus::unresolved, std::nullopt};
}

} // namespace sat
