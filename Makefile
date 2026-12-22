CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra

MAIN_SRC := $(wildcard src/*.cpp)
LIB_SRC  := $(wildcard src/matrix_*.cpp)
TEST_SRC := $(wildcard tests/test_*.cpp)
TEST_BIN := $(patsubst tests/%.cpp,build_tests/%,$(TEST_SRC))

.PHONY: all tests run-cases clean

all: matrix

matrix: $(MAIN_SRC) src/Matrix.h
	$(CXX) $(CXXFLAGS) $(MAIN_SRC) -o matrix

build_tests:
	mkdir -p build_tests

build_tests/%: tests/%.cpp $(LIB_SRC) src/Matrix.h tests/test_utils.h | build_tests
	$(CXX) $(CXXFLAGS) $< $(LIB_SRC) -o $@

tests: $(TEST_BIN)
	@for t in $(TEST_BIN); do \
		echo "=== Running $$t ==="; \
		./$$t || exit 1; \
	done

run-cases: matrix
	python3 tests/run_tests.py

clean:
	rm -rf matrix matrix.exe build_tests tests/test_results.md
