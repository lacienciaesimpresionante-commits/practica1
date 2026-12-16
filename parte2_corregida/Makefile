CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TESTS = testBSTree testBSTreeDict testHashTable testTableEntry
all: $(addprefix bin/,$(TESTS))
bin:
	mkdir -p bin
bin/%: %.cpp | bin
	$(CXX) $(CXXFLAGS) -I. $< -o $@
clean:
	rm -rf bin
.PHONY: all clean
