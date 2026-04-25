#ifndef PATH_CACHE_H
#define PATH_CACHE_H

#include "Vector.h"
#include <string>

// Saving one path that was already found.
// The same saved path can be used in either direction when needed.
class CacheEntry {
    public:
        std::string key;
        Vector<std::string> path;
        int distanceMeters;

        CacheEntry() {
            key = "";
            distanceMeters = 0;
        }

        CacheEntry(const std::string& k, const Vector<std::string>& p, int d) {
            key = k;
            path = p;
            distanceMeters = d;
        }
};

class PathCache {
    private:
        Vector<CacheEntry> entries; // Keeping all saved paths in one list.

        // Creating one key that works for both directions of the same path.
        std::string makeKey(const std::string& from, const std::string& to) const;

        // Checking whether the requested path direction matches how the path was saved.
        bool isSavedDirection(const std::string& from, const std::string& to) const;

        // Reversing the stored path when the user asks for it from the other side.
        Vector<std::string> reversePath(const Vector<std::string>& path) const;

    public:
        // Checking whether a path between these two locations is already saved.
        bool contains(const std::string& from, const std::string& to) const;

        // Returning the saved path, reversing it first if needed.
        Vector<std::string> getPath(const std::string& from, const std::string& to) const;

        // Returning the saved distance between two locations.
        int getDistance(const std::string& from, const std::string& to) const;

        // Saving the full path and the useful sub-paths inside it.
        // nodeDistances stores how far each node is from the start of the path.
        void store(const Vector<std::string>& path,
                   const Vector<int>& nodeDistances);

        // Clearing saved paths after the graph changes.
        void invalidate();

        // Returning the number of saved paths.
        int size() const;
};

#endif