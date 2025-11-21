#pragma once

#include <iostream>

class Graph {
    virtual void connect(int, int) = 0;
    virtual size_t size() const = 0;
};