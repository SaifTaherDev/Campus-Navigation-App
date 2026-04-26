#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "queue.h"
#include "CampusGraph.h"
#include "server.h"

// Forward declare the function from campusData.cpp
void loadNodes(CampusGraph& graph, const std::string& filename);

void printHeader(const std::string& title)
{
    std::cout << "\n============================================\n";
    std::cout << title << "\n";
    std::cout << "============================================\n";
}

void printPath(const Vector<std::string>& path)
{
    if (path.getSize() == 0)
    {
        std::cout << "No path returned.\n";
        return;
    }

    for (int i = 0; i < path.getSize(); i++)
    {
        std::cout << path[i];

        if (i != path.getSize() - 1)
            std::cout << " -> ";
    }

    std::cout << "\n";
}

void buildCampus(CampusGraph& myCampus)
{
    // Each loadNodes call reads a CSV and adds all its locations to the graph.
    // No edges are created here. loadNodes only populates nodes.
    loadNodes(myCampus, "Plaza.csv");    
    loadNodes(myCampus, "First.csv");    
    loadNodes(myCampus, "Second.csv");   
    loadNodes(myCampus, "classes.csv");  
    loadNodes(myCampus, "stairs.csv");   

    // Temporary test edges until real edge data is available.
    // Weights are auto-computed from code numbers (no explicit weight passed).
    myCampus.addEdge("CP16", "CP17");   // Floor 0: classroom to classroom
    myCampus.addEdge("CP17", "CP18");   // Floor 0: classroom to classroom
    myCampus.addEdge("CP18", "CP19");   // Floor 0: classroom to classroom
    myCampus.addEdge("CP17", "ST00");   // Floor 0: classroom to staircase
    myCampus.addEdge("ST00", "1001");   // Stairs: ground to floor 1
    myCampus.addEdge("1001", "1002");   // Floor 1: office to office
}

void test_lev()
{
    std::string s1("zzyyxxt"), s2("yyyxxx"), s3("potato"), s4("tomatos");

    std::cout << levDist(s1, s2) << " " << levDist(s2, s1) << '\n'; // should be both 3
    std::cout << levDist(s3, s4) << " " << levDist(s4, s3) << '\n'; // should be both 3
    std::cout << levDist(s3, s2) << " " << levDist(s2, s3) << '\n'; // should be both 6
}

void test_lm()
{
    LocationManager lm;

    int id1 = lm.addLocation("Computer",           "Lab",    "Engineering Service Center", "P006", 0);
    int id2 = lm.addLocation("Department Office",  "Office", "Petroleum Dpt.",             "1001", 1);
    int id3 = lm.addLocation("Stairs #0",          "Stairs", "Quick",                      "ST00", -1);

    std::cout << "IDs assigned:\n";
    std::cout << "Computer (P006): " << id1 << "\n";
    std::cout << "Department Office (1001): " << id2 << "\n";
    std::cout << "Stairs #0 (ST00): " << id3 << "\n";

    // Getting location name by id.
    std::cout << "Location with ID 1: " << lm.getLocationName(1) << "\n";

    // Checking that invalid IDs are handled correctly.
    try
    {
        std::cout << "Location with invalid ID 10: " << lm.getLocationName(10) << "\n";
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "Caught exception: " << e.what() << "\n";
    }

    std::cout << "Total locations: " << lm.size() << "\n"; // should be 3
}

void test_hash()
{
    HashMap table;

    table.insert("Reyna", 4);
    table.insert("Aatrox", 1);
    table.insert("Centurion AX", 10);

    std::string tests[] = {"Reyna", "Raze", "Aatrox", "Yone", "Centurion AX", "Obj. 260"};

    for (const std::string& s : tests)
    {
        if (table.contains(s))
            std::cout << "Table contains " << s;
        else
            std::cout << "Table does not contain " << s;

        std::cout << '\n';
    }

    for (const std::string& s : tests)
    {
        try
        {
            int val = table.search(s);
            std::cout << "The value for " << s << " is " << val;
        }
        catch (const std::exception& e)
        {
            std::cout << "The table does not contain " << s;
        }

        std::cout << '\n';
    }
}

