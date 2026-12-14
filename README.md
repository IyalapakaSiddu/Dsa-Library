# DSA Library — C++17

A header-only C++ library implementing thread-safe data structures and classic algorithms.

## What's Implemented

| Structure | Key Concepts |
|---|---|
| `ThreadSafeStack<T>` | Templates, std::mutex, lock_guard, std::optional, move semantics |
| `ThreadSafeQueue<T>` | condition_variable, unique_lock, blocking pop, producer-consumer |
| `LRUCache<K,V>` | O(1) get/put, unordered_map + doubly-linked list, iterator stability |
| `Graph<T>` | BFS, DFS iterative, shortest path, cycle detection with DFS coloring |

## Build & Run

### Linux / macOS
```bash
mkdir build && cd build
cmake ..
make
./dsa_demo
```

### Windows (MinGW)
```bash
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
dsa_demo.exe
```
