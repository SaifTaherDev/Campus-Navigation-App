#include <stdexcept>
#include "LocationManager.h"

// add loc & return its id
int LocationManager::addLocation(const std::string& name) {
    // Checking if Loc. already exists is delegated to CampusGraph::addLocation
    locations.push_back(name);  // add new loc to vec
    return locations.getSize() - 1; // return id of new loc added 
} 

// get loc name by id in O(1)
std::string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) { //check if ID is invalid
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id]; //  // return the location name at the given ID
}

// Getter for locations Vector size
int LocationManager::size() const {
    return locations.getSize(); // return size of vec
}