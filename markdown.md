# 🚀 High-Performance Generic LRU Cache Simulator

A production-grade, header-only C++ LRU (Least Recently Used) Cache engine featuring **O(1) time complexity**, **C++ Templates**, and **Write-Back Disk Persistence**. Built from scratch without relying on external UI frameworks.

## 🛠️ Architecture & Data Structures
To achieve strict $O(1)$ performance for both lookups and updates, this project combines two core data structures:
1. **Hash Map (`std::unordered_map`)**: Provides instant $O(1)$ key lookups to locate memory nodes.
2. **Custom Doubly Linked List (`Node*`)**: Maintains data recency order. Moving a node to the front or evicting the tail happens in $O(1)$ time without shifting arrays.

## 🌟 Key Features
* **Generic Templating (`template <typename K, typename V>`)**: Can accept any data type for keys and values (e.g., `int` to `string`, or `string` to `double`).
* **Write-Back Disk Persistence (`std::ofstream`/`ifstream`)**: Automatically flushes evicted RAM nodes to a local file (`cache_disk.txt`) and seamlessly re-loads them on cache misses.
* **Manual Memory Management**: Explicit custom node destructors prevent memory leaks.

## ⚙️ How to Compile and Run
Ensure you have a modern C++ compiler (like GCC) installed, then run:
```bash
g++ -std=c++11 -O2 main.cpp -o lru_cache
./lru_cache   # (or lru_cache.exe on Windows CMD)



Now that your simulator is running smoothly in the terminal, you have a fully functional, resume-ready **Disk-Persistent, Generic LRU Cache** written in C++.

Here is how you can use it to test all its features, and what you should do next to make this project look incredible on your resume or GitHub:

---

### Step 1: Test Your Disk Persistence Feature

Let’s make sure your Write-Back disk storage is working properly. Try this sequence inside your running program:

1. Set your cache capacity to **`2`**.
2. **Put** Item 1: Key `101`, Value `"Apple"`
3. **Put** Item 2: Key `102`, Value `"Banana"`
4. **Display Cache State (Option 3):** You should see both items in memory.
5. **Put** Item 3: Key `103`, Value `“Cherry”` (This exceeds your capacity of 2, so `"Apple"` should be evicted and flushed to your disk).
6. Check your project folder: You will see a new text file called **`cache_disk.txt`** containing `"101 Apple"`.
7. Back in the terminal, use **Get (Option 2)** to search for Key `101`.
* *What happens:* Even though it was evicted from RAM, your code automatically checks the disk, finds it, prints **Cache Hit!**, and pulls it back into memory!



---

### Step 2: Upload It to GitHub Like a Pro

Recruiters don't just want to see code; they want to see how you present it. Create a new repository on GitHub named `LRU-Cache-Simulator` and upload your `lru_cache.hpp` and `main.cpp` files.

To make it look like a senior software engineer built it, add a `README.md` file to the repository. Here is a professional template you can copy, paste, and customize:

```markdown
# 🚀 High-Performance Generic LRU Cache Simulator

A production-grade, header-only C++ LRU (Least Recently Used) Cache engine featuring **O(1) time complexity**, **C++ Templates**, and **Write-Back Disk Persistence**. Built from scratch without relying on external UI frameworks.

## 🛠️ Architecture & Data Structures
To achieve strict $O(1)$ performance for both lookups and updates, this project combines two core data structures:
1. **Hash Map (`std::unordered_map`)**: Provides instant $O(1)$ key lookups to locate memory nodes.
2. **Custom Doubly Linked List (`Node*`)**: Maintains data recency order. Moving a node to the front or evicting the tail happens in $O(1)$ time without shifting arrays.

## 🌟 Key Features
* **Generic Templating (`template <typename K, typename V>`)**: Can accept any data type for keys and values (e.g., `int` to `string`, or `string` to `double`).
* **Write-Back Disk Persistence (`std::ofstream`/`ifstream`)**: Automatically flushes evicted RAM nodes to a local file (`cache_disk.txt`) and seamlessly re-loads them on cache misses.
* **Manual Memory Management**: Explicit custom node destructors prevent memory leaks.

## ⚙️ How to Compile and Run
Ensure you have a modern C++ compiler (like GCC) installed, then run:
```bash
g++ -std=c++11 -O2 main.cpp -o lru_cache
./lru_cache   # (or lru_cache.exe on Windows CMD)

```

```

---

### Step 3: How to Put It on Your Resume
When a recruiter or interviewer asks about your projects, you can list it like this:

> **High-Performance In-Memory LRU Cache Engine (C++)**
> * Designed and built a custom generic caching system implementing a Doubly Linked List and Hash Map, achieving strict $O(1)$ time complexity for insertions, lookups, and evictions.
> * Engineered a Write-Back disk persistence subsystem using file I/O streams to gracefully handle memory overflows by flushing evicted records to disk.
> * Implemented manual memory management, custom templates, and robust CLI error handling in modern C++.

```