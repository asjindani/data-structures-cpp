#pragma once

#include "DiGraph.hpp"

class UndirectedGraph : public DiGraph {
public:
    UndirectedGraph(int n) : DiGraph(n) {}
    void connect(int v, int w) override {
        DiGraph::connect(v, w);
        DiGraph::connect(w, v);
    }
};