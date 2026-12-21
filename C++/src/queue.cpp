#include "queue.h"
#include "serialization.h"
#include <utility>

MyQueue::MyQueue() : head(nullptr), tail(nullptr), size(0) {}

MyQueue::~MyQueue() {
    clear();
}

void MyQueue::push(const string& val) {
    QueueNode* newNode = new QueueNode{val, nullptr};
    if (tail == nullptr) {
        head = newNode;
    } else {
        tail->next = newNode;
    }
    tail = newNode;
    size++;
}

string MyQueue::pop() {
    if (isEmpty()) {
        return "";
    }
    QueueNode* temp = head;
    string removedValue = move(temp->value);
    head = head->next;
    if (head == nullptr) {
        tail = nullptr;
    }
    delete temp;
    size--;
    return removedValue;
}

string MyQueue::peek() const {
    if (isEmpty()) {
        return "";
    }
    return head->value;
}

bool MyQueue::isEmpty() const {
    return head == nullptr;
}

int MyQueue::length() const {
    return size;
}

void MyQueue::print(ostream& output) const {
    output << "[ ";
    for (const QueueNode* current = head; current != nullptr; current = current->next) {
        output << current->value << " ";
    }
    output << "]\n";
}

void MyQueue::clear() {
    while (head != nullptr) {
        QueueNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    size = 0;
}

void MyQueue::save(const string& path, bool binary) const {
    FileWriter file(path, "MyQueue", binary, size);
    for (const QueueNode* current = head; current != nullptr; current = current->next) {
        file.write(current->value);
    }
    file.finish();
}

void MyQueue::load(const string& path, bool binary) {
    FileReader file(path, "MyQueue", binary);
    MyQueue replacement;
    QueueNode** next = &replacement.head;
    for (int i = 0; i < file.size(); i++) {
        *next = new QueueNode{file.read(), nullptr};
        replacement.tail = *next;
        next = &(*next)->next;
        replacement.size++;
    }
    file.finish();
    swap(head, replacement.head);
    swap(tail, replacement.tail);
    swap(size, replacement.size);
}

void MyQueue::saveToBinary(const string& path) const {
    save(path, true);
}

void MyQueue::loadFromBinary(const string& path) {
    load(path, true);
}

void MyQueue::saveToText(const string& path) const {
    save(path, false);
}

void MyQueue::loadFromText(const string& path) {
    load(path, false);
}
