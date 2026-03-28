#include "Vector.h"


class GraphState {
    private:
    Vector<bool> visited;
    Vector<int> parent;
    Vector<int> distance;

    public:
    void initialize(int n);
    void expandIfNeeded(int n);

    void resetVisited();
    void markVisited(int id);
    bool isVisited(int id) const;

    void resetParent();
    void setParent(int childID, int parentId);
    int getParent(int id) const;

    void resetDistance();
    void setDistance(int id, int value);
    int getDistance(int id) const;

    void resetAll();
};