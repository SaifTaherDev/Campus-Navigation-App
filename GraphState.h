#ifndef GRAPH_STATE_H
#define GRAPH_STATE_H

#include "Vector.h"

class GraphState {
    private:
    Vector<bool> visited; // Bitmask to keep track of which vertices have been visited so far
    Vector<int> parent; // Keeps track of the parent of each vertex in the context of the (source → destination) BFS traversal currently executing
    Vector<int> distance; // Keeps track of the distance each vertex is away from the source vertex in the context of the BFS traversal currently executing

    public:
    void initialize(int n); // Initalizes the 3 Vectors
    void expandIfNeeded(int n); // Expands to exactly the needed size if new vertex is added

    void resetVisited(); // Marks all nodes as unvisited
    void markVisited(int id); // Marks the given node as visited
    bool isVisited(int id) const; // Checks if the given node is visited

    void resetParent(); // Marks all nodes as parentless (sets entries to -1 for all nodes)
    void setParent(int childID, int parentID); // Sets the parent of the given 'ChildID' equal to 'ParentID'
    int getParent(int childID) const; // Returns the parent of the given childID

    void resetDistance(); // Sets distance to -1 for all nodes
    void setDistance(int id, int value); // Sets the distance of the given ID to the given 'value'
    int getDistance(int id) const; // Returns the distance the given ID is away from the current source
    int getSize() const;
    // Returns the joint size*** of all 3 Vectors in GraphState
    // *** 'visited', 'parent' & 'distance' all have the same size corresponding to the # of vertices in the graph

    void resetAll(); // Resets the 'visited', 'parent' & 'distance' Vectors
};
#endif // GRAPH_STATE_H