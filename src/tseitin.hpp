#pragma once

#include "assignment.hpp"
#include "expression.hpp"
#include <map>

namespace sat {

struct TseitinEncoding {
    Formula cnf;
    std::map<std::string, int> original_ids;

    std::map<std::string, bool> project(const Assignment& model) const {
        if (model.size() != static_cast<std::size_t>(cnf.variable_count()))
            throw std::invalid_argument("expected a full encoded assignment");
        std::map<std::string, bool> result;
        for (const auto& [name, id] : original_ids)
            result.emplace(name, model.at(id - 1));
        return result;
    }
};

// Compile the postorder AST produced by parse_expression. Each gate defines
// its output in both directions. The final unit clause asserts the root.
inline TseitinEncoding encode_tseitin(const Expression& expression) {
    if (expression.empty()) throw std::invalid_argument("empty expression tree");
    if (expression.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many expression nodes");
    std::vector<int> outputs;
    std::vector<Clause> clauses;
    std::map<std::string, int> originals;
    int count = 0;
    for (const auto& node : expression) {
        if (node.kind == ExprKind::variable) {
            auto [entry, inserted] = originals.emplace(node.name, count + 1);
            if (inserted) ++count;
            outputs.push_back(entry->second);
            continue;
        }
        const int a = outputs.at(node.left.value());
        const int z = ++count;
        if (node.kind == ExprKind::negation) {
            clauses.push_back({Literal(-z), Literal(-a)});
            clauses.push_back({Literal(z), Literal(a)});
        } else {
            const int b = outputs.at(node.right.value());
            if (node.kind == ExprKind::conjunction) {
                clauses.push_back({Literal(-z), Literal(a)});
                clauses.push_back({Literal(-z), Literal(b)});
                clauses.push_back({Literal(z), Literal(-a), Literal(-b)});
            } else {
                clauses.push_back({Literal(z), Literal(-a)});
                clauses.push_back({Literal(z), Literal(-b)});
                clauses.push_back({Literal(-z), Literal(a), Literal(b)});
            }
        }
        outputs.push_back(z);
    }
    clauses.push_back({Literal(outputs.back())});
    return {Formula(count, std::move(clauses)), std::move(originals)};
}

} // namespace sat
