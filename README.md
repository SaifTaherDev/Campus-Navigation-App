# Campus Navigation Lite: The Initial Project Plan

## The Problem

- Navigating a university campus can be confusing, especially for new students and visitors unfamiliar with the campus.
- Thus, there is a need for a simple system that models the campus as a network of locations and paths.
- This system should answer questions like:
  - "How do I get from the Library to *Place*?"
  - "What buildings can I reach from here?"
## Our Proposed Solution

- We model the campus as an *undirected weighted graph*:
  - Locations are represented as vertices, each carrying a name, room code, floor level, type, and section.
  - Paths between locations are represented as edges, each carrying a walking distance in meters and a label (e.g. `"stairs"` for cross-level connections).
  - The current implementation focuses on the SSE building.
  - The system provides:
  1. Reachability queries: Finds all locations reachable from a given starting point using BFS.
  2. Shortest path computation: Finds the shortest route between two locations, either unweighted (hop-count) via BFS, or weighted (walking distance in meters) via Dijkstra's algorithm.
  3. Path caching: Previously computed shortest paths, and all of their sub-paths, are stored and reused on repeat queries without re-running any algorithm.
  4. Graph display: Prints the campus map in a clear adjacency-list format.
  5. Web interface: A browser-based interactive map for querying and visualising the campus graph.
  6. HTTP server: A C++ backend that serves the web interface and exposes the graph and algorithm results as a JSON API.

## System Overview (Input → Processing → Output)

Below is the System Overview Diagram. Please note that all components are orchestrated by CampusGraph.

To download an SVG of the Diagram, please go here: https://drive.google.com/file/d/1W-18caM3dFMweyMqIG_uPylF1jceO2LU/view?usp=sharing.

```mermaid
%% Top Down
flowchart TD

    Browser["Browser / Web UI"]
    Server["HTTP Server"]

    subgraph CampusGraph["CampusGraph"]
        direction TB

        %% Phase 1: name ↔ ID resolution
        subgraph NameRes["Name Resolution"]
            direction LR
            HM["HashMap<br/>(name → ID, O(n) chain scan)"]
            LM["LocationManager<br/>(ID → GraphNode, O(1))<br/>name · code · level · type · section"]
            HM <-- "ID sync" --> LM
        end

        %% Path cache sits between resolution and the traversal engines
        PC["PathCache<br/>(from|to → full path + all sub-paths)<br/>invalidated on addEdge / addLocation"]

        %% Phase 2a: BFS
        subgraph BFSEngine["BFS Traversal Engine"]
            direction TB
            Q["Queue<br/>(doubly-linked FIFO)"]
            AL_B["AdjacencyList<br/>(Edge: to · weight · label)"]
            GS_B["GraphState<br/>(visited / parent / distance)"]
            Q -- "dequeue, get neighbors" --> AL_B
            AL_B -- "check / update" --> GS_B
            GS_B -- "enqueue unvisited" --> Q
        end

        %% Phase 2b: Dijkstra
        subgraph DijkstraEngine["Dijkstra Traversal Engine"]
            direction TB
            MH["MinHeap<br/>(binary array heap · lazy deletion)"]
            AL_D["AdjacencyList<br/>(Edge: to · weight · label)"]
            GS_D["GraphState<br/>(visited / parent / distance)"]
            MH -- "popMin, get neighbors" --> AL_D
            AL_D -- "relax / update" --> GS_D
            GS_D -- "push improved distances" --> MH
        end

        %% Phase 3: build the result from the traversal state
        subgraph OutputGen["Output Generation"]
            direction LR
            RP["1 · reconstructPath<br/>(traces parent chain, O(V))"]
            RL["2 · reachability mode<br/>(collects all visited nodes)"]
            CO["Complexity<br/>(node visits · edge traversals<br/>per query, dev diagnostics)"]
        end

        %% Data flow inside CampusGraph
        NameRes -- "resolved IDs" --> PC
        PC -- "cache miss" --> BFSEngine
        PC -- "cache miss" --> DijkstraEngine
        BFSEngine -- "parent array / visited nodes" --> OutputGen
        DijkstraEngine -- "parent array / visited nodes" --> OutputGen
        OutputGen -- "store result + sub-paths" --> PC
    end

    %% Vector underpins all DS
    Vector["Vector<br/>(custom dynamic array)<br/>underpins HashMap · LocationManager · AdjacencyList<br/>GraphState · PathCache · MinHeap"]

    %% Overall flow
    Browser <-- "fetch() / JSON" --> Server
    Server --> CampusGraph
    CampusGraph --> Server
    Vector -. "used internally by" .-> CampusGraph
```

