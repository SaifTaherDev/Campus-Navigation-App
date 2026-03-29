#include <iostream>
#include "CampusGraph.h"

CampusGraph::CampusGraph()
{
    locManager = LocationManager();
    adjList = AdjacencyList();
    state = GraphState();
    map = HashMap();
    comp_GraphConstruct = comp_BFStraverse = comp_ShortestReconst = comp_Search = Complexity();
    n_vertices = n_edges = 0;
}

void CampusGraph::addLocation(const std::string& name)
{
    // Checking if the loc already exists using the HashMap.
    // The Hashmap is our source of truth for name to ID lookup.
    
    if (hasLocation(name)){
        return;
    }

    // We then add the loc to LocationManger, assigning a 
    // new ID based on the insertion order.
    int id = locManager.addLocation(name);
    comp_GraphConstruct.countOperation();
    n_vertices++;

    // Storing the mapping
    map.insert(name, id);
    comp_GraphConstruct.countOperation();

    // Expanding to make sure that the graph can store the
    // new loc
    int op_count = std::max(locManager.size() - adjList.getSize(), 0) + std::max(locManager.size() - state.getSize(), 0);

    adjList.expandIfNeeded(locManager.size());
    state.expandIfNeeded(locManager.size());
    // Tracking # of total operations necessary to expand both 'adjList' and 'state'
    comp_GraphConstruct.countOperation(op_count);
}

void CampusGraph::addEdge(const std::string& from, const std::string& to, int weight)
{
    // Adds locations first if they do not already exist
    if (!hasLocation(from))
        addLocation(from);
    if (!hasLocation(to))
        addLocation(to);

    // Retrieve location IDs
    int from_index = map.search(from);
    int to_index = map.search(to);

    comp_Search.countOperation(2);

    // Checks if edges existed before in adjList before adding them to insure proper complexity tracking
    if (adjList.addEdge(from_index, to_index, weight)) 
    {
        adjList.addEdge(to_index, from_index, weight);
        n_edges++;
        comp_GraphConstruct.countOperation(2);
    }
}

bool CampusGraph::hasLocation(const std::string& name)
{
    // We just use the HashMap. O(1).
    comp_Search.countOperation();
    return map.contains(name);
}

void CampusGraph::displayGraph() const
{
    // Identical to displaying the adjacency list; no further work needed
    adjList.display();
    std::cout << '\n';
}

Vector<std::string> CampusGraph::findShortestPath(const std::string& from, const std::string& to)
{
    // Check if locations are valid first

    if (!hasLocation(from) || !hasLocation(to))
    {
        std::cout << "One or both of the locations do not exist in the map.\n";
        return Vector<std::string>(); // Return an empty Vector if either location is not found
    }

    int from_id = map.search(from);
    int to_id = map.search(to);
    comp_Search.countOperation(2);

    // Check if path is a self-loop
    if (from_id == to_id)
    {
        std::cout << "You are attempting to travel to your current location.\n";
        return Vector<std::string>(); // Return an empty vector if from == to
    }

    state.resetAll(); // Reset graph state before executing new search

    Queue Q;

    state.markVisited(from_id); // We start with source so it is visited
    state.setDistance(from_id, 0); // Distance from self should be 0
    state.setParent(from_id, -1); // Parent of source should be -1 (source is parentless)
    Q.enqueueRear(from_id); // Add source to BFS queue
    comp_BFStraverse.countNodeVisit();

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
            comp_BFStraverse.countEdgeTraversal();
            // BFS for now; distance is naïve step count

            if (!state.isVisited(v))
            {
                state.markVisited(v); // V has been visited
                state.setParent(v, u); // Parent of V is U
                state.setDistance(v, state.getDistance(u) + 1); // Distance of V from source = Distance of U + 1, since they are neighbors
                Q.enqueueRear(v); // Add V to queue
                comp_BFStraverse.countNodeVisit();
            }
        }
    }

    // This will only execute if no path was found; returns an empy Vector
    return Vector<std::string>();
}

