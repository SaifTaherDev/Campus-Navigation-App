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


        // For Path Cache
        // Caches the computed shortest paths. Gets invalidated on graph mutation/change.
        PathCache pathCache; 
        // Reconstructs shortest path between 2 points in O(V) used for BFS and Djkstra
        Vector<std::string> reconstructPath(int to_id, int from_id);
        // Builds the cumulative distance at each node in a path.
        // Used by PathCache so cached sub-paths still get the correct distances.
        Vector<int> buildNodeDistances(const Vector<std::string>& path) const;

    public:
        CampusGraph();

        // Adding a location only if it is not already in the graph.
        void addLocation(const std::string& name, int level = 0, const std::string& type = "general");

        // Adding an undirected weighted edge between two locations.
        void addEdge(const std::string& from, const std::string& to, int weight = 1);

        int getLocationLevel(const std::string& name) const;
        std::string getLocationType(const std::string& name) const;

        // Checking whether a location already exists in the graph.
        bool hasLocation(const std::string& name) const;

        // Printing the graph as an adjacency list.
        void displayGraph() const;

        // Shortest path via BFS if 'to' is given; all reachable locations via full BFS if 'to' is empty
        Vector<std::string> BFS(const std::string& from, const std::string& to = "");

        // Runs Dijkstra to get the shortest path by total walking distance.
        // --> Uses a min-heap and lazy deletion so no need for decrease-key. See README for logic behind that choice.
        // --> Checks the cache first before running the algo again.
        Vector<std::string> dijkstra(const std::string& from, const std::string& to);

        // Returns the distance 'location' is away from the source vertex
        int getDist(std::string location) const;

        // Comprehensive complexity report
        void comp_report(int type) const;

        // Resets BFS and shortest path complexity trackers for new BFS queries
        void reset_comp();

        // Returns how many paths are currently stored in the cache.
        int getCacheSize() const {
            return pathCache.size();
        }
};

#endif
