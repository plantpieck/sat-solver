#include "brute_force.hpp"
#include "dpll.hpp"

#include <iostream>
#include <random>
#include <string>

using namespace sat;

struct Totals {
    int sat = 0;
    int unsat = 0;
};

void compare(const Formula& formula, const std::string& id, Totals& totals,
             std::optional<bool> expected = std::nullopt) {
    try {
        const auto reference = solve_brute_force(formula);
        const auto result = solve_dpll(formula);
        if (reference.has_value() != result.has_value() ||
            (expected.has_value() && result.has_value() != *expected))
            throw std::runtime_error("incorrect verdict");
        if (result) {
            if (!validates_model(formula, *result) || !validates_model(formula, *reference))
                throw std::runtime_error("invalid SAT witness");
            ++totals.sat;
        } else {
            ++totals.unsat;
        }
    } catch (const std::exception& error) {
        std::cerr << id << ": " << error.what() << "\np cnf " << formula.variable_count()
                  << ' ' << formula.clauses().size() << '\n';
        for (const auto& clause : formula.clauses()) {
            for (const auto& lit : clause)
                std::cerr << (lit.positive() ? lit.variable() : -lit.variable()) << ' ';
            std::cerr << "0\n";
        }
        throw;
    }
}

int main() {
    Totals edge, exhaustive, random;
    const Literal x(1), nx(-1), y(2), ny(-2);
    compare(Formula(0, {}), "empty formula", edge, true);
    compare(Formula(0, {{}}), "empty clause", edge, false);
    compare(Formula(3, {{x,x}, {nx,y}}), "duplicate and unused variable", edge, true);
    compare(Formula(2, {{x,nx}, {ny}}), "tautology and negative unit", edge, true);
    compare(Formula(1, {{x}, {nx}}), "contradictory units", edge, false);
    compare(Formula(2, {{nx,y}, {nx,ny}}), "failed first branch", edge, true);

    const std::vector<Clause> pool = {{}, {x}, {nx}, {y}, {ny},
                                      {x,y}, {x,ny}, {nx,y}, {nx,ny}};
    for (unsigned mask = 0; mask < (1u << pool.size()); ++mask) {
        std::vector<Clause> clauses;
        for (unsigned i = 0; i < pool.size(); ++i)
            if (mask & (1u << i)) clauses.push_back(pool[i]);
        compare(Formula(2, std::move(clauses)), "subset " + std::to_string(mask), exhaustive);
    }

    constexpr unsigned seed = 20261213;
    std::mt19937 rng(seed);
    for (int i = 0; i < 1000; ++i) {
        const int variables = 1 + rng() % 8;
        const int count = rng() % 33;
        std::vector<Clause> clauses;
        for (int j = 0; j < count; ++j) {
            Clause clause;
            const int width = 1 + rng() % 4;
            for (int k = 0; k < width; ++k) {
                const int id = 1 + rng() % variables;
                clause.emplace_back(rng() % 2 ? id : -id);
            }
            clauses.push_back(std::move(clause));
        }
        compare(Formula(variables, std::move(clauses)),
                "seed " + std::to_string(seed) + " case " + std::to_string(i), random);
    }
    // Three-literal clauses avoid early root units and exercise deeper decisions.
    Totals three_sat;
    for (int i = 0; i < 500; ++i) {
        std::vector<Clause> clauses;
        const int count = 20 + rng() % 26;
        for (int j = 0; j < count; ++j) {
            Clause clause;
            unsigned used = 0;
            while (clause.size() < 3) {
                const int variable = 1 + rng() % 8;
                if (used & (1u << variable)) continue;
                used |= 1u << variable;
                clause.emplace_back(rng() % 2 ? variable : -variable);
            }
            clauses.push_back(std::move(clause));
        }
        compare(Formula(8, std::move(clauses)), "3-SAT case " + std::to_string(i), three_sat);
    }
    for (const auto& group : {std::make_pair("edge", edge),
                              std::make_pair("exhaustive", exhaustive),
                              std::make_pair("random", random),
                              std::make_pair("3-SAT", three_sat)})
        std::cout << group.first << ": SAT " << group.second.sat
                  << ", UNSAT " << group.second.unsat << '\n';
}
