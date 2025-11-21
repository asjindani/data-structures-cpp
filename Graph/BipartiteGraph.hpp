#include <vector>
#include <queue>
#include <set>

#include "Graph.hpp"

class BipartiteGraph {
private:
    int n;

public:

    // Validate if a given graph is bipartite using the two-colorable property
    static bool validate(Graph& graph, std::set<int>& set1, std::set<int>& set2) {
        const int n = graph.size();
        if (n == 0) return true;

        bool result = true;

        std::vector<int> color(n, -1);
        color[0] = 0;
        set1.insert(0);

        // This is executed in each BFS iteration
        auto validateCallback = [&](int v, int w) {
            if (color[w] == -1) {
                if (color[v] == 0) {
                    color[w] = 1;
                    set2.insert(w);
                } else {
                    color[w] = 0;
                    set1.insert(w);
                }
            } else if (color[w] == color[v]) {
                result = false;
            }
        };
        
        graph.bfs(0, validateCallback);
        return result;
    }

private:
};