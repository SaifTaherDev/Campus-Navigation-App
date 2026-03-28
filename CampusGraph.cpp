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
    // Checking if the loc already exists using the HashMap.
    // The Hashmap is our source of truth for name to ID lookup.
    if (map.contains(name)){
        return;
    }

    // We then add the loc to LocationManger, assigning a 
    // new ID based on the insertion order.
    int id = locManager.addLocation(name);

    // Storing the mapping
    map.insert(name, id);

    // Expanding to make sure that the graph can store the
    // new loc
    adjList.expandIfNeeded(locManager.size());
    state.expandIfNeeded(locManager.size());
}

void CampusGraph::addEdge(const std::string& from, const std::string& to, int weight = 1)
{
    
}

bool CampusGraph::hasLocation(const std::string& name) const
{
    // We just use the HashMap. O(1).
    return map.contains(name);
}

void CampusGraph::displayGraph() const
{
    
}