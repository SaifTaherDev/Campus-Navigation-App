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

Below is the System Overview Diagram.  Please note that all components are orchestrated by CampusGraph.

To download an SVG of the Diagram, please go here: https://drive.google.com/file/d/1W-18caM3dFMweyMqIG_uPylF1jceO2LU/view?usp=drive_link.

```mermaid
%% Top Down
flowchart TD 
    %% User picks one of two query types
    Input["User Input:<br/>1 - Source and Destination names<br/>2 - Find reachable locations from source"]

    subgraph CampusGraph["CampusGraph"]
        %% CampusGraph is from top to bottom
        direction TB 

        %% Phase 1: Converting loc names to numeric IDs and vice versa
        subgraph NameRes["Name Resolution"]
            %% Left to Right
            direction LR 
            HM["HashMap<br/>(name to ID)"]
            LM["LocationManager<br/>(ID to name)"]
            HM <-- "ID sync" --> LM
        end

        %% Phase 2: BFS explores the graph using a queue-driven loop
        subgraph BFSEngine["BFS Traversal Engine"]
            direction TB
            AL["AdjacencyList<br/>(Edges with Weights)"]
            GS["GraphState<br/>(visited / parent / distance)"]
            Q["Queue<br/>(Doubly-linked list FIFO)"]
            Q -- "dequeue, get neighbors" --> AL
            AL -- "check / update" --> GS
            GS -- "enqueue unvisited" --> Q
        end

        %% Phase 3: building the final path or collecting reachable nodes
        subgraph OutputGen["Output Generation"]
            direction LR
            RP["1 - reconstructPath<br/>(traces the parent chain)"]
            RL["2 - BFS reachability mode<br/>(collects all visited nodes)"]
            CO["Complexity<br/>(used internally for dev diagnostics)"]
        end

        %% How the Data flows between the phases in CampusGraph
        NameRes -- "resolved IDs" --> BFSEngine
        BFSEngine -- "parent array /<br/>visited nodes" --> OutputGen
    end

    %% The final output that gets shown to the user
    Output["Output:<br/>1 - Shortest path and distance<br/>2 - All reachable locations from source"]
    
    %% Vector is our custom dynamic array used internally by
    %% HashMap, LocationManager, AdjacencyList, and GraphState
    Vector["Vector: <br/>(Our custom dynamic array)<br/>- Underpins HashMap, LocationManager, AdjacencyList, and GraphState"]

    %% The Overall flow
    Input --> CampusGraph
    CampusGraph --> Output
    Vector -. "used internally by" .-> CampusGraph
```

Note that
   - **1 - reconstructPath**: walks backwards through the parent[] array to build the shortest path, paired with the total path length from GraphState's distance[] array.
   - **2 - BFS reachability mode**: when no destination is given, BFS runs to completion and collects all visited nodes.
   - Both modes are handled by a single BFS() function. If a destination is provided, it runs the shortest path with early termination. If no destination is provided, it runs in reachability mode.
   - Complexity is used internally during development to track operation counts (node visits, edge traversals) across all phases, so that we can verify that the actual runtime behavior matches the theoretical Big-O targets. The user does not see it as part of his/her output.

## Data Structures and Their Roles

- **Vector**: Our implementation of `std::vector`; used internally.
- **LocationManager**: Stores location names and assigns numeric IDs on insertions.
- **HashMap** : Maps location name → location ID using hash function with chaining for collision resolution.
- **AdjacencyList**: Stores directed edges between location IDs (with weights); undirected behavior is handled by CampusGraph adding edges in both directions
- **GraphState** : Holds `visited[]`, `parent[]`, and `distance[]` arrays for traversal
- **Queue**:  For BFS traversal (implemented using doubly-linked list)
- **Complexity** : Its main aim aim is to track the algorithm operations to demonstrate actual time complexity. It is used with BFS and shortest path algorithms.
## How Our Data Structures Connect (CampusGraph)

## Why We Used a Binary Min-Heap with Lazy Deletion

For Dijkstra’s algorithm, we used a binary min-heap with lazy deletion instead of a Fibonacci heap.

