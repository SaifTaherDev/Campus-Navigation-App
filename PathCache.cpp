#include "PathCache.h"
#include <stdexcept>

// Making one lookup key for the two locations.
// The smaller name is always placed first, so A|B and B|A become the same key.
// This lets us find the same saved path no matter which direction the user asks for.
std::string PathCache::makeKey(const std::string& from, const std::string& to) const {
    if (from <= to) {
        return from + "|" + to;
    }

    return to + "|" + from;
}

// Checking whether the requested direction matches the direction used by makeKey().
bool PathCache::isSavedDirection(const std::string& from, const std::string& to) const {
    return from <= to;
}

// Reversing a path by copying it from the end to the start.
Vector<std::string> PathCache::reversePath(const Vector<std::string>& path) const {
    int n = path.getSize();
    Vector<std::string> reversed(n);

    // Filling the new vector with the old path in reverse order.
    for (int i = 0; i < n; i++) {
        reversed[i] = path[n - 1 - i];
    }

    return reversed;
}

// Checking whether this pair of locations already has a saved path.
bool PathCache::contains(const std::string& from, const std::string& to) const {
    std::string key = makeKey(from, to);

    // Searching through the saved entries for the matching key.
    for (int i = 0; i < entries.getSize(); i++) {
        if (entries[i].key == key) {
            return true;
        }
    }

    return false;
}

// Returning the saved path for these two locations.
Vector<std::string> PathCache::getPath(const std::string& from,
                                        const std::string& to) const {
    std::string key = makeKey(from, to);

    // Finding the saved entry that belongs to this pair of locations.
    for (int i = 0; i < entries.getSize(); i++) {
        if (entries[i].key == key) {

            // Returning it directly if the user asked in the saved direction.
            if (isSavedDirection(from, to)) {
                return entries[i].path;
            }

            // Reversing it if the user asked for the opposite direction.
            return reversePath(entries[i].path);
        }
    }

    throw std::runtime_error("PathCache: entry not found for key " + key);
}

// Returning the saved distance for these two locations.
int PathCache::getDistance(const std::string& from, const std::string& to) const {
    std::string key = makeKey(from, to);

    // Searching for the entry and returning its stored distance.
    for (int i = 0; i < entries.getSize(); i++) {
        if (entries[i].key == key) {
            return entries[i].distanceMeters;
        }
    }

    throw std::runtime_error("PathCache: entry not found for key " + key);
}

// Saving the full path and the useful sub-paths inside it.
// This gives faster results when part of the same route is requested later.
void PathCache::store(const Vector<std::string>& path,
                      const Vector<int>& nodeDistances) {
    int n = path.getSize();

    if (n < 2) {
        return;
    }

    // Choosing every possible start point in the path.
    for (int i = 0; i < n - 1; i++) {

        // Choosing every possible end point after that start point.
        for (int j = i + 1; j < n; j++) {
            std::string from = path[i];
            std::string to = path[j];
            std::string key = makeKey(from, to);

            bool alreadyCached = false;

            // Checking whether this exact pair of locations is already saved.
            for (int k = 0; k < entries.getSize(); k++) {
                if (entries[k].key == key) {
                    alreadyCached = true;
                    break;
                }
            }

            if (alreadyCached) {
                continue;
            }

            // Building the smaller path from path[i] to path[j].
            int subLength = j - i + 1;
            Vector<std::string> subPath(subLength);

            for (int k = 0; k < subLength; k++) {
                subPath[k] = path[i + k];
            }

            // Getting the distance between path[i] and path[j].
            int distance = nodeDistances[j] - nodeDistances[i];

            // Saving the path in the same direction as makeKey().
            if (from <= to) {
                entries.push_back(CacheEntry(key, subPath, distance));
            } else {
                entries.push_back(CacheEntry(key, reversePath(subPath), distance));
            }
        }
    }
}

// Clearing all saved paths after the graph changes.
void PathCache::invalidate() {
    entries.clear();
}

// Returning the number of saved paths.
int PathCache::size() const {
    return entries.getSize();
}