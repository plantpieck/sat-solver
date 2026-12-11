#pragma once

#include "model.hpp"

#include <charconv>
#include <istream>
#include <sstream>
#include <string>
#include <string_view>

namespace sat {

class DimacsError : public std::runtime_error {
public:
    DimacsError(std::size_t line, const std::string& reason)
        : std::runtime_error("DIMACS line " + std::to_string(line) + ": " + reason) {}
};

namespace detail {
inline int parse_integer(std::string_view token, std::size_t line) {
    if (!token.empty() && token.front() == '+') {
        token.remove_prefix(1);
        if (token.empty() || token.front() < '0' || token.front() > '9')
            throw DimacsError(line, "expected decimal integer");
    }
    int value;
    const auto end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end)
        throw DimacsError(line, "invalid or oversized integer");
    return value;
}
} // namespace detail

// Read one formula. Whole-line comments and blank lines may occur between literals.
inline Formula parse_dimacs(std::istream& input) {
    int variables = 0;
    int expected_clauses = 0;
    bool saw_header = false;
    std::vector<Clause> clauses;
    Clause current;
    std::size_t line_number = 0;
    std::string line;
    while (std::getline(input, line)) {
        ++line_number;
        std::istringstream fields(line);
        std::string token;
        if (!(fields >> token) || token.front() == 'c') continue;
        if (!saw_header) {
            std::string format, n, m, extra;
            if (token != "p" || !(fields >> format >> n >> m) || format != "cnf" || fields >> extra)
                throw DimacsError(line_number, "expected header 'p cnf n m'");
            variables = detail::parse_integer(n, line_number);
            expected_clauses = detail::parse_integer(m, line_number);
            if (variables < 0 || expected_clauses < 0)
                throw DimacsError(line_number, "negative header count");
            saw_header = true;
            continue;
        }
        do {
            if (clauses.size() == static_cast<std::size_t>(expected_clauses))
                throw DimacsError(line_number, "data after final declared clause");
            const int value = detail::parse_integer(token, line_number);
            if (value == 0) {
                clauses.push_back(std::move(current));
                current.clear();
            } else {
                if (value < -variables || value > variables)
                    throw DimacsError(line_number, "literal outside declared variable range");
                current.emplace_back(value);
            }
        } while (fields >> token);
    }
    if (input.bad() || !input.eof()) throw std::ios_base::failure("DIMACS read failed");
    if (!saw_header) throw DimacsError(line_number + 1, "missing header");
    if (!current.empty()) throw DimacsError(line_number + 1, "missing clause terminator");
    if (clauses.size() != static_cast<std::size_t>(expected_clauses))
        throw DimacsError(line_number + 1, "fewer clauses than declared");
    return Formula(variables, std::move(clauses));
}

} // namespace sat
