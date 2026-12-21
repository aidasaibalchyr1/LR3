#include "dlist.h"
#include "serialization.h"
#include <utility>

DoubleList::DoubleList() : head(nullptr), tail(nullptr) {}

DoubleList::~DoubleList() {
    clear();
}

void DoubleList::addHead(const string& val) {
    DLLNode* newNode = new DLLNode{val, nullptr, nullptr};
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
}

void DoubleList::addTail(const string& val) {
    DLLNode* newNode = new DLLNode{val, nullptr, nullptr};
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
}

void DoubleList::addBefore(const string& target, const string& val) {
    DLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }
    if (cur == head) {
        addHead(val);
        return;
    }
    DLLNode* newNode = new DLLNode{val, nullptr, nullptr};
    newNode->next = cur;
    newNode->prev = cur->prev;
    cur->prev->next = newNode;
    cur->prev = newNode;
}

void DoubleList::addAfter(const string& target, const string& val) {
    DLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }
    if (cur == tail) {
        addTail(val);
        return;
    }
    DLLNode* newNode = new DLLNode{val, nullptr, nullptr};
    newNode->next = cur->next;
    newNode->prev = cur;
    cur->next->prev = newNode;
    cur->next = newNode;
}

void DoubleList::delHead() {
    if (head == nullptr) {
        return;
    }
    DLLNode* temp = head;
    if (temp->next == nullptr) {
        head = nullptr;
        tail = nullptr;
    } else {
        head = temp->next;
        head->prev = nullptr;
    }
    delete temp;
}

void DoubleList::delTail() {
    if (tail == nullptr) {
        return;
    }
    DLLNode* temp = tail;
    if (temp->prev == nullptr) {
        head = nullptr;
        tail = nullptr;
    } else {
        tail = temp->prev;
        tail->next = nullptr;
    }
    delete temp;
}

void DoubleList::delValue(const string& val) {
    DLLNode* cur = head;
    while (cur != nullptr && cur->value != val) {
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }
    if (cur == head) {
        delHead();
    } else if (cur == tail) {
        delTail();
    } else {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
        delete cur;
    }
}

void DoubleList::delBefore(const string& target) {
    DLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }
    if (cur == nullptr || cur->prev == nullptr) {
        return;
    }
    DLLNode* temp = cur->prev;
    if (temp == head) {
        delHead();
    } else {
        cur->prev = temp->prev;
        temp->prev->next = cur;
        delete temp;
    }
}

void DoubleList::delAfter(const string& target) {
    DLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }

    if (cur == nullptr || cur->next == nullptr) {
        return;
    }
    DLLNode* temp = cur->next;
    if (temp == tail) {
        delTail();
    } else {
        cur->next = temp->next;
        temp->next->prev = cur;
        delete temp;
    }
}

bool DoubleList::find(const string& val) const {
    const DLLNode* cur = head;
    while (cur != nullptr) {
        if (cur->value == val) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void DoubleList::print(ostream& output) const {
    const DLLNode* cur = head;
    output << "[ ";
    while (cur != nullptr) {
        output << cur->value << " ";
        cur = cur->next;
    }
    output << "]\n";
}

void DoubleList::printReverse(ostream& output) const {
    const DLLNode* cur = tail;
    output << "[ ";
    while (cur != nullptr) {
        output << cur->value << " ";
        cur = cur->prev;
    }
    output << "]\n";
}

void DoubleList::clear() {
    DLLNode* cur = head;
    while (cur != nullptr) {
        DLLNode* next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
    tail = nullptr;
}

int DoubleList::length() const {
    int size = 0;
    for (const DLLNode* current = head; current != nullptr; current = current->next) {
        size++;
    }
    return size;
}

void DoubleList::save(const string& path, bool binary) const {
    FileWriter file(path, "DoubleList", binary, length());
    for (const DLLNode* current = head; current != nullptr; current = current->next) {
        file.write(current->value);
    }
    file.finish();
}

void DoubleList::load(const string& path, bool binary) {
    FileReader file(path, "DoubleList", binary);
    DoubleList replacement;
    DLLNode** next = &replacement.head;
    for (int i = 0; i < file.size(); i++) {
        *next = new DLLNode{file.read(), replacement.tail, nullptr};
        replacement.tail = *next;
        next = &(*next)->next;
    }
    file.finish();
    swap(head, replacement.head);
    swap(tail, replacement.tail);
}

void DoubleList::saveToBinary(const string& path) const {
    save(path, true);
}

void DoubleList::loadFromBinary(const string& path) {
    load(path, true);
}

void DoubleList::saveToText(const string& path) const {
    save(path, false);
}

void DoubleList::loadFromText(const string& path) {
    load(path, false);
}
