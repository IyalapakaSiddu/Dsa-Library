#pragma once
#include <iostream>
#include <vector>
#include <stdexcept>

/**
 * Binary Search Tree with iterative and recursive operations.
 * Demonstrates: recursive algorithms, tree traversal, smart pointer
 *               alternative (raw pointers with careful RAII).
 */
template <typename T>
class BST {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        explicit Node(const T& val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node* root_;

    Node* insert_(Node* node, const T& val) {
        if (!node) return new Node(val);
        if (val < node->data)       node->left  = insert_(node->left,  val);
        else if (val > node->data)  node->right = insert_(node->right, val);
        return node;
    }

    bool contains_(Node* node, const T& val) const {
        if (!node) return false;
        if (val == node->data) return true;
        return val < node->data ? contains_(node->left, val) : contains_(node->right, val);
    }

    Node* minNode_(Node* node) const {
        while (node->left) node = node->left;
        return node;
    }

    Node* remove_(Node* node, const T& val) {
        if (!node) return nullptr;
        if (val < node->data) { node->left  = remove_(node->left,  val); }
        else if (val > node->data) { node->right = remove_(node->right, val); }
        else {
            if (!node->left)  { Node* tmp = node->right; delete node; return tmp; }
            if (!node->right) { Node* tmp = node->left;  delete node; return tmp; }
            Node* successor = minNode_(node->right);
            node->data  = successor->data;
            node->right = remove_(node->right, successor->data);
        }
        return node;
    }

    void inorder_(Node* node, std::vector<T>& result) const {
        if (!node) return;
        inorder_(node->left,  result);
        result.push_back(node->data);
        inorder_(node->right, result);
    }

    int height_(Node* node) const {
        if (!node) return 0;
        return 1 + std::max(height_(node->left), height_(node->right));
    }

    void destroy_(Node* node) {
        if (!node) return;
        destroy_(node->left);
        destroy_(node->right);
        delete node;
    }

public:
    BST() : root_(nullptr) {}
    ~BST() { destroy_(root_); }

    void insert(const T& val)   { root_ = insert_(root_, val); }
    void remove(const T& val)   { root_ = remove_(root_, val); }
    bool contains(const T& val) const { return contains_(root_, val); }
    int height() const          { return height_(root_); }
    bool empty() const          { return root_ == nullptr; }

    // Returns sorted elements (in-order traversal)
    std::vector<T> inorder() const {
        std::vector<T> result;
        inorder_(root_, result);
        return result;
    }

    void print() const {
        auto sorted = inorder();
        std::cout << "BST inorder: [";
        for (size_t i = 0; i < sorted.size(); ++i) {
            std::cout << sorted[i];
            if (i + 1 < sorted.size()) std::cout << ", ";
        }
        std::cout << "] | height=" << height() << "\n";
    }
};
