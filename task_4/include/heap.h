#pragma once
#include <cstddef>
#include <vector>
#include <stdexcept>

class Heap {
public:
    void push(int value) {
        data_.push_back(value);
        siftUp(data_.size() - 1);
    }
    int pop() {
        if (data_.empty()) throw std::out_of_range("Heap::pop on empty");
        int result = data_.front();
        data_.front() = data_.back();
        data_.pop_back();
        if (!data_.empty()) siftDown(0);
        return result;
    }
    int top() const {
        if (data_.empty()) throw std::out_of_range("Heap::top on empty");
        return data_.front();
    }
    bool   isEmpty() const { return data_.empty(); }
    size_t size()    const { return data_.size(); }
    void   clear()         { data_.clear(); }

private:
    std::vector<int> data_;

    void siftUp(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (data_[parent] <= data_[i]) break;
            std::swap(data_[parent], data_[i]);
            i = parent;
        }
    }
    void siftDown(size_t i) {
        size_t n = data_.size();
        while (true) {
            size_t l = 2 * i + 1, r = 2 * i + 2, m = i;
            if (l < n && data_[l] < data_[m]) m = l;
            if (r < n && data_[r] < data_[m]) m = r;
            if (m == i) break;
            std::swap(data_[i], data_[m]);
            i = m;
        }
    }
};