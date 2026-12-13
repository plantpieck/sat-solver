#include "propagation.hpp"
#include "watch_fixtures.hpp"
#include <iostream>

using namespace sat;

int main() {
    for (const auto& fixture : watch_tests::cases) {
        std::vector<Clause> clauses;
        for (const auto& raw : fixture.clauses) {
            Clause clause;
            for (int id : raw) clause.emplace_back(id);
            clauses.push_back(std::move(clause));
        }
        const Formula formula(fixture.variables, std::move(clauses));
        PartialAssignment start(fixture.variables), expected(fixture.variables);
        for (int id : fixture.decisions) {
            Literal lit(id);
            if (!start.assign(lit.variable(), lit.positive()))
                throw std::logic_error(fixture.name);
        }
        const auto result = propagate_units(formula, start);
        if (result.conflict_clause.has_value() != fixture.conflict)
            throw std::runtime_error(fixture.name);
        if (result.conflict_clause) {
            const auto& clause = formula.clauses().at(*result.conflict_clause);
            if (evaluate_clause(clause, result.assignment).status != ClauseStatus::conflict)
                throw std::runtime_error(fixture.name);
            continue;
        }
        for (int id : fixture.closure) {
            Literal lit(id);
            if (!expected.assign(lit.variable(), lit.positive()))
                throw std::logic_error(fixture.name);
        }
        for (int v = 1; v <= fixture.variables; ++v)
            if (expected.value(v) != result.assignment.value(v))
                throw std::runtime_error(fixture.name);
    }
    std::cout << watch_tests::cases.size() << " watch fixtures passed with scan propagation\n";
}
