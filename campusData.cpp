#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Node.h"
#include "Vector.h"
#include "CampusGraph.h"

Vector <GraphNode> nodes;

std::string trim(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void loadNodes(CampusGraph& graph, const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Failed to open file: " << filename << '\n';
        return;
    }

    std::string line;

    // Skip the header row
    std::getline(file, line);

    while (std::getline(file, line))
    {
        if (line.empty()) continue;

        std::stringstream ss(line);

        std::string name, type, levelStr, section, code;

        std::getline(ss, section, ',');
        std::getline(ss, name, ',');
        std::getline(ss, code, ',');
        std::getline(ss, type, ',');
        std::getline(ss, levelStr, ',');

        // Safely parsing level to prevent crashes on empty/invalid cells
        int level = 0;
        try {
            level = std::stoi(trim(levelStr));
        } catch (...) {
            level = 0;
        }

        // Calling the graph to store the location instead of putting it in a disconnected vector
        graph.addLocation(trim(name), trim(type), trim(section), trim(code), level);
    }
}

// There are 5 files that contain the nodes; plaza, first, second, classes, and stairs