// Adapted from findShortestPath: Same BFS logic but without a destination, 
// no early termination, and collects all reachable nodes instead of reconstructing a path
// Gets all reachable locations. Not just neighbors.
Vector<std::string> CampusGraph::getReachableLocations(const std::string& from)
{
    // Check if location is valid first 
    if (!hasLocation(from))
    {
        std::cout << "Location does not exist in the map.\n";
        return Vector<std::string>(); // Return an empty Vector if location is not found
    }

    int from_id = map.search(from);
    comp_Search.countOperation();

    // No need to check for self-loop since there is no destination

    state.resetAll(); // Reset graph state before executing new search

    Queue Q;

    state.markVisited(from_id); // We start with source so it is visited
    state.setDistance(from_id, 0); // Distance from self should be 0
    state.setParent(from_id, -1); // Parent of source should be -1 (source is parentless)
    Q.enqueueRear(from_id); // Add source to BFS queue
    comp_BFStraverse.countNodeVisit();

    int u, v;
    Vector<Edge> neighbors;

    // This vector will hold all reachable location names in BFS traversal order
    Vector<std::string> reachable;

    while(!Q.isEmpty())
    {
        u = Q.dequeueFront();
        
        // No early termination here. We don't stop at a target.

        // Collect the current node's name into the result (skip the source itself)
        if (u != from_id)
            reachable.push_back(locManager.getLocationName(u));

        // Otherwise, explore neighbours (same as findShortestPath)
        neighbors = adjList.getNeighbors(u);
        for (int i = 0; i < neighbors.getSize(); i++)
        {
            v = neighbors[i].getTo();
            comp_BFStraverse.countEdgeTraversal();

            if (!state.isVisited(v))
            {
                state.markVisited(v); // V has been visited
                state.setParent(v, u); // Parent of V is U
                state.setDistance(v, state.getDistance(u) + 1); // Distance of V from source = Distance of U + 1, since they are neighbors
                Q.enqueueRear(v); // Add V to queue
                comp_BFStraverse.countNodeVisit();
            }
        }
    }

    // We now return all nodes BFS was able to reach from 'from'
    return reachable;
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
        comp_Search.countOperation();
        comp_ShortestReconst.countOperation();
    }

    // Finally, reverse the vector to return the path in the correct order
    int p_len = path.getSize();
    Vector<std::string> reversed(p_len);

    for (int i = 0; i < p_len; i++)
    {
        comp_ShortestReconst.countOperation();
        reversed[i] = path[p_len - 1 - i];
    }   

    return reversed;
}

// Returns the distance 'id' is away from the source vertex
int CampusGraph::getDist(std::string location) const
{
    return state.getDistance(map.search(location));
}

// Prints a comprehensive complexity report about either: graph construction, BFS traversal,
// shortest path reconstruction, or aggregate searches. The type of report is dictated by the 'type' parameter.
// Complexity targets:
// Graph construction (type = 0): O(V + E)
// BFS traversal (type = 1): O(V + E)
// Shortest path reconstruction (type = 2): O(V)
void CampusGraph::comp_report(int type) const
{
    switch (type)
    {
        case 0:
        std::cout << "\nGraph Construction Complexity Report:\n\n";
        std::cout << "# of operations: " << comp_GraphConstruct.getOperations() << "\n";
        std::cout << "Number of vertices in graph: " << n_vertices << '\n';
        std::cout << "Number of edges in graph: " << n_edges << "\n\n";
        break;

        case 1:
        std::cout << "\nBFS Traversal Complexity Report:\n\n";
        std::cout << "# of node visits: " << comp_BFStraverse.getNodeVisits() << '\n';
        std::cout << "# of edge traversals: " << comp_BFStraverse.getEdgeTraversals() << "\n";
        break;

        case 2:
        std::cout << "\nShortest path Reconstruction Complexity Report:\n\n";
        std::cout << "# of operations: " << comp_ShortestReconst.getOperations() << "\n";
        break;

        case 3:
        std::cout << "\nSearch Aggregate Complexity Report:\n\n";
        std::cout << "# of searches: " << comp_Search.getOperations() << "\n";
        break;
    }
}

// Resets complexity trackers for BFS traversal and shortest path reconstruction to 
// allow for proper tracking of new BFS traversal queries 
void CampusGraph::reset_comp()
{
    comp_BFStraverse.reset();
    comp_ShortestReconst.reset();
}
