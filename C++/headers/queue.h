#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class MyQueue {
private:
    struct QueueNode {
        string value;
        QueueNode* next;
    };

    QueueNode* head;
    QueueNode* tail;
    int size;
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    MyQueue();
    ~MyQueue();
    MyQueue(const MyQueue& other) = delete;
    MyQueue& operator=(const MyQueue& other) = delete;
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
