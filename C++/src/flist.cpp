#include "flist.h"
#include "serialization.h"
#include <utility>

SingleList::SingleList() : head(nullptr) {}

SingleList::~SingleList() {
    clear();
}

void SingleList::addHead(const string& val) {
    SLLNode* newNode = new SLLNode{val, head};
    head = newNode;
}

void SingleList::addTail(const string& val) {
    SLLNode* newNode = new SLLNode{val, nullptr};
    if (head == nullptr) {
        head = newNode;
        return;
    }
    SLLNode* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = newNode;
}

void SingleList::addBefore(const string& target, const string& val) {
    if (head == nullptr) {
        return;
    }
    if (head->value == target) {
        addHead(val);
        return;
    }
    SLLNode* cur = head;
    while (cur->next != nullptr && cur->next->value != target) {
        cur = cur->next;
    }
    if (cur->next != nullptr) {
        SLLNode* newNode = new SLLNode{val, cur->next};
        cur->next = newNode;
    }
}

void SingleList::addAfter(const string& target, const string& val) {
    SLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }
    if (cur != nullptr) {
        SLLNode* newNode = new SLLNode{val, cur->next};
        cur->next = newNode;
    }
}

void SingleList::delHead() {
    if (head == nullptr) {
        return;
    }
    SLLNode* temp = head;
    head = head->next;
    delete temp;
}

void SingleList::delTail() {
    if (head == nullptr) {
        return;
    }
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }
    SLLNode* cur = head;
    while (cur->next->next != nullptr) {
        cur = cur->next;
    }
    delete cur->next;
    cur->next = nullptr;
}

void SingleList::delValue(const string& val) {
    if (head == nullptr) {
        return;
    }
    if (head->value == val) {
        delHead();
        return;
    }
    SLLNode* cur = head;
    while (cur->next != nullptr && cur->next->value != val) {
        cur = cur->next;
    }
    if (cur->next != nullptr) {
        SLLNode* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
}

void SingleList::delBefore(const string& target) {
    if (head == nullptr || head->next == nullptr || head->value == target) {
        return;
    }
    if (head->next->value == target) {
        delHead();
        return;
    }
    SLLNode* cur = head;
    while (cur->next != nullptr && cur->next->next != nullptr) {
        if (cur->next->next->value == target) {
            SLLNode* temp = cur->next;
            cur->next = temp->next;
            delete temp;
            return;
        }
        cur = cur->next;
    }
}

void SingleList::delAfter(const string& target) {
    SLLNode* cur = head;
    while (cur != nullptr && cur->value != target) {
        cur = cur->next;
    }
    if (cur != nullptr && cur->next != nullptr) {
        SLLNode* temp = cur->next;
        cur->next = temp->next;

        delete temp;
    }
}

bool SingleList::find(const string& val) const {
    const SLLNode* cur = head;
    while (cur != nullptr) {
        if (cur->value == val) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void SingleList::print(ostream& output) const {
    const SLLNode* cur = head;
    output << "[ ";
    while (cur != nullptr) {
        output << cur->value << " ";
        cur = cur->next;
    }
    output << "]\n";
}

void SingleList::printReverse(const SLLNode* head, ostream& output) const {
    if (head == nullptr) {
        return;
    }
    printReverse(head->next, output);
    output << head->value << " ";
}

void SingleList::clear() {
    while (head != nullptr) {
        SLLNode* temp = head;
        head = head->next;
        delete temp;
    }
}

void SingleList::printReverse(ostream& output) const {
    printReverse(head, output);
    output << "\n";
}

int SingleList::length() const {
    int size = 0;
    for (const SLLNode* current = head; current != nullptr; current = current->next) {
        size++;
    }
    return size;
}

void SingleList::save(const string& path, bool binary) const {
    FileWriter file(path, "SingleList", binary, length());
    for (const SLLNode* current = head; current != nullptr; current = current->next) {
        file.write(current->value);
    }
    file.finish();
}

void SingleList::load(const string& path, bool binary) {
    FileReader file(path, "SingleList", binary);
    SingleList replacement;
    SLLNode** next = &replacement.head;
    for (int i = 0; i < file.size(); i++) {
        *next = new SLLNode{file.read(), nullptr};
        next = &(*next)->next;
    }
    file.finish();
    swap(head, replacement.head);
}

void SingleList::saveToBinary(const string& path) const {
    save(path, true);
}

void SingleList::loadFromBinary(const string& path) {
    load(path, true);
}

void SingleList::saveToText(const string& path) const {
    save(path, false);
}

void SingleList::loadFromText(const string& path) {
    load(path, false);
}
