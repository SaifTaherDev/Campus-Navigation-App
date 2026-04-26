#pragma once
#ifndef NODE_H
#define NODE_H
#include <string>

class GraphNode {
private:
    int id; // ID based on hash
    std::string name;
    std::string code; // e.g. P147
    std::string type;   // "building", "gate", "facility"
    int level;          // floor number
    std::string section; // Departments

public:
    GraphNode() : id(-1), name(""), type(""), level(0), section("") {}
    //GraphNode(const std::string& n) : id(-1), name(n), type(""), level(0), section("") {}
    GraphNode(const std::string& c) : id(-1), name(""), type(""), level(0), section(""), code(c) {}
    GraphNode(const std::string &n, const std::string &c) : id(-1), name(n), type(""), level(0), section(""), code(c) {}
    GraphNode(const std::string& n, const std::string& t, const std::string& s, int l, const std::string& c) : 
    id(-1), name(n), type(t), level(l), section(s), code(c) {}
    std::string getName() const { return name; }
    std::string getCode() const { return code; }
    std::string getType() const { return type; }
    int getLevel() const { return level; }
    std::string getSection() const { return section; }
    int getId() const { return id; }
    void setId(int newId) { id = newId; }
    void setName(const std::string& newName) { name = newName; }
    void setCode(const std::string& newCode) { code = newCode; }
    void setType(const std::string& newType) { type = newType; }
    void setLevel(int newLevel) { level = newLevel; }
    void setSection(const std::string& newSection) { section = newSection; }
}; 

#endif // NODE_H