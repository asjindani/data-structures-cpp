#pragma once

#include <iostream>
#include "SearchResult.hpp"

class Graph {
public:
    virtual void connect(int, int) = 0;
    virtual size_t size() const = 0;
    virtual GraphSearch bfs(int, std::function<void(int, int)> = {}) const = 0;
};