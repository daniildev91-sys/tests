#include <gtest/gtest.h>
#include "queue.h"

TEST(QueueTest, NewQueueIsEmpty) {
    Queue q;
    EXPECT_TRUE(q.isEmpty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueTest, PushIncreasesSize) {
    Queue q;
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.size(), 2u);
}

TEST(QueueTest, PopReturnsFIFO) {
    Queue q;
    q.push(10); q.push(20); q.push(30);
    EXPECT_EQ(q.pop(), 10);
    EXPECT_EQ(q.pop(), 20);
    EXPECT_EQ(q.pop(), 30);
    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, FrontDoesNotRemove) {
    Queue q;
    q.push(7);
    EXPECT_EQ(q.front(), 7);
    EXPECT_EQ(q.size(), 1u);
}

TEST(QueueTest, PopOnEmptyThrows) {
    Queue q;
    EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(QueueTest, FrontOnEmptyThrows) {
    Queue q;
    EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueueTest, ClearEmpties) {
    Queue q;
    for (int i = 0; i < 50; ++i) q.push(i);
    q.clear();
    EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, LargeVolume) {
    Queue q;
    const int N = 5000;
    for (int i = 0; i < N; ++i) q.push(i);
    for (int i = 0; i < N; ++i) ASSERT_EQ(q.pop(), i);
    EXPECT_TRUE(q.isEmpty());
}

class QueueParamTest : public ::testing::TestWithParam<int> {};
TEST_P(QueueParamTest, PushPopSingle) {
    Queue q; q.push(GetParam());
    EXPECT_EQ(q.pop(), GetParam());
}
INSTANTIATE_TEST_SUITE_P(Values, QueueParamTest,
    ::testing::Values(-1, 0, 1, 42, 9999));