#include "brute_force.hpp"
#include "dpll.hpp"
#include <iostream>

using namespace sat;

void compare(const Formula& formula, bool expected) {
    const auto model = solve_dpll(formula);
    if (model.has_value() != expected || solve_brute_force(formula).has_value() != expected)
        throw std::runtime_error("incorrect verdict");
    if (model && !validates_model(formula, *model))
        throw std::runtime_error("invalid witness");
}

int main() {
    const Literal x(1), nx(-1), y(2), ny(-2), z(3), nz(-3);
    compare(Formula(0, {}), true);
    compare(Formula(0, {{}}), false);
    compare(Formula(4, {{x, nx}, {y, y}}), true);
    // x=true leaves all four binary clauses on y,z. Both y branches fail.
    // Backtracking to x=false satisfies the entire formula.
    const Formula retry(3, {{nx,y,z}, {nx,y,nz}, {nx,ny,z}, {nx,ny,nz}});
    compare(retry, true);
    const auto witness = solve_dpll(retry);
    if (witness->at(0)) throw std::runtime_error("failed to restore the parent branch");
    compare(Formula(2, {{x,y}, {x,ny}, {nx,y}, {nx,ny}}), false);
    std::cout << "DPLL checks passed\n";
}
