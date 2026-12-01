# Variables
# Defaults to today's day of the month (e.g. day01); override with DAY=dayXX
DAY ?= day$(shell date +%d)
CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
TARGET = a.out
SOLUTION = solution.cpp
INPUT = input.txt
TEST_INPUT = input-test.txt

.PHONY: all build run test debug clean new help

# Default target
all: run

# Target to compile the solution for a specific day
build:
	$(CXX) $(CXXFLAGS) -o $(DAY)/$(TARGET) $(DAY)/$(SOLUTION)

# Run with the main input
run: build
	./$(DAY)/$(TARGET) < $(DAY)/$(INPUT)

# Run with the test input
test: build
	./$(DAY)/$(TARGET) < $(DAY)/$(TEST_INPUT)

# Build with sanitizers and run against the test input
debug:
	$(CXX) -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined -o $(DAY)/$(TARGET) $(DAY)/$(SOLUTION)
	./$(DAY)/$(TARGET) < $(DAY)/$(TEST_INPUT)

# Clean up
clean:
	find . -name "$(TARGET)" -exec rm -f {} +

# Create a new day directory
new:
	@if [ -d "$(DAY)" ]; then \
		echo "Error: Directory $(DAY) already exists"; \
		exit 1; \
	fi; \
	mkdir $(DAY); \
	cp solution-template.cpp $(DAY)/solution.cpp; \
	touch $(DAY)/input.txt; \
	touch $(DAY)/input-test.txt; \
	echo "Created new day directory: $(DAY)"

# Usage info
help:
	@echo "Usage (DAY defaults to today, e.g. day$(shell date +%d)):"
	@echo "  make DAY=dayXX new   - Create a new day directory with template files"
	@echo "  make DAY=dayXX run   - Compile and run with input.txt"
	@echo "  make DAY=dayXX test  - Compile and run with input-test.txt"
	@echo "  make DAY=dayXX debug - Build with sanitizers, run with input-test.txt"
	@echo "  make clean           - Remove all compiled files"
