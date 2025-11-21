#pragma once

#include <iostream>
#include <forward_list>
#include <vector>
#include <algorithm>
#include <map>
#include <queue>
#include <functional>

#include "Graph.hpp"

class DiGraph : public Graph {

    // Vertex Count
    const int n;

    // Adjacency List
    std::vector<std::forward_list<int>> list;

    std::map<int, std::vector<bool>> visits;
    std::map<int, std::vector<int>> parents;
    std::map<int, std::vector<int>> edgeTos;

public:

    DiGraph(int n) : n(n), list(n) {}

    void connect(int v, int w) override {
        validateVertex(v);
        validateVertex(w);
        list[v].push_front(w);
    }

    size_t size() const override {
        return n;
    }

    std::vector<int> dfs(int s) {
        std::vector<bool> marked(n, false);
        std::vector<int> parent(n, -1);
        dfs(s, marked, parent);
        visits[s] = marked;
        parents[s] = parent;
        return parent;
    }

    std::vector<int> getPath(int s, int t) {
        std::vector<int> parent(n);
        if (parents.count(s))
            return getPath(s, t, parents[s]);
        else if (edgeTos.count(s))
            return getPath(s, t, edgeTos[s]);
        else
            throw std::runtime_error("Run DFS or BFS before getPath");
    }

    std::vector<int> getShortestPath(int s, int t) {
        if (edgeTos.count(s))
            return getPath(s, t, edgeTos[s]);
        else
            throw std::runtime_error("Run BFS first to evaluate path");
    }

    std::forward_list<int> adj(int v) const {
        return list[v];
    }

    void bfs(int s, std::function<void(int, int)> callback = {}) override {
        std::vector<bool> marked(n, false);
        std::vector<int> edgeTo(n);
        std::vector<int> distTo(n);
        std::queue<int> queue;

        marked[s] = true;
        queue.push(s);
        distTo[s] = 0;

        while (!queue.empty()) {
            int v = queue.front();
            queue.pop();
            for (int w : adj(v)) {
                if (callback)
                    callback(v, w);
                if (!marked[w]) {
                    queue.push(w);
                    marked[w] = true;
                    edgeTo[w] = v;
                    distTo[w] = distTo[v] + 1;
                }
            }
        }

        edgeTos[s] = edgeTo;
    }

private:

    void validateVertex(int v) const {
        if (v < 0 || v >= n)
            throw std::runtime_error("Invalid vertex");
    }

    void dfs(int v, std::vector<bool>& marked, std::vector<int>& parent) {
        marked[v] = true;
        for (int w : adj(v)) {
            if (!marked[w]) {
                parent[w] = v;
                dfs(w, marked, parent);
            }
        }
    }

    std::vector<int> getPath(int s, int t, std::vector<int>& parent) {
        std::vector<int> path;

        while (t != s) {
            path.push_back(t);
            t = parent[t];
        }
        
        path.push_back(t);
        std::reverse(path.begin(), path.end());
        return path;
    }
};