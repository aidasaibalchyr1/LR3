#include "array.h"
#include "serialization.h"
#include <utility>
#include <memory>

MyArray::MyArray() : data(nullptr), size(0) {}

MyArray::~MyArray() {
    clear();
}

void MyArray::pushBack(const string& value) {
    unique_ptr<string[]> newData(new string[size + 1]);
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    newData[size] = value;
    delete[] data;
    data = newData.release();
    size++;
}

void MyArray::pushIndex(int index, const string& value) {
    if (index < 0 || index > size) return;
    unique_ptr<string[]> newData(new string[size + 1]);
    for (int i = 0; i < index; ++i) {
        newData[i] = data[i];
    }
    newData[index] = value;
    for (int i = index; i < size; ++i) {
        newData[i + 1] = data[i];
    }

    delete[] data;
    data = newData.release();
    size++;
}

string MyArray::getAtIndex(int index) const {
    if (index < 0 || index >= size) return "";
    return data[index];
}

void MyArray::removeAtIndex(int index) {
    if (index < 0 || index >= size) return;
    unique_ptr<string[]> newData(new string[size - 1]);
    for (int i = 0, j = 0; i < size; ++i) {
        if (i != index) {
            newData[j] = data[i];
            j++;
        }
    }
    delete[] data;
    data = newData.release();
    size--;
}

void MyArray::replaceAtIndex(int index, const string& value) {
    if (index < 0 || index >= size) return;
    data[index] = value;
}

int MyArray::length() const {
    return size;
}

void MyArray::clear() {
    delete[] data;
    data = nullptr;
    size = 0;
}

void MyArray::print(ostream& output) const {
    for (int i = 0; i < size; ++i) {
        output << data[i] << " ";
    }
    output << endl;
}

void MyArray::save(const string& path, bool binary) const {
    FileWriter file(path, "MyArray", binary, size);
    for (int i = 0; i < size; i++) {
        file.write(data[i]);
    }
    file.finish();
}

void MyArray::load(const string& path, bool binary) {
    FileReader file(path, "MyArray", binary);
    MyArray replacement;
    for (int i = 0; i < file.size(); i++) {
        replacement.pushBack(file.read());
    }
    file.finish();
    swap(data, replacement.data);
    swap(size, replacement.size);
}

void MyArray::saveToBinary(const string& path) const {
    save(path, true);
}

void MyArray::loadFromBinary(const string& path) {
    load(path, true);
}

void MyArray::saveToText(const string& path) const {
    save(path, false);
}

void MyArray::loadFromText(const string& path) {
    load(path, false);
}
