# Campus Navigation Lite: The Initial Project Plan

## The Problem

- Navigating a university campus can be confusing, especially for new students and visitors unfamiliar with the campus.
- Thus, there is a need for a simple system that models the campus as a network of locations and paths.
- This system should answer questions like:
  - "How do I get from the Library to *Place*?"
  - "What buildings can I reach from here?"
## Our Proposed Solution

- We model the campus as an *undirected weighted graph*:
  - Locations are represented as vertices.
  - Paths between locations are represented as edges, each carrying a weight.
  -  We plan on the system providing:
  1. Reachability queries: Finds all locations reachable from a given starting point using BFS.
  2. Shortest path computation:  Finds the shortest route between two locations (unweighted via BFS; weighted via Dijkstra's algorithm as an extension).
  3. Graph display: Prints the campus map in a clear adjacency-list format.
- 'Challenge' Features that we later plan on adding
	-  Interactive map where the user can move around
	- "Best match" search functionality via which the user can look up location names
	- Shortest path between the user's current location and the selected location from the search result
	- An ETA for the user similar to that of Google Maps
## System Overview (Input → Processing → Output)

### Input
- The campus map (locations and paths with weights) is predefined in the system.
- The user enters:
  - A source location name (the 'from')
  - A destination location name (the 'to')
### Processing
1. **LocationManager** stores location names and assigns each one a numeric ID.
2. **HashMap** maps location names → numeric IDs for fast lookup (O(1))
3. **AdjacencyList** stores graph connections between location IDs (edges with weights).
4. **GraphState** tracks `visited[]`, `parent[]`, and `distance[]` arrays needed during traversal.
5. **Queue** (doubly-linked list) provides FIFO support for BFS traversal.
6. **BFS / Dijkstra** runs on the graph to find reachable locations and shortest paths.
7. **Path reconstruction** uses the `parent[]` array to trace the route back from destination to source.

### Output
- **On startup:**
    - The full campus graph is displayed in adjacency-list format so the user can see all locations and connections.
- **After the user enters source and destination:**
    - Shortest path between the two locations
    - The total path length (from the `distance[]` array in GraphState)
    - List of all reachable locations from the source
    - BFS traversal order
## Data Structures and Their Roles

- **Vector**: Our implementation of `std::vector`; used internally.
- **LocationManager**: Stores location names and assigns numeric IDs on insertions.
- **HashMap** : Maps location name → location ID using hash function with chaining for collision resolution.
- **AdjacencyList**: Stores directed edges between location IDs (with weights); undirected behavior is handled by CampusGraph adding edges in both directions
- **GraphState** : Holds `visited[]`, `parent[]`, and `distance[]` arrays for traversal
- **Queue**:  For BFS traversal (implemented using doubly-linked list)

## How Our Data Structures Connect (CampusGraph)

```cpp
class CampusGraph {
private:
    LocationManager locManager;
    AdjacencyList adjList;
    GraphState state;
    HashMap map;
    Complexity comp_GraphConstruct, comp_BFStraverse, comp_ShortestReconst, comp_Search;
    int n_edges, n_vertices;
public:
    CampusGraph();
    void addLocation(const std::string& name);
    void addEdge(const std::string& from, const std::string& to, int weight = 1);
    bool hasLocation(const std::string& name);
    void displayGraph() const;
    Vector<std::string> findShortestPath(const std::string& from, const std::string& to);
    Vector<std::string> reconstructPath(int to_id, int from_id);
    void comp_report(int type) const;
    void reset_comp();
};
```
