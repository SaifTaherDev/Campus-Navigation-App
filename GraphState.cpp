#include "GraphState.h"
#include <stdexcept>

// Initializes all entries in visited, parent, and distance Vectors to -1
void GraphState::initialize(int n){
    visited = Vector<bool>(n, false);
    parent = Vector<int>(n, -1);     // -1 used as sentinel value, valid values >= 0
    distance = Vector<int>(n, -1);   
}

// If a new vertex is added, this is called to expand the GraphState exactly up to the needed size
void GraphState::expandIfNeeded(int n){
    int oldSize = visited.getSize(); // instead of calling getSize() multiple times

    if(oldSize >= n) return; // No need to expand

    // Initializes 3 new vectors with the new size
    Vector<bool> newV(n, false);
    Vector<int> newP(n, -1);
    Vector<int> newD(n, -1);

    // Copies entries over from old Vectors to new Vectors
    for(int i = 0; i < oldSize; i++){
        newV[i] = visited[i];
        newP[i] = parent[i];
        newD[i] = distance[i];
    }

    // Reassigns this object's Vectors from the old ones to the new ones
    visited = newV;
    parent = newP;
    distance = newD;

}

// Marks all nodes as not visited in preparation for a new BFS query; used in GraphState::resetAll()
void GraphState::resetVisited(){
    for(int i = 0; i < visited.getSize(); i++){
        visited[i] = false;
    }
}

// Marks the given node as visited; if node ID is invalid, throws exception
void GraphState::markVisited(int id){
    if(id < 0 || id >= visited.getSize()){
        throw std::out_of_range("Invalid node ID");
    }

    visited[id] = true;
}

// Checks if the given node is visited; if node ID is invalid, throws exception
bool GraphState::isVisited(int id) const{
    if(id < 0 || id >= visited.getSize()){  
        throw std::out_of_range("Invalid node ID");
    }

    return visited[id];
}

// Marks all nodes as parentless in preparation for a new BFS query; used in GraphState::resetAll()
void GraphState::resetParent(){
    for(int i = 0; i < parent.getSize(); i++){
        parent[i] = -1;
    }
}

// Sets the Parent for the given 'childID' equal to 'ParentID'; if either ID is invalid, throws exception
void GraphState::setParent(int childID, int parentID){
    if(childID < 0 || childID >= parent.getSize() || parentID < -1 || parentID >= parent.getSize()){
        throw std::out_of_range("Invalid node ID");
    }

    parent[childID] = parentID; 
}

// Returns the parentID of the given child; if child's ID is invalid, throws exception
int GraphState::getParent(int childID) const{
    if(childID < 0 || childID >= parent.getSize()){   
        throw std::out_of_range("Invalid node ID");
    }
    return parent[childID];
}

// Resets distance entries for all nodes in preparation for a new BFS query; used in GraphState::resetAll()
void GraphState::resetDistance(){
    for(int i = 0; i < distance.getSize(); i++){
        distance[i] = -1;
    }
}

// Setter for distance of given ID; if ID is invalid, throws exception
void GraphState::setDistance(int id, int value){
    if(id < 0 || id >= distance.getSize()){    
        throw std::out_of_range("Invalid node ID");
    }

    distance[id] = value; 
}

// Returns distance of given ID; if ID is invalid, throws exception 
int GraphState::getDistance(int id) const{
    if(id < 0 || id >= distance.getSize()){    
        throw std::out_of_range("Invalid node ID");
    }

    return distance[id];
}

// Used in CampusGraph::findShortestPath() to prepare GraphState object for new BFS query
void GraphState::resetAll(){
    resetVisited();
    resetParent();
    resetDistance();
}

// Getter for the size of GraphState's Vectors
int GraphState::getSize() const
{
    return visited.getSize();
}