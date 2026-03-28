#ifndef LOCATION_MANAGER_H
#define LOCATION_MANAGER_H

#include "Vector.h"   
#include <string>

class LocationManager {
private:
    Vector<std::string> locations; 

public:
    int addLocation(const std::string& name);
    bool hasLocation(const std::string& name) const;
    std::string getLocationName(int id) const;
    int size() const;
};

#endif