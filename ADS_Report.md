# Project 7: Campus Navigation Lite Report
**Group Members:**  Aboubakr Lotfy, Saif Taher, Ali Mohammed, Habiba Seif, and Malak Elsayed

## Abstract

Campus Navigation Lite is a graph-based navigation system for the American University in Cairo campus, with the current implementation focusing on the School of Sciences and Engineering building and a campus overview map. The project models locations as vertices and walkable connections as weighted edges, then uses Dijkstra, implemented using a min-heap with lazy deletion, to find the shortest path. The system combines a C++ backend, custom data structures, and a browser-based map interface to visualize the result.

## Keywords

Campus navigation; indoor navigation; graph algorithms; Dijkstra's algorithm; min-heap; path caching; adjacency list; Cytoscape.js; American University in Cairo.

## 1.1 Introduction

Large campus buildings can be difficult to navigate for new students, visitors, and even regular students moving between unfamiliar departments. Indoor navigation is especially challenging because room numbering is not always intuitive, and there are so many hallways to get lost in. This makes campus navigation a suitable problem for graph modeling. The abstraction of a campus/building to a graph would allow the use of standard graph algorithms to answer the practical navigation questions, such as what path should be taken to reach a destination.

Campus Navigation Lite applies this graph-based approach to the AUC campus navigation problem. For Campus navigation, each building is a node. For Internal Building Navigation, every room is a node (identified by its code). The edges are the walkable paths you can take, and the weights are the distance. Our users can then use the app to easily navigate the supported locations. We currently have entirely mapped SSE based on its blueprints and have basic campus navigation implemented. The backend is implemented in C++ using custom data structures, while the frontend visualizes the graph in a browser map using Cytoscape.js, an open-source graph visualization library (Cytoscape Consortium, n.d.).

As this is an Applied Data Structures course, instead of relying only on standard library containers, the implementation includes project-specific versions of vectors, queues, hash maps, adjacency lists, graph state storage, min-heaps, and path caches.

## 1.2 Problem Definition

The problem addressed in this project is that AUC students do not currently have a complete and reliable navigation tool for moving across campus and inside buildings. Existing solutions are useful in limited ways, but they do not fully solve the navigation problem faced by students trying to find specific rooms, offices, departments, or indoor routes.

Google Maps is helpful for general outdoor navigation, but it is not designed for detailed indoor campus navigation. Some buildings may be missing, labeled differently from how students refer to them, or difficult to identify through the names used on campus. More importantly, Google Maps does not provide room-level or floor-level indoor navigation. The MyAUC app appears to offer a navigation feature with many campus locations listed, but many selected locations lead only to a message like ``This will be added soon,'' which means the feature is not yet practically usable for most navigation needs. A previous implementation of this project in the past semester also attempted part of this problem, but it only covered two floors of the SSE building (only Plaza and the First Floor). This means it did not provide complete building navigation, and it did not support broader campus-level navigation. As for the maps posted sporadically around campus, they are mostly not useful as many struggle to find them when needed or to read them when they have.

Therefore, the goal of Campus Navigation Lite was to design and implement a graph-based navigation system that should address these issues, as well as being as user friendly as possible. 

## 1.3 Methodology

First, the required map data was collected. The SSE floor plans were acquired from the AUC Campus Planning office, while the general campus map was obtained from the AUC website (The American University in Cairo, n.d.). These plans provided the base layouts needed to model both indoor building navigation and broader campus movement. The PDF files were then converted into PNG images for annotation.

<table>
  <tr>
    <td>
      <img style="width: 50vw" alt="first" src="https://github.com/user-attachments/assets/09faa541-2fb9-41ad-8fec-49e380667c7a" />
    </td>
    <td>
      <img style="width: 50vw" alt="2scale" src="https://github.com/user-attachments/assets/2cdf3a80-5b4f-4d37-aee4-578ca57ca2c4" />
    </td>
  </tr>
</table>

