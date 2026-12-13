#pragma once
#include <cstddef>
#include <stdexcept>

class Queue {
public:
    Queue() = default;
    ~Queue() = default;

    void   push(int value);
    int    pop();
    int    front() const;
    bool   isEmpty() const;
    size_t size() const;
    void   clear();
};
