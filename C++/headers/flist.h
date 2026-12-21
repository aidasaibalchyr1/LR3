#ifndef FLIST_H
#define FLIST_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class SingleList {
private:
    struct SLLNode {
        string value;
        SLLNode* next;
    };

    SLLNode* head;
    void printReverse(const SLLNode* node, ostream& output) const;
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    SingleList();
    ~SingleList();
    SingleList(const SingleList& other) = delete;
    SingleList& operator=(const SingleList& other) = delete;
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
