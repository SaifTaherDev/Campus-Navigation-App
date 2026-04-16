#ifndef LOCATION_H
#define LOCATION_H

#include <string>

struct Location {
    std::string name;
    int level;
    std::string type;
    
    // Constructors
    Location() : name(""), level(0), type("") {}
    Location(const std::string& n, int lvl, const std::string& t) 
        : name(n), level(lvl), type(t) {}
};

#endif