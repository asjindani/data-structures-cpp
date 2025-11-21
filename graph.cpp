#include <iostream>
#include <iterator>
#include <set>

#include "Graph/DiGraph.hpp"
#include "Graph/UndirectedGraph.hpp"
#include "Graph/BipartiteGraph.hpp"

std::ostream& operator<<(std::ostream& out, const std::set<int>& s) {
    if (s.empty())
        return out << "{}";
    
    out << '{';
    for (const auto& v : s)
        std::cout << v << ", ";
    out << "\b\b}";

    return out;
}

int main() {
    DiGraph graph(3);

    graph.connect(0, 2);
    graph.connect(0, 1);
    graph.connect(1, 2);
    graph.connect(2, 0);

    auto dfs = graph.dfs(0);
    auto bfs = graph.bfs(0);

    std::cout << "Deepest Path: ";
    for (int v : graph.getDeepestPath(0, 2))
        std::cout << v << " -> ";
    std::cout << "\b\b\b  \n";

    std::cout << "Shortest Path: ";
    for (int v : graph.getShortestPath(0, 2))
        std::cout << v << " -> ";
    std::cout << "\b\b\b  \n";

    UndirectedGraph graph2(4);

    graph2.connect(0, 1);
    graph2.connect(1, 2);
    graph2.connect(2, 3);
    graph2.connect(3, 0);

    std::set<int> s1, s2;

    bool isBipartite = BipartiteGraph::validate(graph2, s1, s2);

    if (isBipartite) {
        std::cout << "The graph is bipartite" << std::endl;
        std::cout << "\tPartition 1: " << s1 << std::endl;
        std::cout << "\tPartition 2: " << s2 << std::endl;
    } else {
        std::cout << "The graph is not bipartite" << std::endl;
    }
}