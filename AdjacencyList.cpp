#include "AdjacencyList.h"

#include <iostream>
#include <stdexcept>

void AdjacencyList::initialize(int n) {
    
    // First, we clear the old adjacency data
    adj.clear();

    // Then, we create the n empty neighbor lists
    for (int i = 0; i < n; i++) {
        adj.push_back(Vector<Edge>());
    }
}

void AdjacencyList::expandIfNeeded(int n) {
    // Only expanding up to n and no more
    while (adj.getSize() < n) { 
        adj.push_back(Vector<Edge>());
    }
}

// Stores edges only; Graph behavior (e.g. undirected edges) is handled in CampusGraph
bool AdjacencyList::addEdge(int from, int to, int weight, const std::string& label) {
    
    if (from < 0 || to < 0) {
        throw std::out_of_range("Negative node ID is invalid");
    }

    int neededSize;
    if (from > to) {
        neededSize = from + 1;
    } else {
        neededSize = to + 1;
    }

    expandIfNeeded(neededSize);

    if (from == to) {
        throw std::invalid_argument("Self-loops are not allowed");
    }

    if (!hasEdge(from, to)) {
        adj[from].push_back(Edge(to, weight, label));
        return true;
    }

    return false;
}

bool AdjacencyList::hasEdge(int from, int to) const {
    
    if (from < 0 || from >= adj.getSize()) {
        throw std::out_of_range("'from' node ID is out of bounds");
    }

    if (to < 0) {
        throw std::out_of_range("Invalid 'to' node ID");
    }

    // Checking whether there is any edge from 'from' to 'to'
    for (int i = 0; i < adj[from].getSize(); i++) {
        if (adj[from][i].getTo() == to) {
            return true;
        }
    }

    return false;
}

Vector<Edge> AdjacencyList::getNeighbors(int from) const {
    
    if (from < 0 || from >= adj.getSize()) {
        throw std::out_of_range("'from' node ID is out of bounds");
    }

    return adj[from]; // The Neighbors' List
}

void AdjacencyList::display() const {
    for (int i = 0; i < adj.getSize(); i++) {
        std::cout << i << ": ";
        for (int j = 0; j < adj[i].getSize(); j++) {
            std::cout << "(" << adj[i][j].getTo()
                 << ", w=" << adj[i][j].getWeight()
                 << ", " << adj[i][j].getLabel() << ")";
            if (j < adj[i].getSize() - 1) {
                std::cout << " -> ";
            }
        }
        std::cout << '\n';
    }
}

int AdjacencyList::getSize() const
{
    return adj.getSize();
}
