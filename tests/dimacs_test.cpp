#include "dimacs.hpp"

#include <fstream>
#include <iostream>

using Expected = std::vector<std::vector<int>>;

void verify(const sat::Formula& formula, int variables, const Expected& expected) {
    if (formula.variable_count() != variables || formula.clauses().size() != expected.size())
        throw std::runtime_error("incorrect formula dimensions");
    for (std::size_t i = 0; i < expected.size(); ++i) {
        std::vector<int> actual;
        for (const auto& lit : formula.clauses()[i])
            actual.push_back(lit.positive() ? lit.variable() : -lit.variable());
        if (actual != expected[i]) throw std::runtime_error("incorrect clause contents");
    }
}

void fixture(const std::string& name, int variables, const Expected& expected) {
    std::ifstream input("instances/" + name + ".cnf");
    if (!input) throw std::runtime_error("missing fixture " + name);
    verify(sat::parse_dimacs(input), variables, expected);
}

void reject(const std::string& data, int line) {
    std::istringstream input(data);
    try { sat::parse_dimacs(input); }
    catch (const sat::DimacsError& e) {
        if (std::string(e.what()).find("DIMACS line " + std::to_string(line) + ":") == 0) return;
        throw;
    }
    throw std::runtime_error("accepted malformed input: " + data);
}

int main() {
    fixture("forced", 2, {{1, 2}, {-1}});
    fixture("conflict", 1, {{1}, {-1}});
    fixture("empty-formula", 0, {});
    fixture("empty-clause", 0, {{}});
    fixture("tautology", 2, {{1, 1, -1}});
    std::istringstream multiline(" c intro\r\n\np cnf 3 3\r\n+1\t-2\nc middle\n0 0 3 0");
    verify(sat::parse_dimacs(multiline), 3, {{1, -2}, {}, {3}});
    reject("", 1);
    reject("c comments only\n", 2);
    for (const auto header : {"1 0", "p cnf 1", "p cnf -1 0", "p cnf 0 -1",
                              "p xyz 1 1", "p cnf 1 1 extra", "p cnf 21474836480 0"})
        reject(header, 1);
    for (const auto body : {"p cnf 1 1", "2 0", "-2 0", "1a 0", "+-1 0", "+ 0",
                            "-21474836480 0", "0 0", "1 c inline", "0 1"})
        reject(std::string("p cnf 1 1\n") + body, 2);
    reject("p cnf 1 1\n1", 3);
    reject("p cnf 1 2\n0\n", 3);
    reject("p cnf 0 0\n0", 2);
    std::cout << "DIMACS parser checks passed\n";
}
