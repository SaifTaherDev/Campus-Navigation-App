#ifndef LEVDIST_H
#define LEVDIST_H
#include <string>
#include "Vector.h"

int levDist(const std::string& s1, const std::string& s2);
// Calculates the Levenshtein distance betweemn 2 strings via DP
// this distance denotes minimum number of required operations on to string_1 to transform it to string_2 (or, equivalently, vice versa)
// will be used in the future for "closest matches" location search functionality for the end user

#endif // LEVDIST_H