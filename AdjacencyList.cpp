#include <iostream>
#include <stdexcept>
#include "AdjacencyList.h"

void AdjacencyList::initialize(int n) {
    // First, we clear the old adjacency data
    adj.clear();

    // Then, we create the n empty neighbor lists
    for (int i = 0; i < n; i++) {
        adj.push_back(Vector<Edge>(n, Edge(i, -1)));
    }
}

void AdjacencyList::expandIfNeeded(int n) {
    // Only expanding up to n and no more
    while (adj.getSize() < n) { 
        adj.push_back(Vector<Edge>());
    }
}

// Stores edges only; Graph behavior (e.g. undirected edges) is handled in CampusGraph
void AdjacencyList::addEdge(int from, int to, int weight) {
    if (from < 0 || from >= adj.getSize() || to < 0 || to >= adj.getSize() || from == to) {
        throw std::runtime_error("'From'/'to' ID is out of bounds OR 'From' is equal to 'To'.");
    }

    adj[from][to].setWeight(weight);
}

bool AdjacencyList::hasEdge(int from, int to) const {
    // Returns false if 'from' or 'to' is out of bounds or if they're equal
    if (from < 0 || from >= adj.getSize() || to < 0 || to >= adj.getSize() || from == to) {
        throw std::runtime_error("'From'/'to' ID is out of bounds OR 'From' is equal to 'To'.");
        return false;
    }

    // Returns false if the weight of the edge is -1; otherwise, returns true 
    return (adj[from][to].getWeight() != -1);
}

Vector<Edge> AdjacencyList::getNeighbors(int from) const {
    // Returning an empty vector if 'from' is out of bounds
    if (from < 0 || from >= adj.getSize()) {
        throw std::runtime_error("'From' ID is out of bounds");
        return Vector<Edge>();
    }

    Vector<Edge> potential;
    for (int i = 0; i < this->adj.getSize(); i++)
        if (adj[from][i].getWeight() != -1)
            potential.push_back(adj[from][i]);

    return potential; // The Neighbors' List
}

void AdjacencyList::display() const {

    // For each index,
    for (int i = 0; i < adj.getSize(); i++) {

        std::cout << i << ": ";

        // we print all the edges from it
        for (int j = 0; j < adj[i].getSize(); j++) {

            if(adj[i][j].getWeight() == -1) continue;

            std::cout << "(" << adj[i][j].getTo()
                 << ", w=" << adj[i][j].getWeight() << ")";

            if (j < adj[i].getSize() - 1) {
                std::cout << ", ";
            }
        }

        std::cout << '\n';
    }
}