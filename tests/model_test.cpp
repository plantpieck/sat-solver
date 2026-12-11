#include "model.hpp"

#include <iostream>

void check(bool condition) {
    if (!condition) throw std::runtime_error("model check failed");
}

template<class Action>
void expect_invalid(Action action) {
    try { action(); }
    catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("expected invalid_argument");
}

int main() {
    using namespace sat;
    const Literal x(1), neg_x(-1);
    check(x.positive() && x.variable() == 1);
    check(!neg_x.positive() && neg_x.variable() == 1);
    const Formula formula(2, {{x, x, neg_x}, {}});
    check(formula.variable_count() == 2);
    check(formula.clauses().size() == 2);
    check(formula.clauses()[0].size() == 3 && formula.clauses()[1].empty());
    check(Formula(0, {}).clauses().empty());
    expect_invalid([] { Literal{0}; });
    expect_invalid([] { Literal{std::numeric_limits<int>::min()}; });
    expect_invalid([] { Formula(-1, {}); });
    expect_invalid([] { Formula(1, {{Literal(-2)}}); });
    std::cout << "Model checks passed\n";
}
