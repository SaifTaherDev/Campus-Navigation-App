#include <iostream>
#include "CampusGraph.h"
#include "Queue.h"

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

void CampusGraph::addEdge(const std::string& from, const std::string& to, int weight)
{
    if (!hasLocation(from)) addLocation(from);
    if (!hasLocation(to)) addLocation(to);

    int from_index = map.search(from);
    int to_index = map.search(to);

    adjList.addEdge(from_index, to_index, weight);
    adjList.addEdge(to_index, from_index, weight);
}

bool CampusGraph::hasLocation(const std::string& name) const
{
    // We just use the HashMap. O(1).
    return map.contains(name);
}

void CampusGraph::displayGraph() const
{
    adjList.display();
    std::cout << '\n';
}

Vector<std::string> CampusGraph::findShortestPath(const std::string& from, const std::string& to)
{
    // Check if locations are valid first
    if (!hasLocation(from) || !hasLocation(to))
    {
        std::cout << "Locations do not exist in the map.\n";
        return Vector<std::string>(); // Return an empty vector if either location is not found
    }

    int from_id = map.search(from);
    int to_id = map.search(to);

    // Check if path is a self-loop
    if (from_id == to_id)
    {
        std::cout << "You are attempting to travel to your current location.\n";
        return Vector<std::string>(); // Return an empty vector if from == to
    }

    state.resetAll(); // Reset graph state before executing new search

    Queue Q;

    state.markVisited(from_id);
    state.setDistance(from_id, 0);
    state.setParent(from_id, -1); // Distance from self should be 0, from parent should be -1
    Q.enqueueRear(from_id);

    int u, v;
    Vector<Edge> neighbors;

    while(!Q.isEmpty())
    {
        u = Q.dequeueFront();
        
        // Terminate search in the event of reaching the target
        if (u == to_id) return reconstructPath(to_id, from_id);

        // Otherwise, explore neighbours
        neighbors = adjList.getNeighbors(u);
        for (int i = 0; i < neighbors.getSize(); i++)
        {
            v = neighbors[i].getTo();

            // BFS for now; distance is naïve step count

            if (!state.isVisited(v))
            {
                state.markVisited(v);
                state.setParent(v, u);
                state.setDistance(v, state.getDistance(u) + 1);
                Q.enqueueRear(v);
            }
        }
    }

    // This will only execute if no path was found

    return Vector<std::string>();
}

Vector<std::string> CampusGraph::reconstructPath(int to_id, int from_id)
{
    Vector<std::string> path;
    int current = to_id;

    // Walk backwards from destination to origin via the chain of parents

    while (current != -1)
    {
        path.push_back(locManager.getLocationName(current));
        current = state.getParent(current);
    }

    // Finally, reverse the vector to return the path in the correct order
    int p_len = path.getSize();
    Vector<std::string> reversed(p_len);

    for (int i = 0; i < p_len; i++)
        reversed[i] = path[p_len - 1 - i];

    return reversed;
}