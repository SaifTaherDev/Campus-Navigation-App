#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "Queue.h"
#include "CampusGraph.h"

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
    
    int id1 = lm.addLocation("Library");
    int id2 = lm.addLocation("SU Help Desk");
    int id3 = lm.addLocation("Sports Complex");

    std::cout << "IDs assigned:\n";
    std::cout << "Library: " << id1 << "\n";
    std::cout << "SU Help Desk: " << id2 << "\n";
    std::cout << "Sports Complex: " << id3 << "\n";

    // Getting location name by id
    std::cout << "Location with ID 1: " << lm.getLocationName(1) << "\n"; 

    // Testing invalid ID access
    try {
        std::cout << "Location with invalid ID 10: " << lm.getLocationName(10) << "\n";
    }
    catch (const std::out_of_range& e) {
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

    for (const std::string &s: tests)
    {
        if(table.contains(s))
            std::cout << "Table contains " << s;
        else
            std::cout << "Table does not contain " << s;

        std::cout << '\n';
    }

    for (const std::string &s: tests)
    {
        try{
            int val = table.search(s);
            std::cout << "The value for " << s << " is " << val;
        } catch(std::exception e)
        {
            std::cout << "The table does not contain " << s;
        }
        std::cout << '\n';
    }

}

void test_adj() {
    AdjacencyList a;

    a.initialize(3);

    a.addEdge(0, 1, 5);
    a.addEdge(0, 2, 3);
    a.addEdge(1, 2, 2);

    std::cout << "Adjacency List:\n";
    a.display();

    std::cout << "\nNeighbors of 0:\n";
    Vector<Edge> neighbors = a.getNeighbors(0);

    for (int i = 0; i < neighbors.getSize(); i++) {
        std::cout << "to = " << neighbors[i].getTo()
                  << ", weight = " << neighbors[i].getWeight() << "\n";
    }

    std::cout << "\nHas edge 0 -> 1? "
              << (a.hasEdge(0, 1) ? "Yes" : "No") << "\n";

    std::cout << "Has edge 2 -> 1? "
              << (a.hasEdge(2, 1) ? "Yes" : "No") << "\n";
}

void test_queue() {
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

// Test shortest path via this graph:
// https://drive.google.com/file/d/1wvpOML2-_EfDISo6HGbxv1vUTO-hix4Q/view?usp=sharing
void test_shortestPath()
{
    CampusGraph myCampus;

    for (const auto &s: {"A", "B", "C", "D", "E"})
        myCampus.addLocation(s);

    myCampus.addEdge("A", "C");

    for (const auto &s: {"B", "D", "E"})
        myCampus.addEdge("C", s);

    for (const auto &s: {"B", "E"})
        myCampus.addEdge("D", s);

    
    std::string pairs[4][2] = {{"A", "C"}, {"A", "D"}, {"A", "E"}, {"B", "E"} };
    Vector<Vector<std::string>> paths;

    // Paths should be, in order: A → C, C → A, A → C → D, D → C → A,
    // A → C → E, E → C → A, (B → D → E OR B → C → E), (E → D → B OR E → C → B)
    for (const auto &p: pairs)
    {
        paths.push_back(myCampus.findShortestPath(p[0], p[1]));
        paths.push_back(myCampus.findShortestPath(p[1], p[0]));
    }

    for (int i = 0; i < 4; i++)
    {
        std::cout << "Shortest path between " << pairs[i][0] << " and " << pairs[i][1] << " is: ";
        for (int j = 0; j < paths[2 * i].getSize(); j++)
        {
            std::cout << paths[2 * i][j];
            if (j != paths[2 * i].getSize() - 1) std::cout << " → ";
            else std::cout << "\n";
        }

        std::cout << "Shortest path between " << pairs[i][1] << " and " << pairs[i][0] << " is: ";
        for (int j = 0; j < paths[2 * i + 1].getSize(); j++)
        {
            std::cout << paths[2 * i + 1][j];
            if (j != paths[2 * i + 1].getSize() - 1) std::cout << " → ";
            else std::cout << "\n";
        }

        std::cout << '\n';
    }
}

int main()
{
    // // testing Levenshtein distance
    // test_lev();
    // std::cout << '\n' << '\n';

    // // testing location manager function
    // test_lm();
    // std::cout << '\n' << '\n';

    // // testing hash table
    // test_hash();
    // std::cout << '\n' << '\n';

    // // testing AdjacencyList
    // test_adj();
    // std::cout << '\n' << '\n';

    // // testing Queue
    // test_queue();

    // testing BFS shortest path
    test_shortestPath();

    // testing complexity.cpp
    // create object
    Complexity comp;

    // simulate some operations
    comp.countNodeVisit(5);        // visited 5 nodes
    comp.countEdgeTraversal(8);    // traversed 8 edges
    comp.countOperation(20);       // 20 general operations

    
    comp.countNodeVisit(3);
    comp.countEdgeTraversal(4);
    comp.countOperation(10);

    // print individual values
    cout << "Node Visits: " << comp.getNodeVisits() << endl;
    cout << "Edge Traversals: " << comp.getEdgeTraversals() << endl;
    cout << "Total Operations: " << comp.getOperations() << endl;

    // display report
    comp.displayReport();

    // test reset
    comp.reset();
    cout << "\nAfter reset:\n";
    comp.displayReport();


    return 0;
}
