#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include "LocationManager.h"
#include "AdjacencyList.h"
#include "GraphState.h"
#include "HashMap.h"

class CampusGraph {
private:
    LocationManager locManager;
    AdjacencyList adjList;
    GraphState state;
    HashMap map;
public:
    CampusGraph();
    void addLocation(const std::string& name);
    void addEdge(const std::string& from, const std::string& to, int weight = 1);
    bool hasLocation(const std::string& name) const;
    void displayGraph() const;
};

#endif // CAMPUS_GRAPH_H