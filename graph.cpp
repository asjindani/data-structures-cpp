#include "Graph/DiGraph.hpp"
#include "Graph/UndirectedGraph.hpp"

int main() {
    DiGraph graph(3);

    graph.connect(0, 2);
    graph.connect(0, 1);
    graph.connect(1, 2);
    graph.connect(2, 0);

    graph.dfs(0);
    graph.bfs(0);

    std::cout << "Path: ";
    for (int v : graph.getPath(0, 2))
        std::cout << v << " -> ";
    std::cout << "\b\b\b  \n";

    std::cout << "Shortest Path: ";
    for (int v : graph.getShortestPath(0, 2))
        std::cout << v << " -> ";
    std::cout << "\b\b\b  \n";
}