Second, the physical layouts were converted into graph data using yEd. The floor plans were manually annotated. 'Internal' Nodes were used to keep track of the actual walkable paths but were left unlabeled. They are used as points to go through from location A to location B. They themselves can't be picked as sources or destinations. Actual Nodes were then placed on rooms, stairs, and elevators. For rooms, if the room only had one entrance, their node was placed on top of that entrance. If they had multiple entrances, then each entrance had an Internal Node that connected to that room's Actual Node at its center. All these were connected together; these edges represent the actual walkable paths between nearby points.

<table>
  <tr>
    <td>
      <img width="1917" height="1038" alt="1" src="https://github.com/user-attachments/assets/c306fa8c-bb03-4b31-b8fe-e1a4804e8266" />
    </td>
    <td>
     <img width="1919" height="1036" alt="2" src="https://github.com/user-attachments/assets/d205b58d-05d8-4dbf-9f2a-29956109faaa" />
    </td>
  </tr>
</table>

Third, the campus map was georeferenced so that live GPS coordinates could be mapped onto the campus image. We set the top-left corner to (0, 0), then aligned the campus map on top of a satellite image in Photoshop to determine the latitude/longitude of the top-left and bottom-right corners. This allowed us to linearly interpolate latitude/longitude into image coordinates for drawing the live location.

<table>
  <tr>
    <td>
      <img width="956" height="952" alt="earth_pro" src="https://github.com/user-attachments/assets/995f02c4-3c97-45b6-ac21-d0b7d702955a" />
    </td>
    <td>
     <img width="1919" height="1037" alt="image" src="https://github.com/user-attachments/assets/69291b1e-ac7e-407d-aaaa-cfb52856e45f" />
    </td>
  </tr>
</table>

Fourth, the annotated graphs were exported from yEd in .GML format and converted into the .TXT files used by the frontend. We wrote a small Python script to parse the GML structure and extract two outputs: a vertex file (node ID, coordinates, label) and an edge file (connections and weights). You can find this script in "Supporting Files/Floor & Campus Data/extract_floor_data.py".

<table>
  <tr>
    <td>
      <img width="612" height="1042" alt="image" src="https://github.com/user-attachments/assets/0327347a-7be4-4151-8491-349f91d8c44f" />
    </td>
    <td>
      <img width="908" height="945" alt="image" src="https://github.com/user-attachments/assets/5267ca95-ab51-45b1-9b46-0669c45174fe" />
    </td>
  </tr>
</table>
<table>
  <tr>
    <td>
      <img width="600" src="https://github.com/user-attachments/assets/a4dce489-f685-44cf-837b-dc7cfe341506" />
    </td>
    <td>
      <img width="561" src="https://github.com/user-attachments/assets/f4e878ca-002b-4693-8707-080eccd47da9" />
    </td>
  </tr>
</table>

Fifth, Dijkstra's algorithm is used to compute the shortest route between a selected source and destination. Since the graph edges have weights representing approximate walking distance or traversal cost, Dijkstra's algorithm is suitable because it finds the shortest path in a graph with non-negative edge weights.

Finally, the frontend visualizes the result. The browser interface loads the graph text files, floor images, and campus map images, then displays the nodes, edges, and selected route on top of the maps. Users can choose a source and destination, view the highlighted path, and switch between floors for cross-floor routes. Users can only cross floors using stairs/elevators (If you are crossing a floor, Dijkstra finds the shortest pair to a stair/elevator then the shortest path from there to the room needed). The frontend also has some quality-of-life features for the user: LiveLocation (for campus-level navigation only), and 'Find Nearest Bathroom' for Internal Building Navigation (where you need to set your current live location in the building). The frontend is responsive, so the app could also be used on a phone. The Live Location feature works by using a small Kotlin app on the user's phone to send live location updates to a C++ HTTPS server that was built using the `cpp-httplib` library (Hirose, n.d.). The JSON body of GET/POST requests was processed using the `nlohmann/json` library, which enabled the use of JSON in C++ directly (Lohmann, n.d.). The HTTPS server was accessible from the WAN using a public `ngrok` gateway (ngrok, n.d.). Whenever the phone sent location updates to the server via POST requests, the server updated a local copy of the user's location data and kept it on standby. On the frontend, whenever the user requested to find the shortest path from their live location, the frontend would make a GET request for the user's current location that the HTTPS server had on standby. Afterwards, the location of the user's phone would be interpolated and drawn on the campus map as explained above.

