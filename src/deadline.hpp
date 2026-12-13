#pragma once

#include <chrono>
#include <optional>
#include <stdexcept>

namespace sat {

using SearchClock = std::chrono::steady_clock;
using Deadline = std::optional<SearchClock::time_point>;

struct SearchTimeout : std::runtime_error {
    SearchTimeout() : std::runtime_error("search deadline reached") {}
};

inline void check_deadline(Deadline deadline) {
    if (deadline && SearchClock::now() >= *deadline) throw SearchTimeout{};
}

} // namespace sat
