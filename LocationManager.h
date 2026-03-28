#ifndef LOCATION_MANAGER_H
#define LOCATION_MANAGER_H

#include "Vector.h"   
#include <string>

class LocationManager {
private:
    Vector<std::string> locations;

public:
    // Removed the extra constructors because locations should
    // only be added through CampusGraph::addLocation, so we can
    // keep control over how IDs are assigned and how the HashMap stays in sync.

    int addLocation(const std::string& name);

    // hasLocation was also removed as it does lookup.
    // Lookup should only be done with HashMap so moved to CampusGraph.
    std::string getLocationName(int id) const;
    int size() const;
};

#endif // LOCATION_MANAGER_H