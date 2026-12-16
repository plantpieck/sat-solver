#include "expression.hpp"
#include <fstream>
#include <iostream>

using namespace sat;

// Encode the complete tree in prefix form, independent of infix precedence.
std::string prefix(const Expression& tree, std::size_t index) {
    const auto& node = tree.at(index);
    if (node.kind == ExprKind::variable) return node.name;
    const auto left = prefix(tree, node.left.value());
    if (node.kind == ExprKind::negation) return "! " + left;
    return (node.kind == ExprKind::conjunction ? "& " : "| ") + left + " " +
           prefix(tree, node.right.value());
}

void check(std::string_view input, std::string_view expected) {
    const auto tree = parse_expression(input);
    if (prefix(tree, tree.size() - 1) != expected)
        throw std::runtime_error("incorrect tree for " + std::string(input));
}

int main() {
    std::ifstream examples("instances/expressions.txt");
    std::string line;
    for (auto expected : {"| p & q ! r", "& | p q ! r", "! ! ready_1",
                          "& p ! p", "| & sensor_ok enabled override"}) {
        if (!std::getline(examples, line)) throw std::runtime_error("missing example");
        check(line, expected);
    }
    if (std::getline(examples, line)) throw std::runtime_error("untested example");
    check("a OR b OR c", "| | a b c");
    check("a AND b AND c", "& & a b c");
    check("NOT(a OR\n NOT _b2) AND ANDROID", "& ! | a ! _b2 ANDROID");
    for (auto bad : {"", "()", "a b", "a(b)", "NOT", "a AND", "OR a", "a AND OR b",
                     "(a", "a)", "(a OR )", "a + b", "2x", "a NOT b"}) {
        try {
            parse_expression(bad);
        } catch (const std::invalid_argument&) {
            continue;
        }
        throw std::runtime_error("unexpectedly accepted " + std::string(bad));
    }
    std::cout << "Expression parser checks passed\n";
}
