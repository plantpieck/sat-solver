#pragma once

#include <cctype>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace sat {

enum class ExprKind { variable, negation, conjunction, disjunction };

struct ExprNode {
    ExprKind kind;
    std::string name;
    std::optional<std::size_t> left, right;
};

// Children precede their parent. The last node is the root.
using Expression = std::vector<ExprNode>;

// Identifiers start with a letter or underscore. Uppercase operator words
// are reserved. Both binary operators associate to the left.
inline Expression parse_expression(std::string_view input) {
    struct Operator {
        char symbol;
        std::size_t position;
    };
    Expression nodes;
    std::vector<std::size_t> operands;
    std::vector<Operator> operators;
    auto fail = [](std::size_t position, const char* message) {
        throw std::invalid_argument(std::string(message) + " at byte " + std::to_string(position));
    };
    auto reduce = [&] {
        const char op = operators.back().symbol;
        operators.pop_back();
        const auto child = operands.back();
        if (op == '!') {
            nodes.push_back({ExprKind::negation, {}, child, std::nullopt});
        } else {
            operands.pop_back();
            const auto kind = op == '&' ? ExprKind::conjunction : ExprKind::disjunction;
            nodes.push_back({kind, {}, operands.back(), child});
        }
        operands.back() = nodes.size() - 1;
    };
    auto precedence = [](char op) { return op == '!' ? 3 : op == '&' ? 2 : 1; };

    bool need_operand = true;
    for (std::size_t i = 0; i < input.size();) {
        const auto start = i;
        const unsigned char c = input[i++];
        if (std::isspace(c)) continue;
        if (c == '(') {
            if (!need_operand) fail(start, "expected operator");
            operators.push_back({'(', start});
            continue;
        }
        if (c == ')') {
            if (need_operand) fail(start, "expected operand");
            while (!operators.empty() && operators.back().symbol != '(') reduce();
            if (operators.empty()) fail(start, "unexpected closing parenthesis");
            operators.pop_back();
            continue;
        }
        if (!std::isalpha(c) && c != '_') fail(start, "unexpected character");
        while (i < input.size() && (std::isalnum(static_cast<unsigned char>(input[i])) ||
                                    input[i] == '_')) ++i;
        const auto word = input.substr(start, i - start);
        if (word == "AND" || word == "OR") {
            if (need_operand) fail(start, "expected operand");
            const char op = word == "AND" ? '&' : '|';
            while (!operators.empty() && operators.back().symbol != '(' &&
                   precedence(operators.back().symbol) >= precedence(op)) reduce();
            operators.push_back({op, start});
            need_operand = true;
        } else {
            if (!need_operand) fail(start, "expected operator");
            if (word == "NOT") {
                operators.push_back({'!', start});
            } else {
                operands.push_back(nodes.size());
                nodes.push_back({ExprKind::variable, std::string(word), {}, {}});
                need_operand = false;
            }
        }
    }
    if (need_operand) fail(input.size(), "expected operand");
    while (!operators.empty()) {
        if (operators.back().symbol == '(') fail(operators.back().position, "unclosed parenthesis");
        reduce();
    }
    return nodes;
}

} // namespace sat
