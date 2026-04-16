#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include <string>
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "GraphState.h"
#include "HashMap.h"
#include "complexity.h"
#include "queue.h"

class CampusGraph {
private:
    LocationManager locManager; // Gives an index to each location; provides (index → name) access in O(1)
    AdjacencyList adjList; // Representation for graph
    GraphState state; // Algorithm state object to facilitate BFS
    HashMap map; // Provides (name → index) search in O(n)
    Complexity comp_GraphConstruct, comp_BFStraverse, comp_ShortestReconst, comp_Search;
    // Complexity trackers for graph construction, BFS traversal, shortest path reconstruction, and aggregate searches, respectively
    int n_edges, n_vertices; // # of edges and # of vertices for big-O complexity appraisal

    Vector<std::string> reconstructPath(int to_id, int from_id); // Reconstructing shortest path between 2 points in O(V)
public:
    CampusGraph();
    void addLocation(const std::string& name, int level = 0, const std::string& type = "general");
    void addEdge(const std::string& from, const std::string& to, int weight = 1); // Adds a new edge if not already present
        // Getters for level and type
    int getLocationLevel(const std::string& name) const;
    std::string getLocationType(const std::string& name) const; 
    bool hasLocation(const std::string& name); // Checks if location exists
    void displayGraph() const; // Prints graph to console
    // Shortest path via BFS if 'to' is given; all reachable locations via full BFS if 'to' is empty
    Vector<std::string> BFS(const std::string& from, const std::string& to = ""); 
    int getDist(std::string location) const; // Returns the distance 'location' is away from the source vertex
    void comp_report(int type) const; // Comprehensive complexity report
    void reset_comp(); // Resets BFS and shortest path complexity trackers for new BFS queries
};

#endif // CAMPUS_GRAPH_H