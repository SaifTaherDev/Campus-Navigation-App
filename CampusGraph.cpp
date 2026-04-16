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

void CampusGraph::addLocation(const std::string& name, int level, const std::string& type)
{
    if (hasLocation(name)){
        return;
    }

    int id = locManager.addLocation(name, level, type);
    comp_GraphConstruct.countOperation();
    n_vertices++;

    map.insert(name, id);
    comp_GraphConstruct.countOperation();

    int op_count = std::max(locManager.size() - adjList.getSize(), 0) + std::max(locManager.size() - state.getSize(), 0);

    adjList.expandIfNeeded(locManager.size());
    state.expandIfNeeded(locManager.size());
    comp_GraphConstruct.countOperation(op_count);
}

void CampusGraph::addEdge(const std::string& from, const std::string& to, int weight)
{
    if (!hasLocation(from))
        addLocation(from);
    if (!hasLocation(to))
        addLocation(to);

    int from_index = map.search(from);
    int to_index = map.search(to);

    comp_Search.countOperation(2);

    // Auto-tag cross-level edges as "stairs"
    bool crossLevel = locManager.isCrossLevel(from_index, to_index);
    std::string edgeLabel = crossLevel ? "stairs" : "hallway";

    if (adjList.addEdge(from_index, to_index, weight, edgeLabel)) 
    {
        adjList.addEdge(to_index, from_index, weight, edgeLabel);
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
int CampusGraph::getLocationLevel(const std::string& name) const
{
    if (!hasLocation(name)) {
        throw std::runtime_error("Location not found: " + name);
    }
    int id = map.search(name);
    return locManager.getLocationLevel(id);
}

std::string CampusGraph::getLocationType(const std::string& name) const
{
    if (!hasLocation(name)) {
        throw std::runtime_error("Location not found: " + name);
    }
    int id = map.search(name);
    return locManager.getLocationType(id);
}
Vector<std::string> CampusGraph::BFS(const std::string& from, const std::string& to)
{
    // Check if locations are valid first

    if (!hasLocation(from) || (!to.empty() && !hasLocation(to)))
    {
        std::cout << "One or both of the locations do not exist in the map.\n";
        return Vector<std::string>(); // Return an empty Vector if either location is not found
    }

    int from_id = map.search(from);
    int to_id;
    if (to.empty())
    {
        // Reachability mode (no destination, setting to_id to -1)
        to_id = -1;
        comp_Search.countOperation(); // Only 1 search operation (from)
    }
    else
    {
        // Shortest Path mode
        to_id = map.search(to);
        comp_Search.countOperation(2); // 2 search operations (from & to)
    }

    // Check if path is a self-loop (only if in shortest path mod )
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
    Vector<std::string> reachable; // Only used in reachability mode

    while(!Q.isEmpty())
    {
        u = Q.dequeueFront();
        
        // If in ShortestPathMode, terminate search in the event of reaching the target
        if (!to.empty() && u == to_id) 
            return reconstructPath(to_id, from_id);

        // If reachability mode, collect every visited node except the source
        if (to.empty() && u != from_id)
            reachable.push_back(locManager.getLocationName(u));

        // Explore neighbours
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

    // If reachability mode, we return all the reachable nodes
    if (to.empty())
        return reachable;

    // Otherwise, this will only execute if no path was found; returns an empy Vector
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