Note that
   - **BFS uses a Queue; Dijkstra uses a MinHeap**: the two engines are structurally identical in their loop, each driving its own `AdjacencyList` and `GraphState`. BFS optimises for hop-count (unweighted); Dijkstra optimises for walking distance in meters.
   - **PathCache wraps both algorithms**: before either BFS or Dijkstra runs, `CampusGraph` checks the cache. On a hit the stored path is returned immediately. On a miss the algorithm runs, and the result (plus every intermediate sub-path, since every sub-path of a shortest path is itself a shortest path) is stored before returning. The cache is invalidated whenever the graph is mutated (`addEdge` or `addLocation`).
   - **1 · reconstructPath**: walks backwards through the `parent[]` array to build the shortest path, paired with the total path length from `GraphState`'s `distance[]` array.
   - **2 · BFS reachability mode**: when no destination is given, BFS runs to completion and collects all visited nodes.
   - Both modes are handled by a single `BFS()` function. If a destination is provided it runs with early termination; otherwise it runs in reachability mode.
   - **Edge labeling and weight inference**: every edge is automatically labeled when added. If the two endpoints are on different floors it gets the label `"stairs"`; if they are on the same floor it gets `"hallway"`. Weights work the same way: if none is provided, staircase edges are given a fixed cost of 15, and same-floor edges are estimated from the room codes by taking the numeric difference between the two suffixes (e.g. `"P014"` to `"P017"` gives a weight of 3).
   - **Complexity** is used internally during development to track operation counts (node visits, edge traversals) across all phases, so we can verify that actual runtime behaviour matches the theoretical Big-O targets. The user does not see it as part of output.

## Data Structures and Their Roles

- **Vector**: Our implementation of `std::vector`; a heap-allocated dynamic array with amortized O(1) push. Used internally by every other data structure in the project.
- **GraphNode**: Represents a campus location. Each node carries a `name`, a `code` (room/building identifier, e.g. `"P147"`), a `level` (floor number), a `type` (e.g. `"building"`, `"gate"`, `"facility"`), and a `section` (department or area). This replaces the plain string that was previously stored.
- **LocationManager**: Stores a `Vector<GraphNode>` and assigns each location a sequential numeric ID on insertion. Provides O(1) lookup of any field (name, code, level, type, section) by ID, and an `isCrossLevel(id1, id2)` helper used by `addEdge` to auto-label staircase connections.
- **HashMap**: Maps location name → location ID using a hash function with chaining for collision resolution. Search is O(n) in the worst case due to chain scanning.
- **AdjacencyList**: Stores directed edges between location IDs. Each `Edge` carries a destination ID, a `weight` (walking distance), and a `label` (`"stairs"` for cross-level edges, `"hallway"` for same-floor edges). Undirected behaviour is achieved by `CampusGraph` inserting each edge in both directions.
- **GraphState**: Holds the `visited[]`, `parent[]`, and `distance[]` arrays that both BFS and Dijkstra write to during traversal. Shared between the two algorithms.
- **Queue**: FIFO frontier for BFS traversal, implemented as a doubly-linked list.
- **MinHeap**: A binary array-based min-heap storing `(distance, nodeID)` pairs. Used by Dijkstra with the lazy-deletion strategy: stale entries are left in the heap and skipped when popped. Supports `push` and `popMin` only; no `decrease-key` required.
- **PathCache**: Stores previously computed shortest paths keyed by a canonical `"from|to"` string. On a store, all intermediate sub-paths are extracted and cached as well (since every sub-path of a shortest path is itself a shortest path). Supports bidirectional lookup (automatically reverses the stored path if queried in the opposite direction). Invalidated in full whenever the graph is mutated.
- **Complexity**: Tracks node visits, edge traversals, and total operations per query phase. Used during development to verify that actual runtime behaviour matches theoretical Big-O targets.

## Why We Used a Binary Min-Heap with Lazy Deletion

For Dijkstra's algorithm, we used a binary min-heap with lazy deletion instead of a Fibonacci heap.

On paper, Fibonacci heaps have a better theoretical complexity. Their main advantage is that `decrease-key` takes $O(1)$ amortized time instead of $O(\log V)$. Since Dijkstra may update distances many times while relaxing edges, this gives Fibonacci heap Dijkstra a theoretical complexity of:

$$
O(V \log V + E)
$$

instead of the binary heap version, which is usually:

$$
O((V + E)\log V)
$$

This matters more when the graph is dense. For example, if a floor has many rooms and many direct paths between them, the number of edges can grow close to $V^2$. With 20 rooms, a fully connected floor could have:

$$
\frac{20(20-1)}{2} = 190
$$

edges on that floor alone. So, in theory, Fibonacci heaps look attractive when $E$ becomes much larger than $V$.

