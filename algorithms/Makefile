CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -g -I. -Iinclude

LDFLAGS = -lspdlog -lfmt -pthread

TARGETS = dijkstra tree_centers lru rooting_tree priority_queue

all: $(TARGETS)

%: %.cc
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGETS)

.PHONY: all clean
