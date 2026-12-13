#pragma once
#include <cstddef>

// Binary Search Tree
class BinaryTree {
public:
    BinaryTree();
    ~BinaryTree();
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    void   push(int value);
    bool   search(int value) const;
    bool   pop(int value);   // удаляет значение, true если удалено
    bool   isEmpty() const;
    size_t size() const;
    void   clear();

private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };
    Node*  root_;
    size_t size_;

    static Node*  insert(Node* node, int value, bool& inserted);
    static Node*  remove(Node* node, int value, bool& removed);
    static Node*  findMin(Node* node);
    static void   destroy(Node* node);
};