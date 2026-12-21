#include "array.h"
#include "flist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "hash_table.h"
#include "cuckoo.h"
#include "complete_tree.h"
#include <chrono>
#include <iomanip>
#include <memory>
#include <functional>

using namespace std;
using namespace chrono;

void measure(const string& name, const string& operation, int count, const function<void(int)>& add, const function<bool(int)>& read) {
    auto start = steady_clock::now();
    for (int i = 0; i < count; i++) {
        add(i);
    }
    auto middle = steady_clock::now();
    int matches = 0;
    for (int i = 0; i < count; i++) {
        matches += read(i);
    }
    auto end = steady_clock::now();
    cout << left << setw(16) << name << setw(16) << operation << right
         << setw(12) << fixed << setprecision(3) << duration<double, milli>(middle - start).count()
         << setw(12) << duration<double, milli>(end - middle).count()
         << setw(12) << matches << '\n';
}

int main() {
    const int count = 10000;
    unique_ptr<string[]> keys(new string[count]);
    for (int i = 0; i < count; i++) {
        keys[i] = to_string(i);
    }
    cout << left << setw(16) << "Structure" << setw(16) << "Read operation" << right
         << setw(12) << "Insert, ms" << setw(12) << "Read, ms" << setw(12) << "Matches" << '\n';

    MyArray array;
    measure("Array", "get", count, [&](int i) { array.pushBack(keys[i]); },
        [&](int i) { return array.getAtIndex(i) == keys[i]; });

    SingleList singlelist;
    measure("SingleList", "find", count, [&](int i) { singlelist.addHead(keys[i]); },
        [&](int i) { return singlelist.find(keys[i]); });
    DoubleList doublelist;
    measure("DoubleList", "find", count, [&](int i) { doublelist.addHead(keys[i]); },
        [&](int i) { return doublelist.find(keys[i]); });

    MyStack stack;
    measure("Stack", "pop", count, [&](int i) { stack.push(keys[i]); },
        [&](int i) { return stack.pop() == keys[count - i - 1]; });

    MyQueue queue;
    measure("Queue", "pop", count, [&](int i) { queue.push(keys[i]); },
        [&](int i) { return queue.pop() == keys[i]; });

    HashTable hashtable(100);
    measure("HashTable", "find", count, [&](int i) { hashtable.add(keys[i], "value"); },
        [&](int i) { return hashtable.contains(keys[i]); });
    CuckooTable cuckootable(100);
    measure("CuckooTable", "find", count, [&](int i) { cuckootable.add(keys[i], "value"); },
        [&](int i) { return cuckootable.contains(keys[i]); });

    CompleteTree tree;
    measure("CompleteTree", "find", count, [&](int i) { tree.insert(keys[i]); },
        [&](int i) { return tree.find(keys[i]); });
}
