#include "location_manager.h"

int LocationManager::addLocation(const string& name) {
    for (int i = 0; i < locations.getSize(); i++) {
        if (locations[i] == name) {
            return i; 
        }
    }
    locations.push_back(name); 
    return locations.getSize() - 1; 
}

bool LocationManager::hasLocation(const string& name) const {
    for (int i = 0; i < locations.getSize(); i++) {
        if (locations[i] == name) {
            return true;
        }
    }
    return false;
}

string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        return "Invalid ID";
    }
    return locations[id];
}

int LocationManager::size() const {
    return locations.getSize();
}