#include "CampusGraph.h"

CampusGraph::CampusGraph()
{
    locManager = LocationManager();
    adjList = AdjacencyList();
    state = GraphState();
    map = HashMap();
}

void CampusGraph::addLocation(const std::string& name)
{

}

void CampusGraph::addEdge(const std::string& from, const std::string& to, int weight = 1)
{
    
}

bool CampusGraph::hasLocation(const std::string& name) const
{
    
}

void CampusGraph::displayGraph() const
{
    
}