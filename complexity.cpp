#include "complexity.h"
#include <iostream>

// Empty constructor
Complexity::Complexity() {
    operationsCount = 0;
    edgeTraversals = 0;
    nodeVisits = 0;
}

// Deep copy constructor
Complexity::Complexity(const Complexity &other)
{ 
    operationsCount = other.operationsCount;
    edgeTraversals = other.edgeTraversals;
    nodeVisits = other.nodeVisits;
}

// Returns a reference to allow for C-style chain assignment (lvalue_1 = lvalue_2  = ... = lvalue_n = rvalue)
Complexity& Complexity::operator=(const Complexity &other)
{
    if (this != &other) {
        operationsCount = other.operationsCount;
        edgeTraversals = other.edgeTraversals;
        nodeVisits = other.nodeVisits;
    }
    return *this;
}

// reset all counters
void Complexity::reset() {
    operationsCount = 0;
    edgeTraversals = 0;
    nodeVisits = 0;
}

// count general operations
void Complexity::countOperation(int value) {
    operationsCount += value;
}

// count edge traversals
void Complexity::countEdgeTraversal(int value) {
    edgeTraversals += value;
}

// count node visits
void Complexity::countNodeVisit(int value) {
    nodeVisits += value;
}

// get total operations
int Complexity::getOperations() const {
    return operationsCount;
}

// get edge traversals
int Complexity::getEdgeTraversals() const {
    return edgeTraversals;
}

// get node visits
int Complexity::getNodeVisits() const {
    return nodeVisits;
}

// display full complexity report
void Complexity::displayReport() const {
    std::cout << "\nComplexity Analysis Report \n";
    std::cout << "Node Visits      : " << nodeVisits << std::endl;
    std::cout << "Edge Traversals  : " << edgeTraversals << std::endl;
    std::cout << "Total Operations : " << operationsCount << std::endl;
}