On paper, Fibonacci heaps have a better theoretical complexity. Their main advantage is that `decrease-key` takes \(O(1)\) amortized time instead of \(O(\log V)\). Since Dijkstra may update distances many times while relaxing edges, this gives Fibonacci heap Dijkstra a theoretical complexity of:

\[
O(V \log V + E)
\]

instead of the binary heap version, which is usually:

\[
O((V + E)\log V)
\]

This matters more when the graph is dense. For example, if a floor has many rooms and many direct paths between them, the number of edges can grow close to \(V^2\). With 20 rooms, a fully connected floor could have:

\[
\frac{20(20-1)}{2} = 190
\]

edges on that floor alone. So, in theory, Fibonacci heaps look attractive when \(E\) becomes much larger than \(V\).

However, the better asymptotic complexity does not always translate into faster performance in practice. Lewis (2023), in *A Comparison of Dijkstra's Algorithm Using Fibonacci Heaps, Binary Heaps, and Self-Balancing Binary Trees*, compares several Dijkstra implementations and notes that the fastest method is not always the one with the lowest asymptotic complexity. The paper supports this with empirical results across different graph types.  
Link: https://arxiv.org/abs/2303.10034

A major reason for this is how the heap is stored in memory. A binary heap is stored as a flat array, which makes it simple and cache-friendly. When the CPU loads part of the array into cache, nearby elements are likely to be loaded too, making later accesses faster. A Fibonacci heap, on the other hand, is made of separate nodes connected by pointers. These nodes may be scattered in memory, so following pointers can cause more cache misses. Larkin, Sen, and Tarjan (2014), in *A Back-to-Basics Empirical Study of Priority Queues*, found that L1 cache miss rate is strongly correlated with wall-clock time in priority queue implementations.  
Link: https://arxiv.org/abs/1403.0252

There is also a code complexity issue. Fibonacci heaps are much harder to implement correctly, especially compared to a binary heap. Since this project already uses custom data structures, keeping Dijkstra understandable and reliable was more important than using a more complicated structure for a theoretical gain that may not appear at our scale.

Within binary heaps, we also chose lazy deletion instead of implementing a full `decrease-key` operation. With proper `decrease-key`, whenever we find a better distance to a node, we would need to find that node inside the heap and update its value. That means the heap would need an extra lookup table tracking where each node currently sits in the heap array. Every swap inside the heap would then also need to update that lookup table.

Lazy deletion avoids this. When Dijkstra finds a better distance, we simply push the new distance into the heap and leave the older entry there. Later, if the old entry is popped, we check whether that node was already finalized. If it was, we skip it.

In other words, lazy deletion trades a small amount of extra heap storage for a much simpler implementation. Instead of modifying an old heap entry in place, we allow the heap to temporarily contain both the old distance and the improved distance for the same node. Because the heap always removes the smallest distance first, the better entry will be processed before the outdated one. When the outdated entry appears later, Dijkstra can recognize that the node has already been finalized and ignore it.

This makes the implementation much simpler. The heap may contain extra old entries, but for our campus graph this is not a serious memory issue. The result is still efficient, easier to debug, and more appropriate for the scope of this project.

```cpp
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
    void addLocation(const std::string& name); // Adds a new location if not already present 
    void addEdge(const std::string& from, const std::string& to, int weight = 1); // Adds a new edge if not already present 
    bool hasLocation(const std::string& name); // Checks if location exists
    void displayGraph() const; // Prints graph to console
    // Shortest path via BFS if 'to' is given; all reachable locations via full BFS if 'to' is empty
    Vector<std::string> BFS(const std::string& from, const std::string& to = ""); 
    int getDist(std::string location) const; // Returns the distance 'location' is away from the source vertex
    void comp_report(int type) const; // Comprehensive complexity report
    void reset_comp(); // Resets BFS and shortest path complexity trackers for new BFS queries
};

```
## How to compile the program from the command line:
```cpp
g++ -g AdjacencyList.cpp CampusGraph.cpp Complexity.cpp GraphState.cpp LevDist.cpp LocationManager.cpp Queue.cpp main.cpp -o main.exe
```
