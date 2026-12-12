CXX = /usr/bin/clang++
CXXFLAGS = -std=c++23 -Wall -Wextra -g
INPUT ?= day01/input.txt

.PHONY: run
run: build/day01
	./build/day01 $(INPUT)

build/day01: day01/main.cpp Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
