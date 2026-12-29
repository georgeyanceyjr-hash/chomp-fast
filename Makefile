CXX      ?= c++
CXXFLAGS ?= -O3 -march=native
FLAGS     = $(CXXFLAGS) -std=c++17 -pthread

all: chomp catalog
chomp: src/chomp.cpp src/common.h src/sieve.h src/rows.h src/layers.h
	$(CXX) $(FLAGS) $< -o $@
catalog: src/catalog.cpp
	$(CXX) $(FLAGS) $< -o $@
check: all
	python3 tests/check.py
clean:
	rm -f chomp catalog
.PHONY: all check clean
