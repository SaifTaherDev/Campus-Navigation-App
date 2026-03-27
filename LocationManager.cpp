#include "LocationManager.h"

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
bool LocationManager::hasLocation(const std::string& name) const {
    for (int i = 0; i < locations.getSize(); i++) { // loop through all locs 
        if (locations[i] == name) { // compare every loc with its given name
            return true; // if found return true
        }
    }
    return false; // loc not found
}

// get loc name by id
std::string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) { //check if ID is invalid
        return "Invalid ID";
    }
    return locations[id]; //  // return the location name at the given ID
}


int LocationManager::size() const {
    return locations.getSize(); // return size of vec
}