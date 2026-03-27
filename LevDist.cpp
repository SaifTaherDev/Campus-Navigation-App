#include "LevDist.h"

int levDist(const std::string& s1, const std::string& s2)
{
    // Levenshtein distance implementation for location lookup
    int n = s1.length();
    int m = s2.length();

    Vector<Vector<int>> dp_table(n + 1, Vector<int>(m + 1));

    // Initialize last row and lost column of DP table
    for (int i = 0; i < m + 1; i++)
        dp_table[n][i] = m - i;
    for (int i = 0; i < n + 1; i++)
        dp_table[i][m] = n - i;
    
    // Build DP table bottom-up
    for (int i = n - 1; i >= 0; i--)
        for (int j = m - 1; j >= 0; j--)
        {
            if (s1[i] == s2[j]) dp_table[i][j] = dp_table[i + 1][j + 1];
            else dp_table[i][j] = 1 + std::min(std::min(dp_table[i][j + 1], dp_table[i + 1][j]), dp_table[i + 1][j + 1]);
        }

    // Top-left cell of DP table will contain answer
    return dp_table[0][0];
}