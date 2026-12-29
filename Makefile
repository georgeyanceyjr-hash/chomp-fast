CXX      ?= c++
CXXFLAGS ?= -O3 -march=native
FLAGS     = $(CXXFLAGS) -std=c++17 -pthread

all: chomp catalog chomp3d thin3d
chomp: src/chomp.cpp
	$(CXX) $(FLAGS) $< -o $@
catalog: src/catalog.cpp
	$(CXX) $(FLAGS) $< -o $@
chomp3d: src/chomp3d.cpp
	$(CXX) $(FLAGS) $< -o $@
thin3d: src/thin3d.cpp
	$(CXX) $(FLAGS) $< -o $@
check: all
	python3 tests/check.py
clean:
	rm -f chomp catalog chomp3d thin3d
.PHONY: all check clean
