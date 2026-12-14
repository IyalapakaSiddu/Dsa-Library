#pragma once
#include <unordered_map>
#include <list>
#include <optional>
#include <stdexcept>

/**
 * LRUCache<K, V>
 * Least Recently Used cache with O(1) get and put.
 * Demonstrates: Templates, unordered_map, doubly-linked list,
 *               iterator stability, O(1) complexity analysis.
 */
template<typename K, typename V>
class LRUCache {
private:
    size_t capacity_;

    // list stores (key, value) pairs — front = most recent, back = least recent
    std::list<std::pair<K, V>> cache_list_;

    // map stores key -> iterator into the list for O(1) lookup
    std::unordered_map<K, typename std::list<std::pair<K, V>>::iterator> map_;

    void move_to_front(typename std::unordered_map<K,
        typename std::list<std::pair<K, V>>::iterator>::iterator map_it) {
        cache_list_.splice(cache_list_.begin(), cache_list_, map_it->second);
    }

public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {
        if (capacity == 0)
            throw std::invalid_argument("Cache capacity must be greater than 0");
    }

    // O(1) — returns nullopt on miss
    std::optional<V> get(const K& key) {
        auto it = map_.find(key);
        if (it == map_.end()) return std::nullopt;
        move_to_front(it);
        return it->second->second;
    }

    // O(1) — evicts LRU entry if at capacity
    void put(const K& key, const V& value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->second = value;
            move_to_front(it);
            return;
        }
        if (map_.size() == capacity_) {
            // evict least recently used (back of list)
            auto lru = cache_list_.back();
            map_.erase(lru.first);
            cache_list_.pop_back();
        }
        cache_list_.emplace_front(key, value);
        map_[key] = cache_list_.begin();
    }

    bool contains(const K& key) const {
        return map_.find(key) != map_.end();
    }

    size_t size()     const { return map_.size(); }
    size_t capacity() const { return capacity_; }
};
