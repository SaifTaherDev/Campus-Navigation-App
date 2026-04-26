#include <stdexcept>
#include "LocationManager.h"

// add loc & return its id
int LocationManager::addLocation(const std::string& name, const std::string& type, const std::string& section, const std::string& code, int level) {
    // Checking if Loc. already exists is delegated to CampusGraph::addLocation
    GraphNode newNode = GraphNode(name, type, section, level, code);
    newNode.setId(locations.getSize());
    locations.push_back(newNode);
    return newNode.getId();
}

// get loc name by id in O(1)
std::string LocationManager::getLocationName(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].getName();
}

std::string LocationManager::getLocationCode(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].getCode();
}

int LocationManager::getLocationLevel(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].getLevel();
}

std::string LocationManager::getLocationType(int id) const {
    if (id < 0 || id >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID");
    }
    return locations[id].getType();
}

bool LocationManager::isCrossLevel(int id1, int id2) const {
    if (id1 < 0 || id1 >= locations.getSize() || id2 < 0 || id2 >= locations.getSize()) {
        throw std::runtime_error("Invalid Location ID(s) for cross-level check");
    }
    return locations[id1].getLevel() != locations[id2].getLevel();
}

// Getter for locations Vector size
int LocationManager::size() const {
    return locations.getSize();
}

#include <iostream>
#include <fstream>
// Write all locations to file
void LocationManager::writeAllToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Failed to open " << filename << " for writing\n";
        return;
    }
    for (int i = 0; i < locations.getSize(); ++i) {
        out << "ID: " << locations[i].getId()
            << ", Name: " << locations[i].getName()
            << ", Code: " << locations[i].getCode()
            << ", Type: " << locations[i].getType()
            << ", Section: " << locations[i].getSection()
            << ", Level: " << locations[i].getLevel() << "\n";
    }
    out.close();
}