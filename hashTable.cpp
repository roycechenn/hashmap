#include <cstring>
#include <iostream>
#include <list>
#include <utility>
using namespace std;

// Hashtable number : name (123 : john)

class HashTable {
  private:
    static const int hashGroups = 100;
    list<pair<int, string>> table[hashGroups];

  public:
    bool isEmpty() const;
    int hashFunction(int key) const;
    void insertItem(int key, string value);
    void removeItem(int key);
    string searchTable(int key) const;
    void printTable() const;
};

bool HashTable::isEmpty() const {
    for (int i{}; i < hashGroups; i++) {
        if (!table[i].empty()) return false;
    }

    return true;
}

int HashTable::hashFunction(int key) const { return (key * 31) % hashGroups; }

void HashTable::insertItem(int key, string value) {
    int hashValue = hashFunction(key);
    auto &cell = table[hashValue];
    auto Itr = cell.begin();
    bool keyExists = false;
    for (; Itr != end(cell); ++Itr) {
        if (Itr->first == key) {
            keyExists = true;
            Itr->second = value;
            cout << "Key exists, value replaced" << endl;
            break;
        }
    }

    if (!keyExists) cell.emplace_back(key, value);

    return;
}

void HashTable::removeItem(int key) {
    int hashValue = hashFunction(key);
    auto &cell = table[hashValue];
    auto Itr = cell.begin();
    bool keyExists = false;
    for (; Itr != end(cell); ++Itr) {
        if (Itr->first == key) {
            keyExists = true;
            Itr = cell.erase(Itr);
            cout << "Item removed" << endl;
            break;
        }
    }
    if (!keyExists) cout << "Key not found, pair not removed" << endl;

    return;
}

string HashTable::searchTable(int key) const {
    int hashValue = hashFunction(key);
    auto &cell = table[hashValue];
    auto Itr = cell.begin();
    for (; Itr != end(cell); ++Itr) {
        if (Itr->first == key) return Itr->second;
    }
    return "";
}

void HashTable::printTable() const {
    for (int i{}; i < hashGroups; i++) {
        if (table[i].empty()) continue;
        auto Itr = table[i].begin();
        for (; Itr != table[i].end(); ++Itr) {
            cout << "Key: " << Itr->first << "Value: " << Itr->second << endl;
        }
    }
}

int main() { return 0; }