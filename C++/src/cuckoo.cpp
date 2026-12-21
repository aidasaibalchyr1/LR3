#include "cuckoo.h"
#include "serialization.h"
#include <utility>

CuckooTable::CuckooTable(int initialCapacity)
    : first(nullptr), second(nullptr), capacity(max(initialCapacity, 1)), size(0), seed(1) {
    first = new CuckooCell[capacity];
    try {
        second = new CuckooCell[capacity];
    } catch (...) {
        delete[] first;
        throw;
    }
}

CuckooTable::~CuckooTable() {
    delete[] first;
    delete[] second;
}

int CuckooTable::hashFirst(const string& key) const {
    uint32_t hash = seed;
    for (unsigned char symbol : key) {
        hash = hash * 31 + symbol;
    }
    hash ^= hash >> 16;
    return static_cast<int>(hash % capacity);
}

int CuckooTable::hashSecond(const string& key) const {
    uint32_t hash = seed + 17;
    for (unsigned char symbol : key) {
        hash = hash * 37 + symbol;
    }
    hash ^= hash >> 13;
    return static_cast<int>(hash % capacity);
}

CuckooTable::CuckooCell* CuckooTable::findCell(const string& key) const {
    CuckooCell* firstCell = &first[hashFirst(key)];
    if (firstCell->occupied && firstCell->key == key) {
        return firstCell;
    }
    CuckooCell* secondCell = &second[hashSecond(key)];
    if (secondCell->occupied && secondCell->key == key) {
        return secondCell;
    }
    return nullptr;
}

bool CuckooTable::contains(const string& key) const {
    return findCell(key) != nullptr;
}

bool CuckooTable::get(const string& key, string& value) const {
    const CuckooCell* cell = findCell(key);
    if (cell == nullptr) {
        return false;
    }
    value = cell->value;
    return true;
}

bool CuckooTable::placeValue(CuckooCell entry) {
    const int maxAttempts = 100;
    CuckooCell* visited[maxAttempts];
    for (int attempt = 0; attempt < maxAttempts; attempt++) {
        CuckooCell* cell;
        if (attempt % 2 == 0) {
            cell = &first[hashFirst(entry.key)];
        } else {
            cell = &second[hashSecond(entry.key)];
        }
        visited[attempt] = cell;
        swap(*cell, entry);
        if (!entry.occupied) {
            return true;
        }
    }
    for (int attempt = maxAttempts - 1; attempt >= 0; attempt--) {
        swap(*visited[attempt], entry);
    }
    return false;
}

bool CuckooTable::transferEntries(CuckooTable& target) const {
    for (int i = 0; i < capacity; i++) {
        if (first[i].occupied && !target.placeValue(first[i])) {
            return false;
        }
        if (second[i].occupied && !target.placeValue(second[i])) {
            return false;
        }
    }
    return true;
}

void CuckooTable::rehash(const CuckooCell& entry) {
    int newCapacity = capacity * 2;
    uint32_t newSeed = seed + 1;
    while (true) {
        CuckooTable replacement(newCapacity);
        replacement.seed = newSeed;
        if (transferEntries(replacement) && replacement.placeValue(entry)) {
            swap(first, replacement.first);
            swap(second, replacement.second);
            swap(capacity, replacement.capacity);
            seed = newSeed;
            return;
        }
        newCapacity *= 2;
        newSeed++;
    }
}

void CuckooTable::add(const string& key, const string& value) {
    CuckooCell* cell = findCell(key);
    if (cell != nullptr) {
        cell->value = value;
        return;
    }
    CuckooCell entry{key, value, true};
    if (size == capacity || !placeValue(entry)) {
        rehash(entry);
    }
    size++;
}

bool CuckooTable::remove(const string& key) {
    CuckooCell* cell = findCell(key);
    if (cell == nullptr) {
        return false;
    }
    *cell = CuckooCell{};
    size--;
    return true;
}

int CuckooTable::length() const {
    return size;
}

int CuckooTable::getCapacity() const {
    return capacity;
}

void CuckooTable::save(const string& path, bool binary) const {
    FileWriter file(path, "CuckooTable", binary, size);
    for (int i = 0; i < capacity; i++) {
        if (first[i].occupied) {
            file.write(first[i].key);
            file.write(first[i].value);
        }
        if (second[i].occupied) {
            file.write(second[i].key);
            file.write(second[i].value);
        }
    }
    file.finish();
}

void CuckooTable::load(const string& path, bool binary) {
    FileReader file(path, "CuckooTable", binary);
    CuckooTable replacement(capacity);
    for (int i = 0; i < file.size(); i++) {
        string key = file.read();
        string value = file.read();
        replacement.add(key, value);
    }
    file.finish();
    swap(first, replacement.first);
    swap(second, replacement.second);
    swap(capacity, replacement.capacity);
    swap(size, replacement.size);
    swap(seed, replacement.seed);
}

void CuckooTable::saveToBinary(const string& path) const {
    save(path, true);
}

void CuckooTable::loadFromBinary(const string& path) {
    load(path, true);
}

void CuckooTable::saveToText(const string& path) const {
    save(path, false);
}

void CuckooTable::loadFromText(const string& path) {
    load(path, false);
}
