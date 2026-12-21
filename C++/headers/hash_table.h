#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class HashTable {
private:
    struct HashNode {
        string key;
        string value;
        HashNode* next;
    };

    HashNode** buckets;
    int capacity;
    int size;
    static int hashFunc(const string& key, int capacity);
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    explicit HashTable(int initialCapacity = 100);
    ~HashTable();
    HashTable(const HashTable& other) = delete;
    HashTable& operator=(const HashTable& other) = delete;
    void add(const string& key, const string& value);
    bool contains(const string& key) const;
    bool get(const string& key, string& value) const;
    bool remove(const string& key);
    int length() const;
    int getCapacity() const;
    void rehash();
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
