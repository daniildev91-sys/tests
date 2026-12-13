#pragma once
#include <cstddef>

class BinaryTree {
public:
    BinaryTree() : root_(nullptr), size_(0) {}
    ~BinaryTree() { destroy(root_); }
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    void push(int value) {
        bool inserted = false;
        root_ = insert(root_, value, inserted);
        if (inserted) ++size_;
    }

    bool search(int value) const {
        Node* cur = root_;
        while (cur) {
            if (value == cur->value) return true;
            cur = (value < cur->value) ? cur->left : cur->right;
        }
        return false;
    }

    bool pop(int value) {
        bool removed = false;
        root_ = remove(root_, value, removed);
        if (removed) --size_;
        return removed;
    }

    bool   isEmpty() const { return size_ == 0; }
    size_t size()    const { return size_; }
    void   clear()         { destroy(root_); root_ = nullptr; size_ = 0; }

private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        explicit Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };
    Node*  root_;
    size_t size_;

    static Node* insert(Node* node, int value, bool& inserted) {
        if (!node) { inserted = true; return new Node(value); }
        if (value < node->value)      node->left  = insert(node->left,  value, inserted);
        else if (value > node->value) node->right = insert(node->right, value, inserted);
        return node;
    }

    static Node* remove(Node* node, int value, bool& removed) {
        if (!node) return nullptr;
        if (value < node->value)      node->left  = remove(node->left,  value, removed);
        else if (value > node->value) node->right = remove(node->right, value, removed);
        else {
            removed = true;
            if (!node->left)  { Node* r = node->right; delete node; return r; }
            if (!node->right) { Node* l = node->left;  delete node; return l; }
            Node* minRight = findMin(node->right);
            node->value = minRight->value;
            bool dummy = false;
            node->right = remove(node->right, minRight->value, dummy);
        }
        return node;
    }

    static Node* findMin(Node* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    static void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
};