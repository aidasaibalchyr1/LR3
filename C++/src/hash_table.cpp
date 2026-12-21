#include "hash_table.h"
#include "serialization.h"
#include <utility>

int HashTable::hashFunc(const string& key, int capacity) {
    uint32_t hash = 0;

    for (unsigned char symbol : key) {
        hash = hash * 31 + symbol;
    }

    int index = static_cast<int>(hash % capacity);

    return index;
}

HashTable::HashTable(int initialCapacity)
    : buckets(nullptr), capacity(max(initialCapacity, 1)), size(0) {
    buckets = new HashNode*[capacity]{};
}

bool HashTable::contains(const string& key) const {
    string value;
    return get(key, value);
}

bool HashTable::get(const string& key, string& value) const {
    int index = hashFunc(key, capacity);

    const HashNode* current = buckets[index];

    while (current != nullptr) {
        if (current->key == key) {
            value = current->value;

            return true;
        }

        current = current->next;
    }

    return false;
}

void HashTable::add(const string& key, const string& value) {
    int index = hashFunc(key, capacity);

    HashNode* current = buckets[index];

    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;

            return;
        }

        current = current->next;
    }

    HashNode* newNode = new HashNode{key, value, buckets[index]};

    buckets[index] = newNode;

    size++;

    double loadFactor = size;
    loadFactor = loadFactor / capacity;

    if (loadFactor >= 0.9) {
        rehash();
    }
}

bool HashTable::remove(const string& key) {
    int index = hashFunc(key, capacity);

    HashNode* current = buckets[index];
    HashNode* previous = nullptr;

    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                buckets[index] = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;

            size--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

void HashTable::rehash() {
    int oldCapacity = capacity;
    int newCapacity = oldCapacity * 2;

    HashNode** newBuckets = new HashNode*[newCapacity];
    for (int i = 0; i < newCapacity; i++) {
        newBuckets[i] = nullptr;
    }

    for (int i = 0; i < oldCapacity; i++) {
        HashNode* current = buckets[i];

        while (current != nullptr) {
            HashNode* nextNode = current->next;

            int newIndex = hashFunc(current->key, newCapacity);

            current->next = newBuckets[newIndex];

            newBuckets[newIndex] = current;

            current = nextNode;
        }
    }

    delete[] buckets;

    buckets = newBuckets;
    capacity = newCapacity;
}

HashTable::~HashTable() {
    for (int i = 0; i < capacity; i++) {
        HashNode* current = buckets[i];

        while (current != nullptr) {
            HashNode* nextNode = current->next;

            delete current;

            current = nextNode;
        }
    }

    delete[] buckets;

}

int HashTable::length() const {
    return size;
}

int HashTable::getCapacity() const {
    return capacity;
}

void HashTable::save(const string& path, bool binary) const {
    FileWriter file(path, "HashTable", binary, size);
    for (int i = 0; i < capacity; i++) {
        for (const HashNode* current = buckets[i]; current != nullptr; current = current->next) {
            file.write(current->key);
            file.write(current->value);
        }
    }
    file.finish();
}

void HashTable::load(const string& path, bool binary) {
    FileReader file(path, "HashTable", binary);
    HashTable replacement(capacity);
    for (int i = 0; i < file.size(); i++) {
        string key = file.read();
        string value = file.read();
        replacement.add(key, value);
    }
    file.finish();
    swap(buckets, replacement.buckets);
    swap(capacity, replacement.capacity);
    swap(size, replacement.size);
}

void HashTable::saveToBinary(const string& path) const {
    save(path, true);
}

void HashTable::loadFromBinary(const string& path) {
    load(path, true);
}

void HashTable::saveToText(const string& path) const {
    save(path, false);
}

void HashTable::loadFromText(const string& path) {
    load(path, false);
}
