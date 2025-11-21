#pragma once

#include <iostream>

class Graph {
public:
    virtual void connect(int, int) = 0;
    virtual size_t size() const = 0;
    virtual void bfs(int, std::function<void(int, int)> = {}) = 0;
};