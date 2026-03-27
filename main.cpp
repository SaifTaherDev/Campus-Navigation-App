#include <iostream>
#include "Vector.h"
#include "LevDist.h"
#include "location_manager.h"

using namespace std;

int main()
{
    string s1("xxxxxyyt"), s2("yyyyyz");

    cout << levDist(s1, s2);

    // testing location manager function
    LocationManager lm;

    
    int id1 = lm.addLocation("Library");
    int id2 = lm.addLocation("SU Help Desk");
    int id3 = lm.addLocation("Sports Complex");

    cout << "IDs assigned:\n";
    cout << "Library: " << id1 << "\n";
    cout << "SU Help Desk: " << id2 << "\n";
    cout << "Sports Complex: " << id3 << "\n";

    // Inserting duplicate location
    int duplicateId = lm.addLocation("Library");
    cout << "Duplicate Library ID: " << duplicateId << " (should be same as first Library ID)\n";

    // checking if it exists 
    cout << "Has Library? " << (lm.hasLocation("Library") ? "Yes" : "No") << "\n";
    cout << "Has SU Help Desk? " << (lm.hasLocation("SU Help Desk") ? "Yes" : "No") << "\n";

    // Getting location name by id
    cout << "Location with ID 1: " << lm.getLocationName(1) << "\n"; 
    cout << "Location with invalid ID 10: " << lm.getLocationName(10) << "\n"; // should be invalid id


    cout << "Total locations: " << lm.size() << "\n"; // should be 3


}