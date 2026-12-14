#pragma once
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <stack>
#include <stdexcept>
#include <functional>

/**
 * Graph<T>
 * Directed/undirected graph using adjacency list.
 * Demonstrates: Templates, unordered_map, BFS, DFS, cycle detection,
 *               lambda callbacks, iterative vs recursive traversal.
 */
template<typename T>
class Graph {
private:
    std::unordered_map<T, std::unordered_set<T>> adj_;
    bool directed_;

public:
    explicit Graph(bool directed = false) : directed_(directed) {}

    void add_vertex(const T& v) {
        adj_.emplace(v, std::unordered_set<T>{});
    }

    void add_edge(const T& from, const T& to) {
        adj_[from].insert(to);
        if (!directed_) adj_[to].insert(from);
    }

    bool has_vertex(const T& v) const { return adj_.count(v) > 0; }
    bool has_edge(const T& from, const T& to) const {
        auto it = adj_.find(from);
        return it != adj_.end() && it->second.count(to) > 0;
    }

    size_t vertex_count() const { return adj_.size(); }

    // BFS — visits nodes level by level
    std::vector<T> bfs(const T& start) const {
        if (!has_vertex(start)) throw std::invalid_argument("Vertex not found");
        std::vector<T> result;
        std::unordered_set<T> visited;
        std::queue<T> q;
        q.push(start);
        visited.insert(start);
        while (!q.empty()) {
            T node = q.front(); q.pop();
            result.push_back(node);
            for (const auto& neighbor : adj_.at(node)) {
                if (!visited.count(neighbor)) {
                    visited.insert(neighbor);
                    q.push(neighbor);
                }
            }
        }
        return result;
    }

    // DFS — iterative to avoid stack overflow on large graphs
    std::vector<T> dfs(const T& start) const {
        if (!has_vertex(start)) throw std::invalid_argument("Vertex not found");
        std::vector<T> result;
        std::unordered_set<T> visited;
        std::stack<T> s;
        s.push(start);
        while (!s.empty()) {
            T node = s.top(); s.pop();
            if (visited.count(node)) continue;
            visited.insert(node);
            result.push_back(node);
            for (const auto& neighbor : adj_.at(node))
                if (!visited.count(neighbor)) s.push(neighbor);
        }
        return result;
    }

    // Cycle detection using DFS coloring (0=white, 1=gray, 2=black)
    bool has_cycle() const {
        std::unordered_map<T, int> color;
        for (auto& [v, _] : adj_) color[v] = 0;

        std::function<bool(const T&)> dfs_cycle = [&](const T& node) -> bool {
            color[node] = 1;  // gray — in current path
            for (const auto& neighbor : adj_.at(node)) {
                if (color[neighbor] == 1) return true;   // back edge = cycle
                if (color[neighbor] == 0 && dfs_cycle(neighbor)) return true;
            }
            color[node] = 2;  // black — fully processed
            return false;
        };

        for (auto& [v, _] : adj_)
            if (color[v] == 0 && dfs_cycle(v)) return true;
        return false;
    }

    // Shortest path using BFS (unweighted)
    std::vector<T> shortest_path(const T& start, const T& end) const {
        if (!has_vertex(start) || !has_vertex(end))
            throw std::invalid_argument("Vertex not found");
        std::unordered_map<T, T> parent;
        std::unordered_set<T> visited;
        std::queue<T> q;
        q.push(start);
        visited.insert(start);
        bool found = false;
        while (!q.empty() && !found) {
            T node = q.front(); q.pop();
            for (const auto& neighbor : adj_.at(node)) {
                if (!visited.count(neighbor)) {
                    visited.insert(neighbor);
                    parent[neighbor] = node;
                    if (neighbor == end) { found = true; break; }
                    q.push(neighbor);
                }
            }
        }
        if (!found) return {};
        std::vector<T> path;
        for (T at = end; at != start; at = parent[at]) path.push_back(at);
        path.push_back(start);
        std::reverse(path.begin(), path.end());
        return path;
    }
};
