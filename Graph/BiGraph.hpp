#pragma once

#include "DiGraph.hpp"

class BiGraph : public DiGraph {
public:
    BiGraph(int n) : DiGraph(n) {}
    void connect(int v, int w) {
        DiGraph::connect(v, w);
        DiGraph::connect(w, v);
    }
};