<br/><br/><br/><br/>

## 1.4 Specification of Algorithms 

### Dijkstra with Lazy Binary Min-Heap

Weighted routing uses Dijkstra's algorithm with a lazy binary min-heap and a path cache. Before Dijkstra runs, the system first checks `PathCache` to see whether the requested route was already computed. If the path is found in the cache, it is returned immediately without running the algorithm again. If it is not found, Dijkstra is executed, and the resulting shortest path is stored in the cache before being returned. The cache also stores intermediate sub-paths, since every sub-path of a shortest path is itself a shortest path. This allows repeated or overlapping route queries to be answered more efficiently. The cache is invalidated whenever the graph changes, such as when a location or edge is added. 

When Dijkstra runs, all distances are initialized to infinity except the source, whose distance is set to zero. The heap stores `(distance, nodeID)` pairs ordered by the smallest distance. At each step, the algorithm pops the smallest-distance pair. If the node was already finalized, the entry is stale and is ignored. Otherwise, the node is finalized, and each outgoing edge is relaxed. When relaxation improves a neighbor's distance, the new distance and neighbor ID are pushed into the heap.

This lazy min-heap design avoids implementing `decrease-key`. A heap with explicit `decrease-key` would require tracking each node's current position inside the heap and updating that index after every swap. Lazy deletion keeps the heap implementation simpler: old entries remain in the heap and are skipped later. This can add extra heap entries, but it is appropriate for the project graph size and keeps the custom data-structure code easier to reason about.

With a binary heap, Dijkstra's algorithm is commonly bounded by `O((V + E) \log V)` time on an adjacency-list graph and `O(V + E)` auxiliary storage. This is appropriate for our project because our campus graphs are sparse: even though each SSE floor has over 600 nodes, each node is only connected to nearby walkable points rather than to most other nodes. Fibonacci heaps can improve the theoretical bound for decrease-key-heavy workloads, but that advantage is less important for sparse graphs and does not always lead to faster practical performance because implementation complexity, memory locality, and cache behavior matter (Larkin et al., 2014; Lewis, 2023).

<br/><br/>

### Path Reconstruction

Dijkstra records a `parent` array. Once the destination is reached, the system reconstructs the route by walking backward from destination to source through the parent chain, then reversing the sequence. This reconstruction takes `O(V)` time in the worst case and stores the returned path as a sequence of location names or IDs.

### Path Caching

Before running Dijkstra, the backend checks `PathCache` for the requested source-destination pair. If a cached path exists, it is returned directly. If not, the selected traversal runs and the resulting path is stored. The implementation also stores intermediate subpaths because every subpath of a shortest path is itself a shortest path. The cache is invalidated when the graph is changed by adding a location or edge. 

## 1.5 Data Specifications

The project uses several kinds of input data.

The frontend graph files are plain text files. Vertex files, such as `fst_vertices.txt`, `plz_vertices.txt`, `sec_vertices.txt`, and `cmp_vertices.txt`, store graph node IDs, map coordinates, and visible labels (room codes if for SSE and building names for campus). Edge files, such as `fst_edges.txt`, `plz_edges.txt`, `sec_edges.txt`, and `cmp_edges.txt`, store weighted connections between node IDs. The current data files include hundreds of graph vertices per SSE floor and thousands of directed edge records (as they are bidirectional).

The visual data consists of floor and campus images, including `first.png`, `plaza.png`, `second.png`, and `2scale.png`. These images provide the map backgrounds on which graph nodes and paths are rendered. Supporting files also include original floor-plan PDFs and GML data used during graph extraction.

The main output data includes route paths, total weighted distance, and the highlighted visual paths in the browser interface. 

## 1.6 Experimental Results

Below are examples of the navigation output shown in the frontend. 
The first image shows a single-floor navigation route inside SSE.

<img width="100%" alt="Single-floor navigation example inside SSE" src="Supporting%20Files/Navigation/floor.png" />

