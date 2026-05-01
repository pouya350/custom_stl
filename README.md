# custom_stl
My custom implementations of standard C++ containers and algorithms

# Custom C++ STL Containers 🛠️

Hi! This is my student pet project. I wrote these C++ standard containers from scratch to understand how STL works "under the hood".

## What's inside:

* **Vector** (`vector.hpp`): Dynamic array with custom iterators (`iterators_vector.hpp`, `const_iterators_vector.hpp`).
* **Linked Lists**:
    * `forward_list.hpp` (singly linked).
    * `bidirectional_list.hpp` (doubly linked with full iterator support).
* **Stack** (`stack_forwardlist.hpp`): Built as an adapter on top of my forward list. Marked as `final` to prevent bad inheritance.
* **Hash Table**  (`hashTable.h`, `hashTable.cpp`):
    * The part I am most proud of!
    * Uses separate chaining for collisions (`common/HashList.cpp`).
    * Includes `longestBucket.h` — my custom utility to test collision chains and load factor.

## What I learned:
* **Memory Management:** Working safely with raw pointers, `new`/`delete`, avoiding memory leaks.
* **Templates:** Writing fully templated code to support different data types.
* **Iterators:** Building both `const` and non-`const` iterators from scratch.

