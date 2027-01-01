CXXFLAGS = -std=c++17 -Wall

.PHONY: all run check test clean

all: build/zoo

build/zoo: src/main.cpp src/zoo.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) src/main.cpp -o $@

build/test_zoo: tests/test_zoo.cpp src/zoo.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -fsanitize=address tests/test_zoo.cpp -o $@

run: build/zoo
	./build/zoo

# Compile the classes only
check:
	$(CXX) $(CXXFLAGS) -fsyntax-only -x c++ src/zoo.h

# Unit tests with the memory checker on, then compare the full run
test: build/zoo build/test_zoo
	./build/test_zoo
	./build/zoo | diff -u tests/expected_output.txt -
	@echo "all tests passed"

clean:
	rm -rf build
