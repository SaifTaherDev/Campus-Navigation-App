#ifndef LOCATION_MANAGER_H
#define LOCATION_MANAGER_H

#include "Vector.h" 
#include "Node.h"  
#include <string>

class LocationManager {
private:
    Vector<GraphNode> locations;

public:
    // Removed the extra constructors because locations should
    // only be added through CampusGraph::addLocation, so we can
    // keep control over how IDs are assigned and how the HashMap stays in sync.

    int addLocation(const std::string& name, const std::string& type, const std::string& section, const std::string& code, int level);

    // I also removed hasLocation as it does lookup. **Ali
    // Lookup should only be done with HashMap so moved to CampusGraph.

    // Returns name of location based on ID in O(1)
    std::string getLocationName(int id) const;

    // Returns code of location based on ID in O(1)
    std::string getLocationCode(int id) const;
    
    // Getter for location level
    int getLocationLevel(int id) const;
    
    // Getter for location type (ADD THIS LINE)
    std::string getLocationType(int id) const;
    
    // Helper to check if two locations are on different levels
    bool isCrossLevel(int id1, int id2) const;
    
    // Getter for 'locations' Vector size
    int size() const;
    // Writes all locations to a file
    void writeAllToFile(const std::string& filename) const; // Just for testing/demo purposes; does not contribute to core functionality
};

#endif // LOCATION_MANAGER_H