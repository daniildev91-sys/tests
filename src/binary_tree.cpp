#include "binary_tree.h"

BinaryTree::BinaryTree() : root_(nullptr), size_(0) {}
BinaryTree::~BinaryTree() { destroy(root_); }

void BinaryTree::push(int value) {
    bool inserted = false;
    root_ = insert(root_, value, inserted);
    if (inserted) ++size_;
}

bool BinaryTree::search(int value) const {
    Node* cur = root_;
    while (cur) {
        if (value == cur->value) return true;
        cur = (value < cur->value) ? cur->left : cur->right;
    }
    return false;
}

bool BinaryTree::pop(int value) {
    bool removed = false;
    root_ = remove(root_, value, removed);
    if (removed && size_ > 0) --size_;
    return removed;
}

bool   BinaryTree::isEmpty() const { return size_ == 0; }
size_t BinaryTree::size()    const { return size_; }
void   BinaryTree::clear()         { destroy(root_); root_ = nullptr; size_ = 0; }

BinaryTree::Node* BinaryTree::insert(Node* node, int value, bool& inserted) {
    if (!node) { inserted = true; return new Node(value); }
    if (value < node->value)      node->left  = insert(node->left,  value, inserted);
    else if (value > node->value) node->right = insert(node->right, value, inserted);
    return node;
}

BinaryTree::Node* BinaryTree::remove(Node* node, int value, bool& removed) {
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

BinaryTree::Node* BinaryTree::findMin(Node* node) {
    while (node && node->left) node = node->left;
    return node;
}

void BinaryTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}