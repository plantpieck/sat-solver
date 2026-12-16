CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic

.PHONY: test clean solver
DPLL_HEADERS = src/watch_index.hpp src/dpll.hpp src/assignment.hpp src/propagation.hpp src/deadline.hpp src/clause_evaluator.hpp src/partial_assignment.hpp src/model.hpp
test: build/tseitin_test build/expression_test build/model_test build/dimacs_test build/brute_force_test build/evaluator_test build/propagation_test build/dpll_test build/differential_test build/watch_fixture_test build/watch_index_test build/sat-solver
	./build/tseitin_test
	./build/expression_test
	./build/model_test
	./build/dimacs_test
	./build/brute_force_test
	./build/evaluator_test
	./build/propagation_test
	./build/dpll_test
	./build/differential_test
	./build/watch_fixture_test
	./build/watch_index_test
	sh tests/cli_status_test.sh

build/tseitin_test: tests/tseitin_test.cpp src/tseitin.hpp src/expression.hpp $(DPLL_HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/expression_test: tests/expression_test.cpp src/expression.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/model_test: tests/model_test.cpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/dimacs_test: tests/dimacs_test.cpp src/dimacs.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/brute_force_test: tests/brute_force_test.cpp src/brute_force.hpp src/assignment.hpp src/dimacs.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/evaluator_test: tests/evaluator_test.cpp src/partial_assignment.hpp src/clause_evaluator.hpp src/assignment.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/propagation_test: tests/propagation_test.cpp src/propagation.hpp src/deadline.hpp src/partial_assignment.hpp src/clause_evaluator.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

solver: build/sat-solver

build/sat-solver: src/main.cpp src/tseitin.hpp src/expression.hpp src/dimacs.hpp $(DPLL_HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/dpll_test: tests/dpll_test.cpp src/brute_force.hpp $(DPLL_HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/differential_test: tests/differential_test.cpp src/brute_force.hpp $(DPLL_HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/watch_fixture_test: tests/watch_fixture_test.cpp tests/watch_fixtures.hpp $(DPLL_HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/watch_index_test: tests/watch_index_test.cpp src/watch_index.hpp src/partial_assignment.hpp src/deadline.hpp src/clause_evaluator.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

clean:
	rm -rf build
