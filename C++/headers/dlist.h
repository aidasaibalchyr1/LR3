#ifndef DLIST_H
#define DLIST_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class DoubleList {
private:
    struct DLLNode {
        string value;
        DLLNode* prev;
        DLLNode* next;
    };

    DLLNode* head;
    DLLNode* tail;
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    DoubleList();
    ~DoubleList();
    DoubleList(const DoubleList& other) = delete;
    DoubleList& operator=(const DoubleList& other) = delete;
    void addHead(const string& val);
    void addTail(const string& val);
    void addBefore(const string& target, const string& val);
    void addAfter(const string& target, const string& val);
    void delHead();
    void delTail();
    void delValue(const string& val);
    void delBefore(const string& target);
    void delAfter(const string& target);
    bool find(const string& val) const;
    void print(ostream& output = cout) const;
    void printReverse(ostream& output = cout) const;
    int length() const;
    void clear();
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
