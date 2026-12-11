CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic

.PHONY: test clean
test: build/model_test build/dimacs_test build/brute_force_test build/evaluator_test build/propagation_test
	./build/model_test
	./build/dimacs_test
	./build/brute_force_test
	./build/evaluator_test
	./build/propagation_test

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

build/propagation_test: tests/propagation_test.cpp src/propagation.hpp src/partial_assignment.hpp src/clause_evaluator.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

clean:
	rm -rf build
