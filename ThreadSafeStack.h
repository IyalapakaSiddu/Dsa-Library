#pragma once
#include <stack>
#include <mutex>
#include <optional>
#include <stdexcept>

/**
 * ThreadSafeStack<T>
 * A LIFO stack with mutex-based thread safety.
 * Demonstrates: Templates, RAII, std::mutex, std::optional, move semantics.
 */
template<typename T>
class ThreadSafeStack {
private:
    std::stack<T> data_;
    mutable std::mutex mutex_;  // mutable allows locking in const methods

public:
    ThreadSafeStack() = default;

    // Disable copy — copying a mutex is not allowed
    ThreadSafeStack(const ThreadSafeStack&) = delete;
    ThreadSafeStack& operator=(const ThreadSafeStack&) = delete;

    void push(T value) {
        std::lock_guard<std::mutex> lock(mutex_);
        data_.push(std::move(value));
    }

    // Returns std::nullopt if empty instead of throwing
    std::optional<T> pop() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (data_.empty()) return std::nullopt;
        T value = std::move(data_.top());
        data_.pop();
        return value;
    }

    std::optional<T> peek() const {
        std::lock_guard<std::mutex> lock(mutex_);
        if (data_.empty()) return std::nullopt;
        return data_.top();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return data_.empty();
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return data_.size();
    }
};
