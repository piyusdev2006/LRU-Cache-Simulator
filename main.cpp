#include <iostream>
#include <string>
#include <limits>
#include "lru_cache.hpp"

using namespace std;

// Universal screen clear function that works on Windows, Linux, and macOS
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    // system("clear");
#endif
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "     GENERIC LRU CACHE SIMULATOR        " << endl;
    cout << "========================================" << endl;
    cout << "Enter the capacity of your cache: ";
    
    int cap;
    while (!(cin >> cap) || cap <= 0) {
        cout << "Please enter a valid positive integer for capacity: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    LRUCache<int, string> cache(cap); 
    int choice;

    while (true) {
        cout << "\n--------------------------------------" << endl;
        cout << "1. Put (Insert/Update)" << endl;
        cout << "2. Get (Access Data)" << endl;
        cout << "3. Display Cache State" << endl;
        cout << "4. Exit" << endl;
        cout << "Choose an option (1-4): ";
        
        if (!(cin >> choice)) {
            cout << "\nInvalid input. Please enter a number.\n" << endl;
            clearInputBuffer();
            continue;
        }

        if (choice == 1) {
            int key;
            string value;
            cout << "Enter Key (integer): ";
            while (!(cin >> key)) {
                cout << "Invalid key. Enter an integer: ";
                clearInputBuffer();
            }
            cout << "Enter Value (string without spaces): ";
            cin >> value;
            
            cache.put(key, value);
            cout << "=> Successfully put {" << key << ": " << value << "} into cache.\n" << endl;
        } 
        else if (choice == 2) {
            int key;
            cout << "Enter Key to fetch: ";
            while (!(cin >> key)) {
                cout << "Invalid key. Enter an integer: ";
                clearInputBuffer();
            }
            
            string result;
            if (cache.get(key, result)) {
                cout << "=> Cache Hit! Value: " << result << "\n" << endl;
            } else {
                cout << "=> Cache Miss! Key " << key << " not found in Memory or Disk.\n" << endl;
            }
        } 
        else if (choice == 3) {
            cache.displayCache();
        } 
        else if (choice == 4) {
            cout << "Exiting Simulator. Goodbye!" << endl;
            break;
        } 
        else {
            cout << "\nInvalid option. Choose between 1 and 4.\n" << endl;
        }
    }

    return 0;
}