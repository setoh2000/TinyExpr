CXX = g++
CXXFLAGS = -std=c++11 -O2
TEST = tests/run_tests

all: $(TEST)

$(TEST): tests/main.cpp TinyExpr.hpp
	$(CXX) $(CXXFLAGS) tests/main.cpp -o $(TEST)

.PHONY: run clean

run: $(TEST)
	./$(TEST)

clean:
	rm -f $(TEST)
