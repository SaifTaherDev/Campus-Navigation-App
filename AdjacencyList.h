#ifndef ADJACENCY_LIST_H
#define ADJACENCY_LIST_H

#include "Vector.h"

class Edge {
    private:
        int to;
        int weight;

    public:

        // Constructor
        Edge(int destination = 0, int w = 1) : to(destination), weight(w) {}
       
        // Getters
        int getTo() const {
            return to;
        }

        int getWeight() const {
            return weight;
        }

        // Setter for weight

        void setWeight(int w)
        {
            this->weight = w;
        }

        // Checking if two edges are equal
        bool operator==(const Edge& other) const {
            return (to == other.to) && (weight == other.weight);
        }

        // Checking if two edges are not equal
        bool operator!=(const Edge& other) const {
            // *this is this object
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
    bool addEdge(int from, int to, int weight = 1);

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