The next two images show a cross-floor route, with the path split across the source floor and the destination floor.

<table>
  <tr>
    <td>
      <img width="100%" alt="Cross-floor navigation (source floor)" src="Supporting%20Files/Navigation/cross1.png" />
    </td>
    <td>
      <img width="100%" alt="Cross-floor navigation (destination floor)" src="Supporting%20Files/Navigation/cross2.png" />
    </td>
  </tr>
</table>

The next image shows campus-level navigation with the shortest path highlighted across buildings.

<img width="100%" alt="Campus navigation with highlighted shortest path" src="Supporting%20Files/Navigation/campus.png" />

Below is the "Find Nearest Bathroom" feature, which highlights the closest restroom to the selected position on the map.

<img width="1631" height="900" alt="Shortest path from current location to nearest restroom is highlighted" src="https://github.com/user-attachments/assets/6f8297ad-bd2e-49a3-a6f8-310aeb6556cd" />

Finally, below you can see screenshots of the (1) Kotlin mobile app that was used for live location tracking, (2) the C++ SSL server that was used to receive the live location data from the Kotlin app, (3) the ngrok gateway that was used to connect the C++ server with the internet so that the Kotlin app could send live location updates over WAN.

<table>
  <tr>
    <td>
     <img height="500" alt="Kotlin app asking for permission to track precise live location" src="https://github.com/user-attachments/assets/39cc9c6d-46f8-4871-87ca-0bd12b9d0211" />
    </td>
    <td>
    <img width="600" alt="Kotlin app tracking live location in the notifications tray" src="https://github.com/user-attachments/assets/8d60990a-7309-49a9-8d71-e499258c15f8" />
    </td>
  </tr>
</table>


<img width="960" height="487" alt="image" src="https://github.com/user-attachments/assets/cb7959cd-2a44-4bd9-be78-e6a968758a2c" />
<img width="965" height="487" alt="image" src="https://github.com/user-attachments/assets/a754e7e5-902f-4c18-9e1d-e6194097b875" />

These examples show that the system works across the main navigation cases we wanted to support: routes within one SSE floor, routes across different SSE floors, and routes across the campus map. They also show that the frontend does not just return a list of nodes or distances, but turns the shortest path into something the user can actually follow visually on the map. The cross-floor example is especially important because it shows that the route is correctly split by floor and that movement between floors is only done through stairs or elevators. The nearest-bathroom and live-location examples also show that the system is not limited to basic source-destination routing, but also supports more practical navigation features that a student might actually need.

## 1.7 Analysis and Critique

Overall, the project successfully produced a graph-based campus navigation solution. By combining manually annotated map data, weighted graph representation, Dijkstra's algorithm, path caching, and a browser-based frontend, the system turned static campus and floor maps into an interactive navigation tool that could be used on a laptop or phone.

The strongest part of the project is the detailed SSE implementation. Since the SSE floor plans were manually annotated, the system can provide room-level navigation across the supported SSE floors. This makes navigation inside SSE exceedingly simple compared to reading a floor plan manually, guessing room locations from room codes, or asking for directions. The use of internal nodes also makes the graph more realistic because paths follow actual walkable routes rather than simply connecting rooms directly.

Another strength is that the frontend makes the graph usable for students. The route is displayed visually on top of the floor or campus map. This is important because a shortest path is much more helpful when the user can actually see where to go. The floor-switching behavior for cross-floor routes, the restriction that floors can only be crossed through stairs or elevators, LiveLocation for campus navigation, and the ``Find Nearest Bathroom'' feature all make the system more practical as a navigation tool.

Dijkstra's algorithm was also suitable for this project because the graph uses non-negative edge weights and the main goal is to find the shortest route between two locations. Since the weights represent approximate walking distances, Dijkstra's algorithm fits the problem naturally. The lazy min-heap implementation also works well here because the campus and SSE graphs are sparse. It provides efficient shortest-path computation while avoiding unnecessary implementation complexity for the scale of the project.

