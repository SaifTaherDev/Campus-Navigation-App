#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include <string>
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "GraphState.h"
#include "HashMap.h"
#include "Complexity.h"
#include "Queue.h"
#include "MinHeap.h"
#include "PathCache.h"

class CampusGraph {
    private:
        LocationManager locManager; // Gives an index to each location; provides (index → name) access in O(1)
        AdjacencyList adjList; // Representation for graph
        GraphState state; // Algorithm state object to facilitate BFS
        HashMap map; // Provides (name → index) search in O(n)
        // Complexity trackers for graph construction, BFS traversal, Dijkstra Traversal, shortest path reconstruction, and aggregate searches, respectively
        Complexity comp_GraphConstruct, comp_BFStraverse, comp_DijkstraTraverse, comp_ShortestReconst;
        mutable Complexity comp_Search;
        int n_edges, n_vertices; // # of edges and # of vertices for big-O complexity appraisal
        PathCache pathCache; // Caches computed shortest paths; invalidated on graph mutation
        Vector<std::string> reconstructPath(int to_id, int from_id); // Reconstructing shortest path between 2 points in O(V)
        Vector<int> buildNodeDistances(const Vector<std::string>& path) const; // Builds cumulative distances for PathCache sub-path storage

    public:
        CampusGraph();
        void addLocation(const std::string& name, const std::string& type = "", const std::string& section = "", const std::string& code = "", int level = 0); // Adds a new location if not already present
        void addEdge(const std::string& from, const std::string& to, int weight = -1); // Adds a new edge if not already present; weight is auto-computed if not given
        bool hasLocation(const std::string& name) const; // Checks if location exists
        void displayGraph() const; // Prints graph to console
        void dumpNodesToFile(const std::string& filename) const; // Writes all node data to file (Just for testing/demo purposes; does not contribute to core functionality)
        // Shortest path via BFS if 'to' is given; all reachable locations via full BFS if 'to' is empty
        Vector<std::string> BFS(const std::string& from, const std::string& to = "");
        int getDist(std::string location) const; // Returns the distance 'location' is away from the source vertex
        int getLocationLevel(const std::string& name) const; // Returns the level of the specified location
        std::string getLocationType(const std::string& name) const; // Returns the type of the specified location
        void comp_report(int type) const; // Comprehensive complexity report
        void reset_comp(); // Resets BFS and shortest path complexity trackers for new BFS queries
        Vector<std::string> dijkstra(const std::string& from, const std::string& to); // Returns the shortest path between 'from' and 'to' using Dijkstra's algorithm in O((V + E) log V)
        int getCacheSize() const { return pathCache.size(); } // Returns how many paths are currently stored in the cache
};

#endif