void test_adj()
{
    AdjacencyList a;

    a.initialize(3);

    a.addEdge(0, 1, 5);
    a.addEdge(0, 2, 3);
    a.addEdge(1, 2, 2);

    std::cout << "Adjacency List:\n";
    a.display();

    std::cout << "\nNeighbors of 0:\n";
    Vector<Edge> neighbors = a.getNeighbors(0);

    for (int i = 0; i < neighbors.getSize(); i++)
    {
        std::cout << "to = " << neighbors[i].getTo()
                  << ", weight = " << neighbors[i].getWeight() << "\n";
    }

    std::cout << "\nHas edge 0 -> 1? "
              << (a.hasEdge(0, 1) ? "Yes" : "No") << "\n";

    std::cout << "Has edge 2 -> 1? "
              << (a.hasEdge(2, 1) ? "Yes" : "No") << "\n";
}

void test_queue()
{
    Queue q;

    q.enqueueRear(10);
    q.enqueueRear(20);
    q.enqueueFront(5);
    q.enqueueFront(1);

    std::cout << "Queue after enqueues:\n";
    q.print();

    std::cout << "Dequeue front: " << q.dequeueFront() << "\n";
    std::cout << "Dequeue rear: " << q.dequeueRear() << "\n";

    std::cout << "Queue after dequeues:\n";
    q.print();
}

void test_shortestPath()
{
    CampusGraph myCampus;
    buildCampus(myCampus);

    myCampus.comp_report(0);

    std::string pairs[4][2] = {
        {"CP16", "CP18"},
        {"CP16", "1001"},
        {"CP16", "1002"},
        {"CP19", "1002"}
    };

    for (int i = 0; i < 4; i++)
    {
        Vector<std::string> path = myCampus.BFS(pairs[i][0], pairs[i][1]);

        std::cout << "\n\nShortest BFS path between "
                  << pairs[i][0] << " and " << pairs[i][1] << " is: ";
        printPath(path);

        std::cout << pairs[i][1] << " is "
                  << myCampus.getDist(pairs[i][1])
                  << " unit(s) away from " << pairs[i][0] << '\n';

        myCampus.comp_report(1);
        myCampus.comp_report(2);
        myCampus.reset_comp();

        Vector<std::string> reversePath = myCampus.BFS(pairs[i][1], pairs[i][0]);

        std::cout << "\n\nShortest BFS path between "
                  << pairs[i][1] << " and " << pairs[i][0] << " is: ";
        printPath(reversePath);

        std::cout << pairs[i][0] << " is "
                  << myCampus.getDist(pairs[i][0])
                  << " unit(s) away from " << pairs[i][1] << '\n';

        myCampus.comp_report(1);
        myCampus.comp_report(2);
        myCampus.reset_comp();
    }

    myCampus.comp_report(3);
}

void test_reachable()
{
    CampusGraph myCampus;
    buildCampus(myCampus);

    // Adding one isolated location to test the empty reachable case.
    myCampus.addLocation("Isolated Room", "building", "", "F001", 2);

    myCampus.comp_report(0);

    std::string sources[] = {"CP16", "1001", "F001"};

    for (int i = 0; i < 3; i++)
    {
        Vector<std::string> reachable = myCampus.BFS(sources[i]);

        std::cout << "\n\nReachable from " << sources[i] << ": ";

        if (reachable.getSize() == 0)
        {
            std::cout << "No reachable locations";
        }
        else
        {
            for (int j = 0; j < reachable.getSize(); j++)
            {
                std::cout << reachable[j];

                if (j != reachable.getSize() - 1)
                    std::cout << ", ";
            }
        }

        std::cout << "\nTotal: "
                  << reachable.getSize()
                  << " locations reachable from " << sources[i] << '\n';

        myCampus.comp_report(1);
        myCampus.reset_comp();
    }

    myCampus.comp_report(3);
}

