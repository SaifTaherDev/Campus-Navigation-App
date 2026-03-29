#ifndef COMPLEXITY_H
#define COMPLEXITY_H

#include <iostream>

// main aim is that it tracks the algorithm operations to demonstrate actual time complexity
// used with BFS and shortest path algorithms.

class Complexity {
private:
    int operationsCount;      // general operations (node visits, checks, etc.)
    int edgeTraversals;       // number of edges explored
    int nodeVisits;           // number of nodes visited

public:
    // constructor
    Complexity();
    // copy constructor for deep copies
    Complexity(const Complexity &other);
    // assignment operator
    Complexity& operator=(const Complexity &other);

    // reset all counters before running an algorithm
    void reset();

    // increment functions
    void countOperation(int value = 1);
    void countEdgeTraversal(int value = 1);
    void countNodeVisit(int value = 1);

    // getters
    int getOperations() const;
    int getEdgeTraversals() const;
    int getNodeVisits() const;

    // display results
    void displayReport() const;
};

#endif