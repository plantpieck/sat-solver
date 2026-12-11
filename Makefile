CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic

.PHONY: test clean
test: build/model_test
	./build/model_test

build/model_test: tests/model_test.cpp src/model.hpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $< -o $@

clean:
	rm -rf build
