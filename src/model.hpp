#pragma once

#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sat {

class Literal {
public:
    explicit Literal(int signed_id) : value_(signed_id) {
        if (value_ == 0 || value_ == std::numeric_limits<int>::min())
            throw std::invalid_argument("literal magnitude must fit a positive int");
    }

    bool positive() const { return value_ > 0; }
    int variable() const { return positive() ? value_ : -value_; }

private:
    int value_;
};

using Clause = std::vector<Literal>;

class Formula {
public:
    Formula(int variable_count, std::vector<Clause> clauses)
        : variable_count_(variable_count), clauses_(std::move(clauses)) {
        if (variable_count < 0)
            throw std::invalid_argument("negative variable count");
        for (const auto& clause : clauses_)
            for (const auto& literal : clause)
                if (literal.variable() > variable_count)
                    throw std::invalid_argument("literal exceeds declared variable count");
    }

    int variable_count() const { return variable_count_; }
    const std::vector<Clause>& clauses() const { return clauses_; }

private:
    int variable_count_;
    std::vector<Clause> clauses_;
};

} // namespace sat
