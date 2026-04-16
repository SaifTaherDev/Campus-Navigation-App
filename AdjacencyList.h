#ifndef ADJACENCY_LIST_H
#define ADJACENCY_LIST_H

#include "Vector.h"
#include <string>

class Edge {
    private:
        int to;
        int weight;
        std::string label;  // NEW: "stairs", "hallway", etc.

    public:
        // Constructor with label
        Edge(int destination = 0, int w = 1, const std::string& lbl = "") 
            : to(destination), weight(w), label(lbl) {}
       
        // Getters
        int getTo() const { return to; }
        int getWeight() const { return weight; }
        std::string getLabel() const { return label; }

        // Setters
        void setWeight(int w) { this->weight = w; }
        void setLabel(const std::string& lbl) { this->label = lbl; }

        // Equality operators
        bool operator==(const Edge& other) const {
            return (to == other.to) && (weight == other.weight) && (label == other.label);
        }

        bool operator!=(const Edge& other) const {
            return !(*this == other);
        }
};

class AdjacencyList {
private:
    // The Adjacency List itself
    // Each index holds the neighbours of a location
    Vector<Vector<Edge>> adj; // so adj[i] will give you all the neighbours of node i

public:
    
    // Initializing the Adjacency List with n empty lists
    void initialize(int n);

    // Expanding the Adjacency List if its size is less than n
    void expandIfNeeded(int n);

    // Adding one directed edge from 'from' to 'to'
    // We can decide to make our edges undirected, by writing two addEdges in addEdge in CampusGraph
    bool addEdge(int from, int to, int weight = 1, const std::string& label = "");

    // Checking whether an edge exists from 'from' to 'to'
    bool hasEdge(int from, int to) const;

    // Returning all neighbors of 'from'
    Vector<Edge> getNeighbors(int from) const;

    // Displaying adjacency list using node ids
    void display() const;

    // Getter for list size
    int getSize() const;
};

#endif // ADJACENCY_LIST_H