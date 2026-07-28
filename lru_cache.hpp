// #ifndef LRU_CACHE_HPP
// #define LRU_CACHE_HPP

// #include <unordered_map>
// #include <iostream>
// #include <fstream> 
// #include <string>

// template <typename K, typename V>
// class Node {
// public:
//     K key;
//     V value;
//     Node* prev;
//     Node* next;

//     Node(K k, V v) : key(k), value(v), prev(nullptr), next(nullptr) {}
// };

// template <typename K, typename V>
// class LRUCache {
// private:
//     int capacity;
//     std::unordered_map<K, Node<K, V>*> cacheMap; 
    
//     Node<K, V>* head;
//     Node<K, V>* tail;

//     const std::string diskFile = "cache_disk.txt";

//     void addNode(Node<K, V>* node) {
//         Node<K, V>* nextNode = head->next;
//         head->next = node;
//         node->prev = head;
//         node->next = nextNode;
//         nextNode->prev = node;
//     }

//     void deleteNode(Node<K, V>* node) {
//         Node<K, V>* prevNode = node->prev;
//         Node<K, V>* nextNode = node->next;
//         prevNode->next = nextNode;
//         nextNode->prev = prevNode;
//     }

//     void saveToDisk(K key, V value) {
//         std::ofstream outFile(diskFile, std::ios::app);
//         if (outFile.is_open()) {
//             outFile << key << " " << value << "\n";
//             outFile.close();
//         }
//     }

//     bool loadFromDisk(K key, V& result) {
//         std::ifstream inFile(diskFile);
//         K k;
//         V v;
//         bool found = false;
//         if (inFile.is_open()) {
//             while (inFile >> k >> v) {
//                 if (k == key) {
//                     result = v;
//                     found = true; 
//                 }
//             }
//             inFile.close();
//         }
//         return found;
//     }

//     void internalPut(K key, V value) {
//         if (cacheMap.find(key) != cacheMap.end()) {
//             Node<K, V>* existingNode = cacheMap[key];
//             cacheMap.erase(key);
//             deleteNode(existingNode);
//             delete existingNode; 
//         }
//         else if (cacheMap.size() == capacity) {
//             Node<K, V>* lruNode = tail->prev;
            
//             // Evict to disk before destroying!
//             saveToDisk(lruNode->key, lruNode->value);
            
//             cacheMap.erase(lruNode->key);
//             deleteNode(lruNode);
//             delete lruNode; 
//         }

//         Node<K, V>* newNode = new Node<K, V>(key, value);
//         addNode(newNode);
//         cacheMap[key] = newNode;
//     }

// public:
//     LRUCache(int cap) {
//         capacity = cap;
        
//         // FIX: We explicitly initialize the dummy nodes with default values 
//         // appropriate for their types to avoid undefined string memory behavior.
//         // For <int, string>, this will be (0, "").
//         head = new Node<K, V>(K(), V()); 
//         tail = new Node<K, V>(K(), V());
        
//         head->next = tail;
//         tail->prev = head;
        
//         std::ofstream clearFile(diskFile, std::ios::trunc);
//     }

//     ~LRUCache() {
//         Node<K, V>* current = head;
//         while (current != nullptr) {
//             Node<K, V>* next = current->next;
//             delete current;
//             current = next;
//         }
//     }

//     bool get(K key, V& result) {
//         if (cacheMap.find(key) != cacheMap.end()) {
//             Node<K, V>* resNode = cacheMap[key];
//             result = resNode->value;
//             deleteNode(resNode);
//             addNode(resNode);
//             return true; 
//         }
        
//         if (loadFromDisk(key, result)) {
//             internalPut(key, result);
//             return true; 
//         }
        
//         return false; 
//     }

//     void put(K key, V value) {
//         internalPut(key, value);
//     }

//     void displayCache() {
//         std::cout << "\n[MEMORY HEAD] <-> ";
//         Node<K, V>* curr = head->next;
//         while (curr != tail) {
//             std::cout << "{" << curr->key << ": " << curr->value << "} <-> ";
//             curr = curr->next;
//         }
//         std::cout << "[MEMORY TAIL]\n" << std::endl;
//     }
// };

// #endif // LRU_CACHE_HPP



#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <unordered_map>
#include <iostream>
#include <fstream> 
#include <string>

template <typename K, typename V>
class Node {
public:
    K key;
    V value;
    Node* prev;
    Node* next;

    Node(K k, V v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

template <typename K, typename V>
class LRUCache {
private:
    int capacity;
    std::unordered_map<K, Node<K, V>*> cacheMap; 
    
    Node<K, V>* head;
    Node<K, V>* tail;
    const std::string diskFile = "cache_disk.txt";

    void addNode(Node<K, V>* node) {
        Node<K, V>* nextNode = head->next;
        head->next = node;
        node->prev = head;
        node->next = nextNode;
        nextNode->prev = node;
    }

    void deleteNode(Node<K, V>* node) {
        Node<K, V>* prevNode = node->prev;
        Node<K, V>* nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

    void saveToDisk(K key, V value) {
        std::ofstream outFile(diskFile, std::ios::app);
        if (outFile.is_open()) {
            outFile << key << " " << value << "\n";
            outFile.close();
        }
    }

    bool loadFromDisk(K key, V& result) {
        std::ifstream inFile(diskFile);
        K k;
        V v;
        bool found = false;
        if (inFile.is_open()) {
            while (inFile >> k >> v) {
                if (k == key) {
                    result = v;
                    found = true; 
                }
            }
            inFile.close();
        }
        return found;
    }

    void internalPut(K key, V value) {
        if (cacheMap.find(key) != cacheMap.end()) {
            Node<K, V>* existingNode = cacheMap[key];
            cacheMap.erase(key);
            deleteNode(existingNode);
            delete existingNode; 
        }
        else if (cacheMap.size() == capacity) {
            Node<K, V>* lruNode = tail->prev;
            saveToDisk(lruNode->key, lruNode->value);
            cacheMap.erase(lruNode->key);
            deleteNode(lruNode);
            delete lruNode; 
        }

        Node<K, V>* newNode = new Node<K, V>(key, value);
        addNode(newNode);
        cacheMap[key] = newNode;
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        head = new Node<K, V>(K(), V()); 
        tail = new Node<K, V>(K(), V());
        head->next = tail;
        tail->prev = head;
        
        std::ofstream clearFile(diskFile, std::ios::trunc);
    }

    ~LRUCache() {
        Node<K, V>* current = head;
        while (current != nullptr) {
            Node<K, V>* next = current->next;
            delete current;
            current = next;
        }
    }

    bool get(K key, V& result) {
        if (cacheMap.find(key) != cacheMap.end()) {
            Node<K, V>* resNode = cacheMap[key];
            result = resNode->value;
            deleteNode(resNode);
            addNode(resNode);
            return true; 
        }
        if (loadFromDisk(key, result)) {
            internalPut(key, result);
            return true; 
        }
        return false; 
    }

    void put(K key, V value) {
        internalPut(key, value);
    }

    void displayCache() {
        std::cout << "\n[MEMORY HEAD] <-> ";
        Node<K, V>* curr = head->next;
        while (curr != tail) {
            std::cout << "{" << curr->key << ": " << curr->value << "} <-> ";
            curr = curr->next;
        }
        std::cout << "[MEMORY TAIL]\n" << std::endl;
    }
};

#endif // LRU_CACHE_HPP