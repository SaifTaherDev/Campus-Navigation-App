#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "queue.h"
#include "CampusGraph.h"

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
    // Floor 0 locations
    myCampus.addLocation("CP001",     0, "building");
    myCampus.addLocation("CP019",     0, "building");
    myCampus.addLocation("CP072",     0, "building");
    myCampus.addLocation("STAIRS_F0", 0, "stairs");

    // Floor 1 locations
    myCampus.addLocation("STAIRS_F1", 1, "stairs");
    myCampus.addLocation("P124",      1, "building");
    myCampus.addLocation("P109",      1, "building");

    // Floor 0 hallway connections
    myCampus.addEdge("CP001", "CP072",     4);
    myCampus.addEdge("CP072", "CP019",     2);
    myCampus.addEdge("CP072", "STAIRS_F0", 2);

    // Stair crossing (auto-labeled "stairs" by isCrossLevel)
    myCampus.addEdge("STAIRS_F0", "STAIRS_F1", 3);

    // Floor 1 hallway connections
    myCampus.addEdge("STAIRS_F1", "P124", 4);
    myCampus.addEdge("STAIRS_F1", "P109", 2);
    myCampus.addEdge("P124",      "P109", 1);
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

    int id1 = lm.addLocation("Study Room G001", 0, "Library");
    int id2 = lm.addLocation("SU Help Desk", 0, "Service");
    int id3 = lm.addLocation("ATM121", 1, "ATM");

    std::cout << "IDs assigned:\n";
    std::cout << "Study Room G001: " << id1 << "\n";
    std::cout << "SU Help Desk: " << id2 << "\n";
    std::cout << "ATM121: " << id3 << "\n";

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
        {"CP001", "CP072"},
        {"CP001", "P124"},
        {"CP001", "P109"},
        {"CP019", "P109"}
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
    myCampus.addLocation("F001", 2, "isolated");

    myCampus.comp_report(0);

    std::string sources[] = {"CP001", "P124", "F001"};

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
        {"CP001", "CP072"},
        {"CP001", "P124"},
        {"CP001", "P109"},
        {"CP019", "P109"}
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

    Vector<std::string> firstPath = myCampus.dijkstra("CP001", "P109");

    std::cout << "\nFirst path from CP001 to P109:\n";
    printPath(firstPath);

    std::cout << "Cache size after first call: "
              << myCampus.getCacheSize() << "\n";

    Vector<std::string> secondPath = myCampus.dijkstra("CP001", "P109");

    std::cout << "\nSecond path from CP001 to P109, should come from cache:\n";
    printPath(secondPath);

    std::cout << "Cache size after second call: "
              << myCampus.getCacheSize() << "\n";

    Vector<std::string> reversePath = myCampus.dijkstra("P109", "CP001");

    std::cout << "\nReverse path from P109 to CP001, should also use the cache:\n";
    printPath(reversePath);

    std::cout << "Cache size after reverse call: "
              << myCampus.getCacheSize() << "\n";
}

void test_noPath()
{
    CampusGraph myCampus;

    myCampus.addLocation("A", 0, "building");
    myCampus.addLocation("B", 0, "building");
    myCampus.addLocation("C", 0, "building");
    myCampus.addLocation("D", 0, "building");

    myCampus.addEdge("A", "B", 1);
    myCampus.addEdge("C", "D", 1);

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

int main()
{
    printHeader("TESTING: LEVENSHTEIN DISTANCE");
    test_lev();

    printHeader("TESTING: LOCATION MANAGER");
    test_lm();

    printHeader("TESTING: HASH TABLE");
    test_hash();

    printHeader("TESTING: ADJACENCY LIST");
    test_adj();

    printHeader("TESTING: QUEUE");
    test_queue();

    printHeader("TESTING: SHORTEST PATH USING BFS");
    test_shortestPath();

    printHeader("TESTING: REACHABLE LOCATIONS");
    test_reachable();

    printHeader("TESTING: DIJKSTRA");
    test_dijkstra();

    printHeader("TESTING: PATH CACHE");
    test_pathCache();

    printHeader("TESTING: NO PATH CASE");
    test_noPath();

    printHeader("TESTING: COMPLEXITY");
    test_complexity();

    return 0;
}
