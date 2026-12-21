#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class MyStack {
private:
    struct StackNode {
        string value;
        StackNode* next;
    };

    StackNode* head;
    int size;
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    MyStack();
    ~MyStack();
    MyStack(const MyStack& other) = delete;
    MyStack& operator=(const MyStack& other) = delete;
    void push(const string& val);
    string pop();
    string peek() const;
    bool isEmpty() const;
    int length() const;
    void print(ostream& output = cout) const;
    void clear();
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
