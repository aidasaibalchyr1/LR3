#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class MyArray {
private:
    string* data;
    int size;
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    MyArray();
    ~MyArray();
    MyArray(const MyArray& other) = delete;
    MyArray& operator=(const MyArray& other) = delete;
    void pushBack(const string& value);
    void pushIndex(int index, const string& value);
    string getAtIndex(int index) const;
    void removeAtIndex(int index);
    void replaceAtIndex(int index, const string& value);
    int length() const;
    void print(ostream& output = cout) const;
    void clear();
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
