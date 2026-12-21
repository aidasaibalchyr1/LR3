#include "stack.h"
#include "serialization.h"
#include <utility>

MyStack::MyStack() : head(nullptr), size(0) {}

MyStack::~MyStack() {
    clear();
}

void MyStack::push(const string& val) {
    StackNode* newNode = new StackNode{val, head};
    head = newNode;
    size++;
}

string MyStack::pop() {
    if (isEmpty()) {
        return "";
    }
    StackNode* temp = head;
    string removedValue = move(temp->value);
    head = head->next;
    delete temp;
    size--;
    return removedValue;
}

string MyStack::peek() const {
    if (isEmpty()) {
        return "";
    }
    return head->value;
}

bool MyStack::isEmpty() const {
    return head == nullptr;
}

int MyStack::length() const {
    return size;
}

void MyStack::print(ostream& output) const {
    output << "[ ";
    for (const StackNode* current = head; current != nullptr; current = current->next) {
        output << current->value << " ";
    }
    output << "]\n";
}

void MyStack::clear() {
    while (head != nullptr) {
        StackNode* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}

void MyStack::save(const string& path, bool binary) const {
    FileWriter file(path, "MyStack", binary, size);
    for (const StackNode* current = head; current != nullptr; current = current->next) {
        file.write(current->value);
    }
    file.finish();
}

void MyStack::load(const string& path, bool binary) {
    FileReader file(path, "MyStack", binary);
    MyStack replacement;
    StackNode** next = &replacement.head;
    for (int i = 0; i < file.size(); i++) {
        *next = new StackNode{file.read(), nullptr};
        next = &(*next)->next;
        replacement.size++;
    }
    file.finish();
    swap(head, replacement.head);
    swap(size, replacement.size);
}

void MyStack::saveToBinary(const string& path) const {
    save(path, true);
}

void MyStack::loadFromBinary(const string& path) {
    load(path, true);
}

void MyStack::saveToText(const string& path) const {
    save(path, false);
}

void MyStack::loadFromText(const string& path) {
    load(path, false);
}
