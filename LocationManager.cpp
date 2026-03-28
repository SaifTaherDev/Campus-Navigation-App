#include <stdexcept>
#include "LocationManager.h"

LocationManager::LocationManager() { }

LocationManager::LocationManager(Vector<std::string> locations) : locations(locations) {   }

LocationManager::LocationManager(int n)
{
    this->locations = Vector<std::string>(n);
}

LocationManager::~LocationManager()
{
    this->locations.clear();
}

// add loc & return its id
int LocationManager::addLocation(const std::string& name) {
    for (int i = 0; i < locations.getSize(); i++) { // loop through existing locations
        if (locations[i] == name) { // check if location already exists 
            return i; // if exist return id
        } 
    }
    locations.push_back(name);  // add new loc to vec
    return locations.getSize() - 1; // return id of new loc added 
} 

// check if loc exists 
int LocationManager::hasLocation(const std::string& name) const {
    for (int i = 0; i < locations.getSize(); i++) { // loop through all locs 
        if (locations[i] == name) { // compare every loc with its given name
            return i; // if found return index of location
        }
    }
    return -1; // loc not found
}

// get loc name by id
std::string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) { //check if ID is invalid
        throw std::runtime_error("Invalid Location ID");
        return "Invalid Location ID";
    }
    return locations[id]; //  // return the location name at the given ID
}


int LocationManager::size() const {
    return locations.getSize(); // return size of vec
}