However, the better asymptotic complexity does not always translate into faster performance in practice. Lewis (2023), in *A Comparison of Dijkstra's Algorithm Using Fibonacci Heaps, Binary Heaps, and Self-Balancing Binary Trees*, compares several Dijkstra implementations and notes that the fastest method is not always the one with the lowest asymptotic complexity. The paper supports this with empirical results across different graph types.  
Link: https://arxiv.org/abs/2303.10034

A major reason for this is how the heap is stored in memory. A binary heap is stored as a flat array, which makes it simple and cache-friendly. When the CPU loads part of the array into cache, nearby elements are likely to be loaded too, making later accesses faster. A Fibonacci heap, on the other hand, is made of separate nodes connected by pointers. These nodes may be scattered in memory, so following pointers can cause more cache misses. Larkin, Sen, and Tarjan (2014), in *A Back-to-Basics Empirical Study of Priority Queues*, found that L1 cache miss rate is strongly correlated with wall-clock time in priority queue implementations.  
Link: https://arxiv.org/abs/1403.0252

There is also a code complexity issue. Fibonacci heaps are much harder to implement correctly, especially compared to a binary heap. Since this project already uses custom data structures, keeping Dijkstra understandable and reliable was more important than using a more complicated structure for a theoretical gain that may not appear at our scale.

Within binary heaps, we also chose lazy deletion instead of implementing a full `decrease-key` operation. With proper `decrease-key`, whenever we find a better distance to a node, we would need to find that node inside the heap and update its value. That means the heap would need an extra lookup table tracking where each node currently sits in the heap array. Every swap inside the heap would then also need to update that lookup table. Lazy deletion avoids this. When Dijkstra finds a better distance, we simply push the new distance into the heap and leave the older entry there. Later, if the old entry is popped, we check whether that node was already finalized. If it was, we skip it. In other words, lazy deletion trades a small amount of extra heap storage for a much simpler implementation. Instead of modifying an old heap entry in place, we allow the heap to temporarily contain both the old distance and the improved distance for the same node. Because the heap always removes the smallest distance first, the better entry will be processed before the outdated one. When the outdated entry appears later, Dijkstra can recognize that the node has already been finalized and ignore it. This makes the implementation much simpler. The heap may contain extra old entries, but for our campus graph this is not a serious memory issue. The result is still efficient, easier to debug, and more appropriate for the scope of this project.

## How Our Data Structures Connect (CampusGraph)

```cpp
class CampusGraph {
private:
    LocationManager locManager; // Stores GraphNode objects (name, code, level, type, section); ID → node in O(1)
    AdjacencyList adjList;      // Stores directed edges (to, weight, label); undirected via double insertion
    GraphState state;           // Shared traversal state: visited[], parent[], distance[]
    HashMap map;                // Provides name → ID lookup in O(n) via chain scan
    // Complexity trackers for graph construction, BFS, Dijkstra, path reconstruction, and aggregate searches
    Complexity comp_GraphConstruct, comp_BFStraverse, comp_DijkstraTraverse, comp_ShortestReconst;
    mutable Complexity comp_Search;
    int n_edges, n_vertices;    // Edge and vertex counts for Big-O reporting
    PathCache pathCache;        // Caches computed paths and sub-paths; invalidated on graph mutation

    Vector<std::string> reconstructPath(int to_id, int from_id); // Traces parent[] chain in O(V)
    Vector<int> buildNodeDistances(const Vector<std::string>& path) const; // Builds per-node distances for sub-path caching

public:
    CampusGraph();
    void addLocation(const std::string& name, const std::string& type = "",
                     const std::string& section = "", const std::string& code = "",
                     int level = 0);                     // Adds a new location if not already present
    void addEdge(const std::string& from, const std::string& to,
                 int weight = -1);                       // Adds a new edge; weight auto-computed from codes if omitted; cross-level edges auto-labeled "stairs"
    bool hasLocation(const std::string& name) const;    // Checks if location exists
    void displayGraph() const;                          // Prints graph to console
    void dumpNodesToFile(const std::string& filename) const; // Writes all node data to file (testing/demo only)
    Vector<std::string> BFS(const std::string& from,
                            const std::string& to = ""); // Shortest path (with dest) or reachability (without)
    Vector<std::string> dijkstra(const std::string& from,
                                 const std::string& to); // Weighted shortest path via MinHeap + lazy deletion, O((V+E) log V)
    int getDist(std::string location) const;            // Distance from last traversal's source to 'location'
    int getLocationLevel(const std::string& name) const;
    std::string getLocationType(const std::string& name) const;
    void comp_report(int type) const;                   // Prints complexity report for the requested phase
    void reset_comp();                                  // Resets per-query complexity counters
    int getCacheSize() const;                           // Number of paths currently stored in the cache
};
```

## How to compile the program from the command line:
```
g++ -g *.cpp -o main.exe
```
