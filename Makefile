CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic

.PHONY: test clean
test: build/model_test build/dimacs_test
	./build/model_test
	./build/dimacs_test

build/model_test: tests/model_test.cpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

build/dimacs_test: tests/dimacs_test.cpp src/dimacs.hpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

clean:
	rm -rf build
