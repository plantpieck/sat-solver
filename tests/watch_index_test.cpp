#include "watch_index.hpp"
#include "clause_evaluator.hpp"
#include <iostream>

using namespace sat;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void single(const WatchIndex& index, int literal, std::size_t clause, unsigned slot) {
    const auto& entries = index.watching(Literal(literal));
    check(entries.size() == 1 && entries[0].clause == clause && entries[0].slot == slot,
          "incorrect bucket membership");
}

int main() {
    const Literal a(1), na(-1), b(2), nb(-2), c(3), d(4), e(5), f(6);
    WatchIndex init(Formula(3, {{a,na}, {b,b}, {}, {c,c,na}}));
    check(init.initial_events().conflict == 2, "empty clause index");
    const auto& units = init.initial_events().units;
    check(units.size() == 1 && units[0].clause == 1 && units[0].literal.variable() == 2 &&
          units[0].literal.positive(), "normalized root unit");
    check(init.watching(a).empty() && init.watching(b).empty(), "unexpected root watch");
    single(init, 3, 3, 0);
    single(init, -1, 3, 1);

    const Formula shared(6, {{a,b,c}, {a,d,e}, {a,f}});
    WatchIndex index(shared);
    PartialAssignment assignment(6);
    assignment.assign(1, false);
    const auto events = index.on_false(a, assignment);
    check(!events.conflict && events.units.size() == 1 && events.units[0].clause == 2 &&
          events.units[0].literal.variable() == 6 && events.units[0].literal.positive(),
          "expected binary implication");
    single(index, 1, 2, 0);
    single(index, 3, 0, 0);
    single(index, 5, 1, 0);
    single(index, 2, 0, 1);
    assignment.assign(2, false);
    assignment.assign(3, false);
    const auto failed = index.on_false(c, assignment);
    check(failed.conflict == 0 &&
          evaluate_clause(shared.clauses()[0], assignment).status == ClauseStatus::conflict,
          "missing conflict after movement");

    WatchIndex negative(Formula(3, {{na,nb,c}}));
    PartialAssignment parent(3);
    parent.assign(1, true);
    auto satisfied = parent;
    satisfied.assign(2, false);
    auto kept = negative.on_false(na, satisfied);
    check(!kept.conflict && kept.units.empty(), "true sibling");
    single(negative, -1, 0, 0);
    auto replacement = parent;
    replacement.assign(3, true);
    auto moved = negative.on_false(na, replacement);
    check(!moved.conflict && moved.units.empty(), "true replacement");
    single(negative, 3, 0, 0);
    single(negative, -2, 0, 1);
    auto sibling = parent;
    sibling.assign(3, false);
    auto forced = negative.on_false(c, sibling);
    check(!forced.conflict && forced.units.size() == 1 &&
          forced.units[0].literal.variable() == 2 && !forced.units[0].literal.positive(),
          "negative unit after sibling change");
    std::cout << "Watch initialization and transition checks passed\n";
}