However, the project also has some limitations. The campus-level navigation is still basic compared to the SSE indoor navigation. While SSE is modeled in detail, the general campus map only supports a simpler overview of buildings and paths. This means the current system is strongest as an SSE navigation tool, not yet as a complete AUC-wide navigation system. Also, no building is represented internally other than SSE.

Another limitation is the choice of building focus. If the main purpose was to help the largest number of students, it may have been better to focus first on a more commonly used or more confusing location such as Waleed for the proof of concept. SSE is important, especially for engineering and sciences students, but no building confuses the student body more than Waleed.

A further limitation is that rooms are currently identified mainly by code. This works when students already know the exact room number, but it is less helpful when they only know the department, office purpose, or type of location they are looking for. For example, a student may want to search for a department office or a lecture hall without knowing its exact room code. Supporting search by department name, room purpose, or common location name would make the system more user-friendly.

## 1.8 Conclusions

Campus Navigation Lite demonstrates how graph algorithms and custom data structures can be used to solve a practical navigation problem at AUC. By converting campus and SSE floor maps into weighted graphs, then applying Dijkstra's algorithm, path caching, and a browser-based frontend, the project turns static maps into an interactive tool that can guide users through supported locations. The system is especially successful inside SSE, where the manually annotated floor plans allow for detailed room-level navigation and make finding routes much easier than relying on floor plans, room codes, or verbal directions. At the same time, the project remains limited by its current scope: campus-level navigation is still basic, the focus on SSE may not serve the widest possible student audience, and room search is only code-based rather than based on department, purpose, or common location names. Overall, the project succeeds as both a practical proof of concept and an applied data-structures project, with most of its limitations stemming from the time limit imposed by the semester. Future work should focus on expanding coverage beyond SSE, improving the campus graph, and making search more natural for students.

## Acknowledgements

We acknowledge the Campus Planning Office for providing the SSE plans. We also thank Larkin et al. (2014) and Lewis (2023) for informing our choice to implement Dijkstra’s algorithm with a min-heap and lazy deletion. We acknowledge the Cytoscape.js project for the frontend graph visualization library, yEd for enabling efficient floor-plan annotation, cpp-httplib for supporting the C++ HTTP/HTTPS server, JSON for Modern C++ for JSON processing, and ngrok for providing a WAN gateway that allowed live location tracking from the user’s phone.

## References

Cytoscape Consortium. (n.d.). *Cytoscape.js*. https://cytoscape.org/

Hirose, Y. (n.d.). *cpp-httplib*. GitHub. https://github.com/yhirose/cpp-httplib

Larkin, D. H., Sen, S., & Tarjan, R. E. (2014). *A back-to-basics empirical study of priority queues*. arXiv. https://doi.org/10.48550/arXiv.1403.0252

Lewis, R. (2023). *A comparison of Dijkstra’s algorithm using Fibonacci heaps, binary heaps, and self-balancing binary trees*. arXiv. https://doi.org/10.48550/arXiv.2303.10034

Lohmann, N. (n.d.). *JSON for Modern C++*. GitHub. https://github.com/nlohmann/json

ngrok. (n.d.). *ngrok*. https://ngrok.com/

The American University in Cairo. (n.d.). *Maps*. https://www.aucegypt.edu/maps

## Appendix: Listing of Implementation Code

The implementation code is included in the project repository. The main backend files are:

- `main.cpp`
- `server.cpp` and `server.h`
- `CampusGraph.cpp` and `CampusGraph.h`
- `AdjacencyList.cpp` and `AdjacencyList.h`
- `GraphState.cpp` and `GraphState.h`
- `LocationManager.cpp` and `LocationManager.h`
- `Location.h`
- `Node.h`
- `Vector.h`
- `HashMap.h`
- `MinHeap.h`
- `queue.cpp` and `queue.h`
- `PathCache.cpp` and `PathCache.h`
- `LevDist.cpp` and `LevDist.h`
- `complexity.cpp` and `complexity.h`
- `campusData.cpp`

The main frontend files are:

- `frontend/index.html`
- `frontend/app.js`
- `frontend/style.css`

The main data and visual-support files are:

- `frontend/*_vertices.txt`
- `frontend/*_edges.txt`
- `frontend/*.png`
