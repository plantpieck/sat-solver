#include "brute_force.hpp"
#include "dimacs.hpp"

#include <array>
#include <fstream>
#include <iostream>

using namespace sat;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void fixture(const std::string& name, bool expected_sat) {
    std::ifstream input("instances/" + name + ".cnf");
    check(input.is_open(), "missing fixture");
    const auto formula = parse_dimacs(input);
    const auto witness = solve_brute_force(formula);
    check(witness.has_value() == expected_sat, "incorrect fixture verdict");
    if (witness) check(validates_model(formula, *witness), "invalid fixture witness");
}

// Each low-order bit represents one assignment, ordered 00, 01, 10, 11 (x2,x1).
// Intersect the hand-written truth tables to get the models of each conjunction.
void truth_table_checks() {
    const Literal x(1), nx(-1), y(2), ny(-2);
    const std::array<Clause, 9> clauses = {{{}, {x}, {nx}, {y}, {ny},
                                            {x,y}, {x,ny}, {nx,y}, {nx,ny}}};
    const std::array<unsigned, 9> tables = {0, 10, 5, 12, 3, 14, 11, 13, 7};
    for (unsigned subset = 0; subset < 512; ++subset) {
        std::vector<Clause> selected;
        unsigned expected = 15;
        for (unsigned i = 0; i < clauses.size(); ++i) {
            if (subset & (1u << i)) {
                selected.push_back(clauses[i]);
                expected &= tables[i];
            }
        }
        const Formula formula(2, std::move(selected));
        for (unsigned i = 0; i < 4; ++i) {
            const Assignment candidate{bool(i & 1u), bool(i & 2u)};
            check(validates_model(formula, candidate) == bool(expected & (1u << i)),
                  "validator disagrees with truth table");
        }
        const auto witness = solve_brute_force(formula);
        check(witness.has_value() == bool(expected), "oracle disagrees with truth table");
        if (witness) {
            check(witness->size() == 2, "incomplete witness");
            const unsigned index = (*witness)[0] + 2u * (*witness)[1];
            check(expected & (1u << index), "witness outside expected truth table");
        }
    }
}

int main() {
    truth_table_checks();
    fixture("forced", true);
    fixture("conflict", false);
    fixture("empty-formula", true);
    fixture("empty-clause", false);
    fixture("tautology", true);
    const Formula unused(2, {});
    check(!validates_model(unused, {true}), "accepted short assignment");
    check(!validates_model(unused, {true, false, false}), "accepted oversized assignment");
    const Formula limit(20, {{Literal(20)}});
    const auto witness = solve_brute_force(limit);
    check(witness && witness->size() == 20 && witness->back(), "highest bit lost");
    try { solve_brute_force(Formula(21, {})); }
    catch (const std::length_error&) {
        std::cout << "Brute-force oracle and assignment checks passed\n";
        return 0;
    }
    throw std::runtime_error("oversized input was accepted");
}
