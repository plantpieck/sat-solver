#include "tseitin.hpp"
#include "dpll.hpp"
#include <iostream>

using namespace sat;

// Enumerate every complete assignment, including auxiliary variables. Each
// true truth-table row must have exactly one extension and each false row none.
void check(const std::string& input, const std::string& names,
           const std::vector<bool>& truth_table) {
    const auto encoding = encode_tseitin(parse_expression(input));
    if (encoding.original_ids.size() != names.size())
        throw std::runtime_error("incorrect original variable count: " + input);
    std::vector<int> extensions(truth_table.size());
    const auto row = [&](const Assignment& model) {
        const auto values = encoding.project(model);
        unsigned index = 0;
        for (char name : names)
            index = 2 * index + values.at(std::string(1, name));
        return index;
    };
    const int variables = encoding.cnf.variable_count();
    for (unsigned mask = 0; mask < (1u << variables); ++mask) {
        Assignment model(variables);
        for (int i = 0; i < variables; ++i) model[i] = (mask >> i) & 1;
        if (validates_model(encoding.cnf, model)) ++extensions.at(row(model));
    }
    bool satisfiable = false;
    for (std::size_t i = 0; i < extensions.size(); ++i) {
        if (extensions[i] != truth_table[i])
            throw std::runtime_error("wrong extension count: " + input);
        satisfiable |= truth_table[i];
    }
    const auto result = solve_dpll(encoding.cnf);
    if (result.has_value() != satisfiable || (result && !truth_table.at(row(*result))))
        throw std::runtime_error("incorrect projected solver result: " + input);
}

int main() {
    check("p", "p", {0,1});
    check("NOT p", "p", {1,0});
    check("p AND q", "pq", {0,0,0,1});
    check("p OR q", "pq", {0,1,1,1});
    check("p AND NOT p", "p", {0,0});
    check("p OR NOT p", "p", {1,1});
    check("(q OR p) AND NOT q", "pq", {0,0,1,0});
    check("(NOT p OR q) AND r", "pqr", {0,1,0,1,0,0,0,1});
    std::cout << "Tseitin truth tables and projected models passed\n";
}
