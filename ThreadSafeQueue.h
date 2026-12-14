#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

/**
 * ThreadSafeQueue<T>
 * A FIFO queue with condition variable for blocking pop.
 * Demonstrates: condition_variable, unique_lock, producer-consumer pattern.
 */
template<typename T>
class ThreadSafeQueue {
private:
    std::queue<T>           data_;
    mutable std::mutex      mutex_;
    std::condition_variable cv_;

public:
    ThreadSafeQueue() = default;
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;

    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            data_.push(std::move(value));
        }
        cv_.notify_one();  // wake one waiting thread
    }

    // Non-blocking — returns nullopt if empty
    std::optional<T> try_pop() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (data_.empty()) return std::nullopt;
        T value = std::move(data_.front());
        data_.pop();
        return value;
    }

    // Blocking — waits until an item is available
    T wait_and_pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !data_.empty(); });
        T value = std::move(data_.front());
        data_.pop();
        return value;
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
