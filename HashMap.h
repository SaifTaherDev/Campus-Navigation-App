#include 'Vector.h'
#include <string>
#include <stdexcept> // if we throw an exception

using namespace std;

template <typename K, typename V>
struct Pair{
    K key;
    V value;

    Pair(const K& k, const V& v) : key(k), value(v) {}
};

class HashMap{
    private:
    int hashFunction(const string& key) const;
    Vector<Vector<Pair<string, int>>> table; // chaining for collision resolution
    int capacity;

    public:
    HashMap(int cap = 100){
        capacity =cap; 
        table = Vector<Vector<Pair<string, int>>>(cap); 
    } 
    void insert(const string& key, const int value);
    bool contains(const string& key) const;
    int search(const string& key) const;

}; 

int HashMap::hashFunction(const string& key) const {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % capacity;
    }
    return hash;
}

void HashMap::insert(const string& key, const int value){
    int index = hashFunction(key);
    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            table[index][i].value = value; // Update existing key
            return;
        }
    }
    table[index].push_back(Pair<string, int>(key, value)); // Insert new key-value pair
}

bool HashMap::contains(const string& key) const {
    int index = hashFunction(key);
    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            return true; // Key found
        }
    }
    return false; // Key not found
}



int HashMap::search(const string& key) const {
    int index = hashFunction(key);

    for (int i=0; i < table[index].getSize(); ++i) {
        if (table[index][i].key == key) {
            return table[index][i].value; // return value associated with key
        }
    }
    throw runtime_error("Key not found"); // or we can just return -1
}
