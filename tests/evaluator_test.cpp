#include "clause_evaluator.hpp"
#include "assignment.hpp"
#include <iostream>

using namespace sat;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Error, class Operation>
void expect_error(Operation op) {
    try { op(); }
    catch (const Error&) { return; }
    throw std::runtime_error("expected exception");
}

void assignment_checks() {
    PartialAssignment a(2);
    check(!a.value(1).has_value(), "initial value");
    check(a.assign(1, false) && a.assign(1, false), "repeat assignment");
    check(!a.assign(1, true) && a.value(1) == false, "conflicting write");
    a.assign(2, true);
    a.unassign(1);
    a.unassign(1);
    check(!a.value(1) && a.value(2) == true && a.assign(1, true), "undo and reassign");
    expect_error<std::invalid_argument>([] { PartialAssignment invalid(-1); });
    expect_error<std::out_of_range>([&] { a.assign(0, true); });
    expect_error<std::out_of_range>([&] { a.unassign(-1); });
    expect_error<std::out_of_range>([&] { a.value(3); });
    expect_error<std::out_of_range>([&] { evaluate_clause({Literal(1), Literal(3)}, a); });
}

// Classify by inspecting all total extensions, independently of the evaluator.
void compare_extensions(const Clause& clause, const PartialAssignment& partial) {
    const Formula formula(2, {clause});
    int extensions = 0, models = 0;
    bool seen[2][2] = {};
    for (int mask = 0; mask < 4; ++mask) {
        Assignment total{bool(mask & 1), bool(mask & 2)};
        bool compatible = true;
        for (int i = 0; i < 2; ++i) {
            const auto fixed = partial.value(i + 1);
            if (fixed && *fixed != total[i]) compatible = false;
        }
        if (!compatible) continue;
        ++extensions;
        if (!validates_model(formula, total)) continue;
        ++models;
        for (int i = 0; i < 2; ++i) seen[i][total[i]] = true;
    }
    ClauseStatus expected = ClauseStatus::unresolved;
    int forced = 0;
    if (models == 0) expected = ClauseStatus::conflict;
    else if (models == extensions) expected = ClauseStatus::satisfied;
    else {
        for (int i = 0; i < 2; ++i) {
            if (!partial.value(i + 1) && seen[i][0] != seen[i][1]) {
                expected = ClauseStatus::unit;
                forced = seen[i][1] ? i + 1 : -(i + 1);
            }
        }
    }
    const auto result = evaluate_clause(clause, partial);
    check(result.status == expected, "incorrect clause status");
    check(result.unit_literal.has_value() == (forced != 0), "incorrect unit presence");
    if (forced) {
        const Literal literal = *result.unit_literal;
        check((literal.positive() ? literal.variable() : -literal.variable()) == forced,
              "incorrect forced literal");
    }
}

int main() {
    assignment_checks();
    const int literals[] = {1, -1, 2, -2};
    for (int x : {-1, 0, 1}) for (int y : {-1, 0, 1}) {
        PartialAssignment partial(2);
        if (x >= 0) partial.assign(1, x != 0);
        if (y >= 0) partial.assign(2, y != 0);
        compare_extensions({}, partial);
        for (int a : literals) {
            compare_extensions({Literal(a)}, partial);
            for (int b : literals) {
                compare_extensions({Literal(a), Literal(b)}, partial);
                for (int c : literals)
                    compare_extensions({Literal(a), Literal(b), Literal(c)}, partial);
            }
        }
    }
    std::cout << "Partial assignment and clause evaluation checks passed\n";
}
