#include <vector>

struct GraphSearch {
    int source;
    std::vector<bool> marked;
    std::vector<int> parent;
    std::vector<int> distance;
    GraphSearch(int n, int s) : source(s), marked(n, false), parent(n), distance(n) {}
};