void test_dijkstra()
{
    CampusGraph myCampus;
    buildCampus(myCampus);

    std::string pairs[4][2] = {
        {"CP16", "CP18"},
        {"CP16", "1001"},
        {"CP16", "1002"},
        {"CP19", "1002"}
    };

    for (int i = 0; i < 4; i++)
    {
        Vector<std::string> path = myCampus.dijkstra(pairs[i][0], pairs[i][1]);

        std::cout << "\n\nShortest weighted path between "
                  << pairs[i][0] << " and " << pairs[i][1] << " is: ";
        printPath(path);

        if (path.getSize() > 0)
        {
            std::cout << pairs[i][1] << " is "
                      << myCampus.getDist(pairs[i][1])
                      << " unit(s) away from " << pairs[i][0] << '\n';
        }

        std::cout << "Cache size: " << myCampus.getCacheSize() << "\n";
        myCampus.comp_report(2);
        myCampus.comp_report(3);
        myCampus.reset_comp();
    }
}

void test_pathCache()
{
    CampusGraph myCampus;
    buildCampus(myCampus);

    std::cout << "Cache size before Dijkstra: "
              << myCampus.getCacheSize() << "\n";

    Vector<std::string> firstPath = myCampus.dijkstra("CP16", "1002");

    std::cout << "\nFirst path from CP16 to 1002:\n";
    printPath(firstPath);

    std::cout << "Cache size after first call: "
              << myCampus.getCacheSize() << "\n";

    Vector<std::string> secondPath = myCampus.dijkstra("CP16", "1002");

    std::cout << "\nSecond path from CP16 to 1002, should come from cache:\n";
    printPath(secondPath);

    std::cout << "Cache size after second call: "
              << myCampus.getCacheSize() << "\n";

    Vector<std::string> reversePath = myCampus.dijkstra("1002", "CP16");

    std::cout << "\nReverse path from 1002 to CP16, should also use the cache:\n";
    printPath(reversePath);

    std::cout << "Cache size after reverse call: "
              << myCampus.getCacheSize() << "\n";
}

void test_noPath()
{
    CampusGraph myCampus;

    myCampus.addLocation("A", "building", "", "A", 0);
    myCampus.addLocation("B", "building", "", "B", 0);
    myCampus.addLocation("C", "building", "", "C", 0);
    myCampus.addLocation("D", "building", "", "D", 0);

    myCampus.addEdge("A", "B");
    myCampus.addEdge("C", "D");

    std::cout << "Trying to find a weighted path from A to D:\n";

    Vector<std::string> path = myCampus.dijkstra("A", "D");
    printPath(path);
}

void test_complexity()
{
    Complexity comp;

    // Simulating some counted work.
    comp.countNodeVisit(5);
    comp.countEdgeTraversal(8);
    comp.countOperation(20);

    comp.countNodeVisit(3);
    comp.countEdgeTraversal(4);
    comp.countOperation(10);

    std::cout << "Node Visits: " << comp.getNodeVisits() << '\n';
    std::cout << "Edge Traversals: " << comp.getEdgeTraversals() << '\n';
    std::cout << "Total Operations: " << comp.getOperations() << '\n';

    comp.displayReport();

    comp.reset();
    std::cout << "\nAfter reset:\n";
    comp.displayReport();
}


void load_and_dump()
{
    CampusGraph myCampus;


    buildCampus(myCampus);

    std::cout << "Writing all nodes to ALLNODES.txt...\n";
    myCampus.dumpNodesToFile("ALLNODES.txt");
    std::cout << "Done!\n";
}

int main()
{
    // printHeader("TESTING: LEVENSHTEIN DISTANCE");
    // test_lev();

    // printHeader("TESTING: LOCATION MANAGER");
    // test_lm();

    // printHeader("TESTING: HASH TABLE");
    // test_hash();

    // printHeader("TESTING: ADJACENCY LIST");
    // test_adj();

    // printHeader("TESTING: QUEUE");
    // test_queue();

    // printHeader("TESTING: SHORTEST PATH USING BFS");
    // test_shortestPath();

    // printHeader("TESTING: REACHABLE LOCATIONS");
    // test_reachable();

    // printHeader("TESTING: DIJKSTRA");
    // test_dijkstra();

    // printHeader("TESTING: PATH CACHE");
    // test_pathCache();

    // printHeader("TESTING: NO PATH CASE");
    // test_noPath();

    // printHeader("TESTING: COMPLEXITY");
    // test_complexity();

    // printHeader("TESTING: DATA LOADING AND DUMPING");
    // load_and_dump();

    test_server();

    return 0;
}
