# LRU Cache in C++

This project implements a Least Recently Used (LRU) Cache in C++ using Doubly Linked List and Hash Maps.
- Doubly Linked List -> to maintain usage order (Most Recently Used → Least Recently Used).
- Hash Map --> for O(1) lookups of cache entries.

The cache supports two main operations:
- get(key) → Find a value by key. If found, mark it as most recently used.
- put(key, value) → Insert or update a key-value pair. If the cache is full, removes the least recently used entry.


## Features
- Constant time (O(1)) for both get and put.
- Automatic removal of least recently used items when capacity is exceeded.
- Simple display() function to visualize cache state.
  


## Example Run

LRUCache cache(3);

cache.put(1, 10);
cache.put(2, 20);
cache.put(3, 30);
cache.display();   // Cache: (3,30) (2,20) (1,10)

cache.get(2);      // Access key 2 → moves to front
cache.display();   // Cache: (2,20) (3,30) (1,10)

cache.put(4, 40);  // Cache full → evicts (1,10)
cache.display();   // Cache: (4,40) (2,20) (3,30)
