#pragma once
#include <cstddef>
#include <deque>
#include <stdexcept>

class Queue {
public:
    void   push(int value)   { data_.push_back(value); }
    int    pop()             {
        if (data_.empty()) throw std::out_of_range("Queue::pop on empty");
        int v = data_.front(); data_.pop_front(); return v;
    }
    int    front() const     {
        if (data_.empty()) throw std::out_of_range("Queue::front on empty");
        return data_.front();
    }
    bool   isEmpty() const   { return data_.empty(); }
    size_t size() const      { return data_.size(); }
    void   clear()           { data_.clear(); }
private:
    std::deque<int> data_;
};