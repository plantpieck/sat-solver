#pragma once

#include "model.hpp"

namespace watch_tests {

// Signed IDs in decisions and closure denote assignments making that literal true.
// For conflicts the order of earlier implications may differ between propagators.
struct Fixture {
    const char* name;
    int variables;
    std::vector<std::vector<int>> clauses;
    std::vector<int> decisions;
    bool conflict;
    std::vector<int> closure;
};

inline const std::vector<Fixture> cases = {
    {"empty formula", 0, {}, {}, false, {}},
    {"empty clause", 0, {{}}, {}, true, {}},
    {"contradictory units", 1, {{1}, {-1}}, {}, true, {}},
    {"duplicate unit and tautology", 3, {{1,1}, {-1,2,2}, {-3,3}}, {}, false, {1,2}},
    {"move first watch", 3, {{1,2,3}}, {-1}, false, {-1}},
    {"negative watch", 3, {{-1,-2,3}}, {1,2}, false, {1,2,3}},
    {"true sibling", 3, {{1,2,3}}, {-1,2}, false, {-1,2}},
    {"all literals false", 3, {{1,2,3}}, {-1,-2,-3}, true, {}},
    {"shared bucket move twice and force", 6, {{1,2,3}, {1,4,5}, {1,6}}, {-1}, false, {-1,6}},
    {"reverse implication chain", 3, {{-2,3}, {-1,2}, {1}}, {}, false, {1,2,3}},
    {"sibling A", 3, {{1,2,3}}, {-1,-2}, false, {-1,-2,3}},
    {"sibling B", 3, {{1,2,3}}, {1,-3}, false, {1,-3}},
};

} // namespace watch_tests
