#include <iostream>
#include <stdexcept>
#include <string>

#include "linked_list.h"
using namespace std;

template <typename T>
class HashTable {
    int size_;
    LinkedList<T>* table_;

public:
    HashTable(int size = 5) : size_(size), table_(new LinkedList<T>[size]()) {}

    ~HashTable() { delete[] table_; }

    void Insert(string key, T val) {
        int index = Hash(key);
        LinkedList<T>& bucket = table_[index];

        // Only insert if the key doesn't exist
        if (!bucket.GetNode(key)) {
            table_[index].PushFront(key, val);
        }
    }

    T Search(string key) {
        int index = Hash(key);
        Node<T>* node = table_[index].GetNode(key);
        if (node)
            return node->val_;
        else
            throw runtime_error("Key " + key + " not found.");
    }

    T& operator[](string key) {
        int index = Hash(key);
        LinkedList<T>& bucket = table_[index];
        Node<T>* node = bucket.GetNode(key);
        if (!node) {  // if not found, insert default value
            bucket.PushFront(key, T());
            node = bucket.GetNode(key);
        }
        return node->val_;
    }

    void Delete(string key) {
        int index = Hash(key);
        table_[index].Delete(key);
    }

private:
    // Hash Function
    int Hash(string key) {
        unsigned long int hash_code = 0;
        for (char c : key) {
            hash_code = hash_code * 31 + c;
        }
        return hash_code % size_;
    }
};

int main() {
    HashTable<string> t;
    t.Insert("apple", "red");
    t.Insert("banana", "yellow");
    t.Insert("grape", "purple");

    cout << t.Search("apple") << endl;
    cout << t.Search("banana") << endl;
    cout << t.Search("grape") << endl;

    cout << "============================" << endl;
    t.Delete("banana");
    cout << t.Search("apple") << endl;
    cout << t.Search("grape") << endl;

    cout << "============================" << endl;
    try {
        cout << t.Search("banana") << endl;
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }

    try {
        cout << t.Search("mango") << endl;
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }

    cout << "============================" << endl;
    t["kiwi"] = "green";
    t["apple"] = "dark red";
    cout << t["kiwi"] << endl;
    cout << t["apple"] << endl;
}