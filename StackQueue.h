#pragma once
#include "LinkedList.h"
#include <stdexcept>

/**
 * Stack (LIFO) backed by LinkedList.
 * Demonstrates: composition, adapter pattern, template reuse.
 */
template <typename T>
class Stack {
    LinkedList<T> list_;
public:
    void push(const T& val) { list_.pushBack(val); }
    void pop()  { list_.popBack(); }
    T& top()    { return list_.back(); }
    bool empty() const { return list_.empty(); }
    size_t size() const { return list_.size(); }
};

/**
 * Queue (FIFO) backed by LinkedList.
 */
template <typename T>
class Queue {
    LinkedList<T> list_;
public:
    void enqueue(const T& val) { list_.pushBack(val); }
    void dequeue() { list_.popFront(); }
    T& front() { return list_.front(); }
    T& back()  { return list_.back(); }
    bool empty() const { return list_.empty(); }
    size_t size() const { return list_.size(); }
};
