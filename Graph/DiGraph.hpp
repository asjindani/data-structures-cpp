#pragma once

#include <iostream>
#include <forward_list>
#include <vector>
#include <algorithm>
#include <map>
#include <queue>
#include <functional>

#include "Graph.hpp"

using flist = std::forward_list<int>;

class DiGraph : public Graph {
    const int n; // number of vertices
    std::vector<flist> list; // adjacency list

    void validateVertex(int v) const;
    void dfs(int v, GraphSearch& search) const;
    std::vector<int> getPath(int s, int t, const std::vector<int>& parent) const;

public:
    DiGraph(int n) : n(n), list(n) {}

    // Getter Functions
    size_t size() const override;
    flist adjTo(int v) const;

    void connect(int v, int w) override;

    // Searching Algorithms
    GraphSearch dfs(int s) const;
    GraphSearch bfs(int s, std::function<void(int, int)> callback = {}) const override;

    inline std::vector<int> getPathDFS(int s, int t, const GraphSearch& search) {
        return getPath(s, t, search.parent);
    }

    inline std::vector<int> getPathBFS(int s, int t, const GraphSearch& search) {
        return getPath(s, t, search.parent);
    }

    inline std::vector<int> getDeepestPath(int s, int t) {
        auto search = dfs(s);
        return getPath(s, t, search.parent);
    }

    inline std::vector<int> getShortestPath(int s, int t) {
        auto search = bfs(s);
        return getPath(s, t, search.parent);
    }
};

// Retrieve adjacency list
flist DiGraph::adjTo(int v) const {
    return list[v];
}

// Connect two vertices by an edge
void DiGraph::connect(int v, int w) {
    validateVertex(v);
    validateVertex(w);
    list[v].push_front(w);
}

// Get the number of vertices
size_t DiGraph::size() const {
    return n;
}

void DiGraph::validateVertex(int v) const {
    if (v < 0 || v >= n)
        throw std::runtime_error("Invalid vertex");
}

// DFS Public API
GraphSearch DiGraph::dfs(int s) const {
    GraphSearch search(n, s);
    dfs(s, search);
    return search;
}

// DFS Recursive Helper
void DiGraph::dfs(int v, GraphSearch& search) const {
    search.marked[v] = true;
    for (int w : adjTo(v)) {
        if (!search.marked[w]) {
            search.parent[w] = v;
            dfs(w, search);
        }
    }
}

std::vector<int> DiGraph::getPath(int s, int t, const std::vector<int>& parent) const {
    std::vector<int> path;

    while (t != s) {
        path.push_back(t);
        t = parent[t];
    }
    
    path.push_back(t);
    std::reverse(path.begin(), path.end());
    return path;
}

GraphSearch DiGraph::bfs(int s, std::function<void(int, int)> callback) const {
    GraphSearch search(n, s);
    std::queue<int> queue;

    search.marked[s] = true;
    queue.push(s);
    search.distance[s] = 0;

    while (!queue.empty()) {
        // Get and pop vertex v
        int v = queue.front();
        queue.pop();

        // For each w adjacent to v
        for (int w : adjTo(v)) {

            // Do tasks
            if (callback)
                callback(v, w);
            
            // Add new visit to w
            if (!search.marked[w]) {
                queue.push(w);
                search.marked[w] = true;
                search.parent[w] = v;
                search.distance[w] = search.distance[v] + 1;
            }
        }
    }

    return search;
}
