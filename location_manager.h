#ifndef LOCATION_MANAGER_H
#define LOCATION_MANAGER_H

#include "Vector.h"   // include your custom vector
#include <string>

using namespace std;

class LocationManager {
private:
    Vector<string> locations; // use your custom Vector

public:
    int addLocation(const string& name);
    bool hasLocation(const string& name) const;
    string getLocationName(int id) const;
    int size() const;
};

#endif