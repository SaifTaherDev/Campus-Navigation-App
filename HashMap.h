#ifndef HASHMAP_H
#define HASHMAP_H

#include "Vector.h"
#include <string>
#include <stdexcept> // if we throw an exception

template <typename K, typename V>
struct Pair{
    K key;
    V value;

    Pair() : key(K()), value(V()) {} // default constructor
    Pair(const K& k, const V& v) : key(k), value(v) {}
};

class HashMap{
    private:
    int hashFunction(const std::string& key) const;
    Vector<Vector<Pair<std::string, int>>> table; // chaining for collision resolution
    int capacity;

    public:
    HashMap(int cap = 100){
        capacity = cap; 
        table = Vector<Vector<Pair<std::string, int>>>(cap); 
    } 
    void insert(const std::string& key, const int value);
    bool contains(const std::string& key) const;
    int search(const std::string& key) const;

}; 

inline int HashMap::hashFunction(const std::string& key) const {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % capacity;
    }
    return hash;
}

inline void HashMap::insert(const std::string& key, const int value){
    int index = hashFunction(key);
    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            table[index][i].value = value; // Update existing key
            return;
        }
    }
    table[index].push_back(Pair<std::string, int>(key, value)); // Insert new key-value pair
}

inline bool HashMap::contains(const std::string& key) const {
    int index = hashFunction(key);
    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            return true; // Key found
        }
    }
    return false; // Key not found
}

inline int HashMap::search(const std::string& key) const {
    int index = hashFunction(key);

    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            return table[index][i].value; // return value associated with key
        }
    }
    throw std::runtime_error("Key not found"); // always wrap any search queries around a try-catch block
}

#endif // HASHMAP_H
