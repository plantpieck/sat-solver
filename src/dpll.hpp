#pragma once

#include "assignment.hpp"
#include "clause_evaluator.hpp"
#include "watch_index.hpp"

namespace sat {
namespace detail {

class WatchedSearch {
public:
    WatchedSearch(const Formula& formula, Deadline deadline)
        : formula_(formula), deadline_(deadline), watches_(formula),
          assignment_(formula.variable_count()) {}

    bool initialize() { return apply(watches_.initial_events()); }

    bool search() {
        check_deadline(deadline_);
        while (head_ < trail_.size()) {
            const int literal = trail_[head_++];
            if (!apply(watches_.on_false(Literal(-literal), assignment_, deadline_)))
                return false;
        }

        for (const Clause& clause : formula_.clauses()) {
            check_deadline(deadline_);
            if (evaluate_clause(clause, assignment_).status == ClauseStatus::satisfied)
                continue;
            for (Literal lit : clause) {
                const int variable = lit.variable();
                if (assignment_.value(variable).has_value()) continue;
                // At a fixed point all assignments below this boundary were processed.
                const auto boundary = trail_.size();
                for (int decision : {variable, -variable}) {
                    enqueue(Literal(decision));
                    if (search()) return true;
                    while (trail_.size() > boundary) {
                        assignment_.unassign(Literal(trail_.back()).variable());
                        trail_.pop_back();
                    }
                    head_ = boundary;
                }
                return false;
            }
            return false;
        }
        return true;
    }

    Assignment model() const {
        Assignment result(formula_.variable_count());
        for (int i = 0; i < formula_.variable_count(); ++i)
            result[i] = assignment_.value(i + 1).value_or(false);
        if (!validates_model(formula_, result))
            throw std::logic_error("DPLL produced an invalid witness");
        return result;
    }

private:
    bool enqueue(Literal lit) {
        const auto value = assignment_.value(lit.variable());
        if (value) return *value == lit.positive();
        assignment_.assign(lit.variable(), lit.positive());
        trail_.push_back(lit.positive() ? lit.variable() : -lit.variable());
        return true;
    }

    bool apply(const WatchEvents& events) {
        if (events.conflict) return false;
        for (const UnitReason& unit : events.units) {
            check_deadline(deadline_);
            if (!enqueue(unit.literal)) return false;
        }
        return true;
    }

    const Formula& formula_;
    Deadline deadline_;
    WatchIndex watches_;
    PartialAssignment assignment_;
    std::vector<int> trail_;
    std::size_t head_ = 0;
};

} // namespace detail

inline std::optional<Assignment> solve_dpll(const Formula& formula, Deadline deadline = std::nullopt) {
    check_deadline(deadline);
    detail::WatchedSearch search(formula, deadline);
    std::optional<Assignment> result;
    if (search.initialize() && search.search()) result = search.model();
    check_deadline(deadline);
    return result;
}

} // namespace sat
