#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "LocationManager.h"
#include "HashMap.h"
#include "AdjacencyList.h"
#include "queue.h"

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

    // Inserting duplicate location
    int duplicateId = lm.addLocation("Library");
    std::cout << "Duplicate Library ID: " << duplicateId << " (should be same as first Library ID)\n";

    // checking if it exists 
    std::cout << "Has Library? " << (lm.hasLocation("Library") ? "Yes" : "No") << "\n";
    std::cout << "Has SU Help Desk? " << (lm.hasLocation("SU Help Desk") ? "Yes" : "No") << "\n";

    // Getting location name by id
    std::cout << "Location with ID 1: " << lm.getLocationName(1) << "\n"; 
    std::cout << "Location with invalid ID 10: " << lm.getLocationName(10) << "\n"; // should be invalid id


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

int main()
{
    // testing Levenshtein distance
    test_lev();
    std::cout << '\n' << '\n';

    // testing location manager function
    test_lm();
    std::cout << '\n' << '\n';

    // testing hash table
    test_hash();
    std::cout << '\n' << '\n';

    // testing AdjacencyList
    test_adj();
    std::cout << '\n' << '\n';

    // testing Queue
    test_queue();

    return 0;
}
