#include <gtest/gtest.h>
#include "binary_tree.h"

TEST(BinaryTreeTest, NewTreeIsEmpty) {
    BinaryTree t;
    EXPECT_TRUE(t.isEmpty());
    EXPECT_EQ(t.size(), 0u);
}

TEST(BinaryTreeTest, PushAndSearch) {
    BinaryTree t;
    for (int v : {50, 30, 70, 20, 40, 60, 80}) t.push(v);
    for (int v : {50, 30, 70, 20, 40, 60, 80})
        EXPECT_TRUE(t.search(v)) << "v=" << v;
    EXPECT_EQ(t.size(), 7u);
}

TEST(BinaryTreeTest, SearchAbsent) {
    BinaryTree t;
    for (int v : {50, 30, 70}) t.push(v);
    EXPECT_FALSE(t.search(10));
    EXPECT_FALSE(t.search(35));
    EXPECT_FALSE(t.search(100));
}

TEST(BinaryTreeTest, SearchOnEmpty) {
    BinaryTree t;
    EXPECT_FALSE(t.search(0));
}

TEST(BinaryTreeTest, PopLeaf) {
    BinaryTree t;
    for (int v : {50, 30, 70, 20}) t.push(v);
    EXPECT_TRUE(t.pop(20));
    EXPECT_FALSE(t.search(20));
    EXPECT_EQ(t.size(), 3u);
}

TEST(BinaryTreeTest, PopRootWithTwoChildren) {
    BinaryTree t;
    for (int v : {50, 30, 70, 20, 40}) t.push(v);
    EXPECT_TRUE(t.pop(50));
    EXPECT_FALSE(t.search(50));
    for (int v : {30, 70, 20, 40}) EXPECT_TRUE(t.search(v));
    EXPECT_EQ(t.size(), 4u);
}

TEST(BinaryTreeTest, PopNonExisting) {
    BinaryTree t;
    for (int v : {50, 30, 70}) t.push(v);
    size_t before = t.size();
    EXPECT_FALSE(t.pop(999));
    EXPECT_EQ(t.size(), before);
}

TEST(BinaryTreeTest, DuplicatesNotInserted) {
    BinaryTree t;
    t.push(10); t.push(10); t.push(10);
    EXPECT_EQ(t.size(), 1u);
    EXPECT_TRUE(t.search(10));
}

TEST(BinaryTreeTest, ClearEmpties) {
    BinaryTree t;
    for (int i = 0; i < 100; ++i) t.push(i);
    t.clear();
    EXPECT_TRUE(t.isEmpty());
    EXPECT_FALSE(t.search(50));
}

class BSTSearchParamTest : public ::testing::TestWithParam<int> {};
TEST_P(BSTSearchParamTest, PresentAfterInsert) {
    BinaryTree t; t.push(GetParam());
    EXPECT_TRUE(t.search(GetParam()));
}
INSTANTIATE_TEST_SUITE_P(Values, BSTSearchParamTest,
    ::testing::Values(-100, -1, 0, 1, 42, 999, 123456));