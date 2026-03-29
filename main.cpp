#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "LocationManager.h"
#include "AdjacencyList.h"
#include "Queue.h"
#include "CampusGraph.h"

void printHeader(const std::string& title)
{
    std::cout << "\n============================================\n";
    std::cout << title << "\n";
    std::cout << "============================================\n";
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
    catch (const std::runtime_error& e) {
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
// This fnxn tests both complexity tracking and BFS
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

    myCampus.comp_report(0);
    
    std::string pairs[4][2] = {{"A", "C"}, {"A", "D"}, {"A", "E"}, {"B", "E"} };
    Vector<Vector<std::string>> paths;

    // Paths should be, in order: A → C, C → A, A → C → D, D → C → A,
    // A → C → E, E → C → A, (B → D → E OR B → C → E), (E → D → B OR E → C → B)

    int curr_index;
    for (int i = 0; i < 4; i++)
    {
        paths.push_back(myCampus.findShortestPath(pairs[i][0], pairs[i][1]));
        curr_index = paths.getSize() - 1;

        std::cout << "\n\nShortest path between " << pairs[i][0] << " and " << pairs[i][1] << " is: ";
        for (int j = 0; j < paths[curr_index].getSize(); j++)
        {
            std::cout << paths[curr_index][j];
            if (j != paths[curr_index].getSize() - 1) std::cout << " → ";
            else std::cout << "\n";
        }
        std::cout << pairs[i][1] << " is " << myCampus.getDist(pairs[i][1]) << " units away from " << pairs[i][0] << '\n';
        myCampus.comp_report(1); myCampus.comp_report(2); myCampus.reset_comp(); 

        paths.push_back(myCampus.findShortestPath(pairs[i][1], pairs[i][0]));
        curr_index++;
        
        std::cout << "\n\nShortest path between " << pairs[i][1] << " and " << pairs[i][0] << " is: ";
        for (int j = 0; j < paths[curr_index].getSize(); j++)
        {
            std::cout << paths[curr_index][j];
            if (j != paths[curr_index].getSize() - 1) std::cout << " → ";
            else std::cout << "\n";
        }
        std::cout << pairs[i][0] << " is " << myCampus.getDist(pairs[i][0]) << " unit(s) away from " << pairs[i][1] << '\n';
        myCampus.comp_report(1); myCampus.comp_report(2); myCampus.reset_comp();
    }

    myCampus.comp_report(3);
}

void test_reachable()
{
    CampusGraph myCampus;

    // Adding all 5 locations to the graph
    for (const auto &s: {"A", "B", "C", "D", "E"})
        myCampus.addLocation(s);

    // A connects to C
    myCampus.addEdge("A", "C");

    // C connects to B, D, and E 
    for (const auto &s: {"B", "D", "E"})
        myCampus.addEdge("C", s);

    // D connects to B and E
    for (const auto &s: {"B", "E"})
        myCampus.addEdge("D", s);

    // F is isolated, so no edges connect it to the rest of the graph
    myCampus.addLocation("F");

    myCampus.comp_report(0);

    // We test 3 sources
    std::string sources[] = {"A", "C", "F"};
    Vector<Vector<std::string>> results;

    // Expected:
    // A: Should reach C, B, D, E 
    // C: Should reach A, B, D, E 
    // F: Isolated

    int curr_index;

    // Loop through each source/from and we run getReachableLocations on it
    for (int i = 0; i < 3; i++)
    {
        // Storing the result of getReachableLocations from sources[i]
        results.push_back(myCampus.getReachableLocations(sources[i]));
        curr_index = results.getSize() - 1;

        std::cout << "\n\nReachable from " << sources[i] << ": ";

        // Printing each reachable location in BFS traversal order (separated by commas)
        for (int j = 0; j < results[curr_index].getSize(); j++)
        {
            std::cout << results[curr_index][j];
            if (j != results[curr_index].getSize() - 1) std::cout << ",";
            else std::cout << "\n";
        }

        // The total count, so we can verify the expected number of reachable locations
        std::cout << "Total: " << results[curr_index].getSize() << " locations reachable from " << sources[i] << '\n';
        myCampus.comp_report(1); myCampus.reset_comp();
    }

    myCampus.comp_report(3);
}

void test_complexity()
{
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
    std::cout << "Node Visits: " << comp.getNodeVisits() << '\n';
    std::cout << "Edge Traversals: " << comp.getEdgeTraversals() << '\n';
    std::cout << "Total Operations: " << comp.getOperations() << '\n';

    // display report
    comp.displayReport();

    // test reset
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

    printHeader("TESTING: SHORTEST PATH (BFS)");
    test_shortestPath();

    printHeader("TESTING: REACHABLE");
    test_reachable();

    printHeader("TESTING: COMPLEXITY");
    test_complexity();

    return 0;
}
