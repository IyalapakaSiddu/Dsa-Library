#include <iostream>
#include <thread>
#include <vector>
#include "ThreadSafeStack.h"
#include "ThreadSafeQueue.h"
#include "LRUCache.h"
#include "Graph.h"

void section(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

void demo_stack() {
    section("Thread-Safe Stack");
    ThreadSafeStack<int> stack;
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i)
        threads.emplace_back([&stack, i] { stack.push(i * 10); });
    for (auto& t : threads) t.join();
    std::cout << "Stack size after 5 concurrent pushes: " << stack.size() << "\n";
    while (auto val = stack.pop())
        std::cout << "Popped: " << *val << "\n";
    std::cout << "Empty after drain: " << (stack.empty() ? "true" : "false") << "\n";
}

void demo_queue() {
    section("Thread-Safe Queue - Producer/Consumer");
    ThreadSafeQueue<std::string> queue;
    std::thread producer([&queue] {
        for (int i = 1; i <= 4; ++i)
            queue.push("task-" + std::to_string(i));
    });
    producer.join();
    std::cout << "Queue size: " << queue.size() << "\n";
    while (auto item = queue.try_pop())
        std::cout << "Consumed: " << *item << "\n";
}

void demo_lru() {
    section("LRU Cache (capacity=3)");
    LRUCache<int, std::string> cache(3);
    cache.put(1, "one");
    cache.put(2, "two");
    cache.put(3, "three");
    std::cout << "Get 1: " << cache.get(1).value_or("miss") << "\n";
    cache.put(4, "four");
    std::cout << "Get 2 (evicted): " << cache.get(2).value_or("MISS") << "\n";
    std::cout << "Get 3: "           << cache.get(3).value_or("miss") << "\n";
    std::cout << "Get 4: "           << cache.get(4).value_or("miss") << "\n";
    std::cout << "Cache size: "      << cache.size() << "\n";
}

void demo_graph() {
    section("Graph - BFS, DFS, Shortest Path, Cycle Detection");
    Graph<std::string> g(false);
    for (auto& v : {"A","B","C","D","E"}) g.add_vertex(v);
    g.add_edge("A","B"); g.add_edge("A","C");
    g.add_edge("B","D"); g.add_edge("C","D");
    g.add_edge("D","E");
    std::cout << "BFS from A: ";
    for (auto& v : g.bfs("A")) std::cout << v << " ";
    std::cout << "\nDFS from A: ";
    for (auto& v : g.dfs("A")) std::cout << v << " ";
    auto path = g.shortest_path("A", "E");
    std::cout << "\nShortest path A->E: ";
    for (auto& v : path) std::cout << v << " ";
    Graph<int> dg(true);
    for (int v : {1,2,3}) dg.add_vertex(v);
    dg.add_edge(1,2); dg.add_edge(2,3); dg.add_edge(3,1);
    std::cout << "\nDirected graph has cycle: " << (dg.has_cycle() ? "true" : "false") << "\n";
}

int main() {
    std::cout << "=== DSA Library Demo ===\n";
    demo_stack();
    demo_queue();
    demo_lru();
    demo_graph();
    std::cout << "\nAll demos completed successfully.\n";
    return 0;
}
