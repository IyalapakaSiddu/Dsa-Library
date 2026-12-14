#pragma once
#include <iostream>
#include <stdexcept>
#include <initializer_list>

/**
 * Doubly Linked List using templates and raw pointers.
 * Demonstrates: templates, manual memory management, rule of three,
 *               operator overloading, iterator pattern.
 */
template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

public:
    // ── Constructors / Destructor (Rule of Three) ──────────────────────────
    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(std::initializer_list<T> init) : LinkedList() {
        for (const auto& val : init) pushBack(val);
    }

    LinkedList(const LinkedList& other) : LinkedList() {
        Node* cur = other.head_;
        while (cur) { pushBack(cur->data); cur = cur->next; }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) { clear(); Node* cur = other.head_; while (cur) { pushBack(cur->data); cur = cur->next; } }
        return *this;
    }

    ~LinkedList() { clear(); }

    // ── Modifiers ──────────────────────────────────────────────────────────
    void pushBack(const T& val) {
        Node* node = new Node(val);
        if (!tail_) { head_ = tail_ = node; }
        else { node->prev = tail_; tail_->next = node; tail_ = node; }
        ++size_;
    }

    void pushFront(const T& val) {
        Node* node = new Node(val);
        if (!head_) { head_ = tail_ = node; }
        else { node->next = head_; head_->prev = node; head_ = node; }
        ++size_;
    }

    void popBack() {
        if (!tail_) throw std::underflow_error("List is empty");
        Node* tmp = tail_;
        tail_ = tail_->prev;
        if (tail_) tail_->next = nullptr; else head_ = nullptr;
        delete tmp; --size_;
    }

    void popFront() {
        if (!head_) throw std::underflow_error("List is empty");
        Node* tmp = head_;
        head_ = head_->next;
        if (head_) head_->prev = nullptr; else tail_ = nullptr;
        delete tmp; --size_;
    }

    void clear() {
        while (head_) { Node* tmp = head_; head_ = head_->next; delete tmp; }
        tail_ = nullptr; size_ = 0;
    }

    // ── Access ─────────────────────────────────────────────────────────────
    T& front() { if (!head_) throw std::underflow_error("Empty"); return head_->data; }
    T& back()  { if (!tail_) throw std::underflow_error("Empty"); return tail_->data; }
    size_t size() const { return size_; }
    bool empty() const  { return size_ == 0; }

    T& at(size_t idx) {
        if (idx >= size_) throw std::out_of_range("Index out of range");
        Node* cur = head_;
        for (size_t i = 0; i < idx; ++i) cur = cur->next;
        return cur->data;
    }

    // ── Iterator ───────────────────────────────────────────────────────────
    class Iterator {
        Node* ptr_;
    public:
        explicit Iterator(Node* p) : ptr_(p) {}
        T& operator*()  { return ptr_->data; }
        Iterator& operator++() { ptr_ = ptr_->next; return *this; }
        bool operator!=(const Iterator& o) const { return ptr_ != o.ptr_; }
    };

    Iterator begin() { return Iterator(head_); }
    Iterator end()   { return Iterator(nullptr); }

    // ── Operator overload ─────────────────────────────────────────────────
    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        Node* cur = list.head_;
        os << "[";
        while (cur) { os << cur->data; if (cur->next) os << " <-> "; cur = cur->next; }
        return os << "]";
    }
};
