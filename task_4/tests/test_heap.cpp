#include <gtest/gtest.h>
#include <algorithm>
#include <random>
#include <vector>
#include "heap.h"

TEST(HeapTest, NewHeapIsEmpty) {
    Heap h;
    EXPECT_TRUE(h.isEmpty());
    EXPECT_EQ(h.size(), 0u);
}

TEST(HeapTest, TopIsMinimum) {
    Heap h;
    h.push(5); h.push(2); h.push(7);
    EXPECT_EQ(h.top(), 2);
}

TEST(HeapTest, PopReturnsSortedOrder) {
    Heap h;
    for (int v : {5, 3, 8, 1, 9, 2}) h.push(v);
    std::vector<int> out;
    while (!h.isEmpty()) out.push_back(h.pop());
    EXPECT_EQ(out, (std::vector<int>{1, 2, 3, 5, 8, 9}));
}

TEST(HeapTest, PopOnEmptyThrows) {
    Heap h;
    EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(HeapTest, TopOnEmptyThrows) {
    Heap h;
    EXPECT_THROW(h.top(), std::out_of_range);
}

TEST(HeapTest, DuplicatesAllowed) {
    Heap h;
    for (int v : {3, 3, 1, 1, 2, 2}) h.push(v);
    EXPECT_EQ(h.pop(), 1);
    EXPECT_EQ(h.pop(), 1);
    EXPECT_EQ(h.pop(), 2);
    EXPECT_EQ(h.pop(), 2);
    EXPECT_EQ(h.pop(), 3);
    EXPECT_EQ(h.pop(), 3);
}

TEST(HeapTest, RandomStress) {
    Heap h;
    std::vector<int> ref;
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(-500, 500);
    for (int i = 0; i < 3000; ++i) {
        int v = dist(rng);
        h.push(v);
        ref.push_back(v);
    }
    std::sort(ref.begin(), ref.end());
    for (int expected : ref) ASSERT_EQ(h.pop(), expected);
    EXPECT_TRUE(h.isEmpty());
}