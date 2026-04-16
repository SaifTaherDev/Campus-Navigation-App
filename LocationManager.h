#ifndef LOCATION_MANAGER_H
#define LOCATION_MANAGER_H

#include "Vector.h"  
#include "Location.h" 
#include <string>

class LocationManager {
private:
    Vector<Location> locations;

public:
    // Removed the extra constructors because locations should
    // only be added through CampusGraph::addLocation, so we can
    // keep control over how IDs are assigned and how the HashMap stays in sync.

    int addLocation(const std::string& name, int level, const std::string& type);
    
    // Returns name of location based on ID in O(1)
    std::string getLocationName(int id) const;
    
    // Getter for location level
    int getLocationLevel(int id) const;
    
    // Getter for location type (ADD THIS LINE)
    std::string getLocationType(int id) const;
    
    // Helper to check if two locations are on different levels
    bool isCrossLevel(int id1, int id2) const;
    
    // Getter for 'locations' Vector size
    int size() const;
};

#endif // LOCATION_MANAGER_H