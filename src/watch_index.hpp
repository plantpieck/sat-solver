#pragma once

#include "partial_assignment.hpp"
#include "deadline.hpp"
#include <array>
#include <unordered_set>

namespace sat {

struct WatchEntry {
    std::size_t clause;
    unsigned slot;
};

struct UnitReason {
    Literal literal;
    std::size_t clause;
};

struct WatchEvents {
    std::vector<UnitReason> units;
    std::optional<std::size_t> conflict;
};

class WatchIndex {
public:
    explicit WatchIndex(const Formula& formula)
        : variables_(formula.variable_count()), buckets_(2 * static_cast<std::size_t>(variables_)),
          clauses_(formula.clauses().size()) {
        for (std::size_t id = 0; id < clauses_.size(); ++id) {
            Clause& literals = clauses_[id].literals;
            std::unordered_set<int> seen;
            bool tautology = false;
            for (Literal lit : formula.clauses()[id]) {
                const int key = lit.positive() ? lit.variable() : -lit.variable();
                if (seen.count(-key)) {
                    tautology = true;
                    break;
                }
                if (seen.insert(key).second) literals.push_back(lit);
            }
            if (tautology) continue;
            if (literals.empty()) {
                if (!initial_.conflict) initial_.conflict = id;
            } else if (literals.size() == 1) {
                initial_.units.push_back({literals.front(), id});
            } else {
                for (unsigned slot : {0u, 1u})
                    buckets_[bucket_id(literals[slot])].push_back({id, slot});
            }
        }
    }

    const WatchEvents& initial_events() const { return initial_; }

    const std::vector<WatchEntry>& watching(Literal lit) const {
        return buckets_.at(bucket_id(lit));
    }

    // Process one false literal; the caller applies the resulting assignments.
    WatchEvents on_false(Literal lit, const PartialAssignment& assignment,
                         Deadline deadline = std::nullopt) {
        if (assignment.variable_count() != variables_ || !is_false(lit, assignment))
            throw std::invalid_argument("expected a falsified literal in a matching assignment");
        check_deadline(deadline);
        WatchEvents result;
        auto& bucket = buckets_.at(bucket_id(lit));
        for (std::size_t i = 0; i < bucket.size();) {
            check_deadline(deadline);
            const auto entry = bucket[i];
            auto& clause = clauses_[entry.clause];
            const unsigned other_slot = 1 - entry.slot;
            const Literal other = clause.literals[clause.positions[other_slot]];
            const auto value = assignment.value(other.variable());
            if (value == other.positive()) {
                ++i;
                continue;
            }
            if (move_watch(clause, entry, assignment, deadline)) {
                bucket[i] = bucket.back();
                bucket.pop_back();
                continue;
            }
            if (value.has_value()) {
                result.conflict = entry.clause;
                break;
            }
            result.units.push_back({other, entry.clause});
            ++i;
        }
        return result;
    }

private:
    struct WatchedClause {
        Clause literals;
        std::array<std::size_t, 2> positions{0, 1};
    };

    static std::size_t bucket_id(Literal lit) {
        return 2 * static_cast<std::size_t>(lit.variable() - 1) + !lit.positive();
    }

    static bool is_false(Literal lit, const PartialAssignment& assignment) {
        return assignment.value(lit.variable()) == !lit.positive();
    }

    bool move_watch(WatchedClause& clause, WatchEntry entry,
                    const PartialAssignment& assignment, Deadline deadline) {
        for (std::size_t p = 0; p < clause.literals.size(); ++p) {
            check_deadline(deadline);
            if (p == clause.positions[0] || p == clause.positions[1]) continue;
            const Literal candidate = clause.literals[p];
            if (is_false(candidate, assignment)) continue;
            buckets_[bucket_id(candidate)].push_back(entry);
            clause.positions[entry.slot] = p;
            return true;
        }
        return false;
    }

    int variables_;
    std::vector<std::vector<WatchEntry>> buckets_;
    std::vector<WatchedClause> clauses_;
    WatchEvents initial_;
};

} // namespace sat
