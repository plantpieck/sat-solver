#pragma once

#include "assignment.hpp"
#include <cstdint>
#include <optional>

namespace sat {

// At most 1,048,576 candidates per call.
inline constexpr int brute_force_variable_limit = 20;

namespace detail {
inline bool mask_satisfies_clause(const Clause& clause, std::uint32_t mask) {
    for (const Literal& literal : clause) {
        const auto bit = std::uint32_t{1} << (literal.variable() - 1);
        if (literal.positive() ? (mask & bit) != 0 : (mask & bit) == 0) return true;
    }
    return false;
}
} // namespace detail

inline std::optional<Assignment> solve_brute_force(const Formula& formula) {
    const int n = formula.variable_count();
    if (n > brute_force_variable_limit)
        throw std::length_error("brute-force oracle supports at most 20 variables");
    const auto count = std::uint32_t{1} << n;
    for (std::uint32_t mask = 0; mask < count; ++mask) {
        bool satisfied = true;
        for (const Clause& clause : formula.clauses()) {
            if (!detail::mask_satisfies_clause(clause, mask)) {
                satisfied = false;
                break;
            }
        }
        if (!satisfied) continue;
        Assignment model(n);
        for (int i = 0; i < n; ++i) model[i] = ((mask >> i) & 1u) != 0;
        if (!validates_model(formula, model))
            throw std::logic_error("oracle produced an invalid witness");
        return model;
    }
    return std::nullopt;
}

} // namespace sat
