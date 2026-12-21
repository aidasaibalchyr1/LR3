#ifndef CUCKOO_H
#define CUCKOO_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class CuckooTable {
private:
    struct CuckooCell {
        string key;
        string value;
        bool occupied = false;
    };

    CuckooCell* first;
    CuckooCell* second;
    int capacity;
    int size;
    uint32_t seed;
    int hashFirst(const string& key) const;
    int hashSecond(const string& key) const;
    CuckooCell* findCell(const string& key) const;
    bool placeValue(CuckooCell entry);
    bool transferEntries(CuckooTable& target) const;
    void rehash(const CuckooCell& entry);
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    explicit CuckooTable(int initialCapacity = 100);
    ~CuckooTable();
    CuckooTable(const CuckooTable& other) = delete;
    CuckooTable& operator=(const CuckooTable& other) = delete;
    void add(const string& key, const string& value);
    bool contains(const string& key) const;
    bool get(const string& key, string& value) const;
    bool remove(const string& key);
    int length() const;
    int getCapacity() const;
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
