#pragma once

#include "model.hpp"
#include <optional>

namespace sat {

class PartialAssignment {
public:
    explicit PartialAssignment(int variables) {
        if (variables < 0) throw std::invalid_argument("negative variable count");
        values_.resize(static_cast<std::size_t>(variables));
    }

    int variable_count() const { return static_cast<int>(values_.size()); }

    std::optional<bool> value(int variable) const { return values_[index(variable)]; }

    // Reject a conflicting write without changing the existing decision.
    bool assign(int variable, bool value) {
        auto& slot = values_[index(variable)];
        if (slot.has_value()) return *slot == value;
        slot = value;
        return true;
    }

    void unassign(int variable) { values_[index(variable)].reset(); }

private:
    std::size_t index(int variable) const {
        if (variable <= 0 || static_cast<std::size_t>(variable) > values_.size())
            throw std::out_of_range("variable outside partial assignment");
        return static_cast<std::size_t>(variable - 1);
    }

    std::vector<std::optional<bool>> values_;
};

} // namespace sat
