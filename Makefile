# Makefile for Adaptive Cache Management System
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := adaptive_cache

SOURCES  := main.cpp CacheSimulator.cpp LRUCache.cpp LFUCache.cpp FIFOCache.cpp MRUCache.cpp RandomCache.cpp
OBJECTS  := $(SOURCES:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
