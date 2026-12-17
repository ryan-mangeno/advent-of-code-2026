CXX = clang++
CXXFLAGS = -std=c++23 -stdlib=libc++ -Wall -Wextra -g
INPUT ?= $@/input.txt
DAYS = $(patsubst %/main.cpp,%,$(wildcard day*/main.cpp))

.PHONY: run $(DAYS)

$(DAYS): %: build/%
	./build/$@ $(INPUT)

build/%: %/main.cpp Makefile
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
