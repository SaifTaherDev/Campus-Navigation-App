#include <stdexcept>
#include "LocationManager.h"

int LocationManager::addLocation(const std::string& name, int level, const std::string& type) {
    locations.push_back(Location(name, level, type));
    return locations.getSize() - 1;
} 

std::string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].name;
}

int LocationManager::getLocationLevel(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].level;
}

std::string LocationManager::getLocationType(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].type;
}

bool LocationManager::isCrossLevel(int id1, int id2) const {
    if (id1 < 0 || id1 >= locations.getSize() || id2 < 0 || id2 >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID(s) for cross-level check");
    }
    return locations[id1].level != locations[id2].level;
}

int LocationManager::size() const {
    return locations.getSize();
}