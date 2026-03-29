#include "GraphState.h"
#include <stdexcept>

void GraphState::initialize(int n){
    visited = Vector<bool>(n, false);
    parent = Vector<int>(n, -1);     // -1 used as sentinel value, valid values >= 0
    distance = Vector<int>(n, -1);   
}

void GraphState::expandIfNeeded(int n){
    int oldSize = visited.getSize(); // instead of calling getSize() multiple times

    if(oldSize>=n) return; // No need to expand

    Vector<bool> newV(n, false);
    Vector<int> newP(n, -1);
    Vector<int> newD(n, -1);

    for(int i=0; i<oldSize; i++){
        newV[i] = visited[i];
        newP[i] = parent[i];
        newD[i] = distance[i];
    }

    visited = newV;
    parent = newP;
    distance = newD;

}

void GraphState::resetVisited(){
    for(int i=0; i<visited.getSize(); i++){
        visited[i] = false;
    }
}

void GraphState::markVisited(int id){
    if(id<0 || id >= visited.getSize()){
        throw std::out_of_range("Invalid node id");
    }

    visited[id] = true;
}

bool GraphState::isVisited(int id) const{
    if(id<0 || id >= visited.getSize()){  
        throw std::out_of_range("Invalid node id");
    }

    return visited[id];
}

void GraphState::resetParent(){
    for(int i=0; i<parent.getSize(); i++){
        parent[i] = -1;
    }
}

void GraphState::setParent(int childID, int parentId){
    if(childID<0 || childID >= parent.getSize()){
        throw std::out_of_range("Invalid node id");
    }

    parent[childID] = parentId; 
}

int GraphState::getParent(int id) const{
    if(id<0 || id >= parent.getSize()){   
        throw std::out_of_range("Invalid node id");
    }
    return parent[id];
}

void GraphState::resetDistance(){
    for(int i=0; i<distance.getSize(); i++){
        distance[i] = -1;
    }
}

void GraphState::setDistance(int id, int value){
    if(id<0 || id >= distance.getSize()){    
        throw std::out_of_range("Invalid node id");
    }

    distance[id] = value; 
}

int GraphState::getDistance(int id) const{
    if(id<0 || id >= distance.getSize()){    
        throw std::out_of_range("Invalid node id");
    }

    return distance[id];
}

void GraphState::resetAll(){
    resetVisited();
    resetParent();
    resetDistance();
}

int GraphState::getSize() const
{
    return visited.getSize();
}