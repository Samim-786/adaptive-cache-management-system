// main.cpp
// -----------------------------------------------------------------------------
// Entry point for the Adaptive Cache Management System.
// Delegates all interaction to CacheSimulator, which owns the menu loop.
// -----------------------------------------------------------------------------
#include "CacheSimulator.h"

int main() {
    CacheSimulator simulator;
    simulator.run();
    return 0;
}
