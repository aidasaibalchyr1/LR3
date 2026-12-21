#include "array.h"
#include "flist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "complete_tree.h"
#include "hash_table.h"
#include "cuckoo.h"
#include <filesystem>
#include <sstream>
#include <stdexcept>

using namespace std;

string argument(istringstream& input) {
    string value;
    if (!(input >> value)) {
        throw runtime_error("Missing argument");
    }
    return value;
}

int indexArgument(istringstream& input) {
    string value = argument(input);
    size_t end;
    int index = stoi(value, &end);
    if (end != value.size() || index < 0) {
        throw runtime_error("Invalid index");
    }
    return index;
}

void hashGet(const HashTable& obj, const string& key) {
    string value;
    if (obj.get(key, value)) {
        cout << value << endl;
    } else {
        cout << "Not found" << endl;
    }
}

void hashGet(const CuckooTable& obj, const string& key) {
    string value;
    if (obj.get(key, value)) {
        cout << value << endl;
    } else {
        cout << "Not found" << endl;
    }
}

void checkEnd(istringstream& input) {
    string extra;
    if (input >> extra) {
        throw runtime_error("Extra argument");
    }
}

void runMyArray(const string& path, const string& command, istringstream& input, bool text) {
    MyArray obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "MPUSH") {
        string v = argument(input);
        checkEnd(input);
        obj.pushBack(v);
    }
    else if (command == "MINSERT") {
        int i = indexArgument(input);
        string v = argument(input);
        checkEnd(input);
        obj.pushIndex(i,v);
    }
    else if (command == "MGET") {
        int i = indexArgument(input);
        checkEnd(input);
        cout << boolalpha << obj.getAtIndex(i) << endl;
    }
    else if (command == "MDEL") {
        int i = indexArgument(input);
        checkEnd(input);
        obj.removeAtIndex(i);
    }
    else if (command == "MSET") {
        int i = indexArgument(input);
        string v = argument(input);
        checkEnd(input);
        obj.replaceAtIndex(i,v);
    }
    else if (command == "MLEN") {
        checkEnd(input);
        cout << boolalpha << obj.length() << endl;
    }
    else if (command == "MPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runSingleList(const string& path, const string& command, istringstream& input, bool text) {
    SingleList obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "FPUSH") {
        string v = argument(input);
        checkEnd(input);
        obj.addHead(v);
    }
    else if (command == "FADDTAIL") {
        string v = argument(input);
        checkEnd(input);
        obj.addTail(v);
    }
    else if (command == "FADDBEFORE") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.addBefore(t,v);
    }
    else if (command == "FADDAFTER") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.addAfter(t,v);
    }
    else if (command == "FDELHEAD") {
        checkEnd(input);
        obj.delHead();
    }
    else if (command == "FDELTAIL") {
        checkEnd(input);
        obj.delTail();
    }
    else if (command == "FDELVALUE") {
        string t = argument(input);
        checkEnd(input);
        obj.delValue(t);
    }
    else if (command == "FDELBEFORE") {
        string t = argument(input);
        checkEnd(input);
        obj.delBefore(t);
    }
    else if (command == "FDELAFTER") {
        string t = argument(input);
        checkEnd(input);
        obj.delAfter(t);
    }
    else if (command == "FSEARCH") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.find(t) << endl;
    }
    else if (command == "FGET") {
        checkEnd(input);
        obj.print();
    }
    else if (command == "FGETREV") {
        checkEnd(input);
        obj.printReverse();
    }
    else if (command == "FPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runDoubleList(const string& path, const string& command, istringstream& input, bool text) {
    DoubleList obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "LPUSH") {
        string v = argument(input);
        checkEnd(input);
        obj.addHead(v);
    }
    else if (command == "LADDTAIL") {
        string v = argument(input);
        checkEnd(input);
        obj.addTail(v);
    }
    else if (command == "LADDBEFORE") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.addBefore(t,v);
    }
    else if (command == "LADDAFTER") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.addAfter(t,v);
    }
    else if (command == "LDELHEAD") {
        checkEnd(input);
        obj.delHead();
    }
    else if (command == "LDELTAIL") {
        checkEnd(input);
        obj.delTail();
    }
    else if (command == "LDELVALUE") {
        string t = argument(input);
        checkEnd(input);
        obj.delValue(t);
    }
    else if (command == "LDELBEFORE") {
        string t = argument(input);
        checkEnd(input);
        obj.delBefore(t);
    }
    else if (command == "LDELAFTER") {
        string t = argument(input);
        checkEnd(input);
        obj.delAfter(t);
    }
    else if (command == "LSEARCH") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.find(t) << endl;
    }
    else if (command == "LGET") {
        checkEnd(input);
        obj.print();
    }
    else if (command == "LGETREV") {
        checkEnd(input);
        obj.printReverse();
    }
    else if (command == "LPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runMyStack(const string& path, const string& command, istringstream& input, bool text) {
    MyStack obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "SPUSH") {
        string v = argument(input);
        checkEnd(input);
        obj.push(v);
    }
    else if (command == "SPOP") {
        checkEnd(input);
        cout << boolalpha << obj.pop() << endl;
    }
    else if (command == "SGET") {
        checkEnd(input);
        cout << boolalpha << obj.peek() << endl;
    }
    else if (command == "SPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runMyQueue(const string& path, const string& command, istringstream& input, bool text) {
    MyQueue obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "QPUSH") {
        string v = argument(input);
        checkEnd(input);
        obj.push(v);
    }
    else if (command == "QPOP") {
        checkEnd(input);
        cout << boolalpha << obj.pop() << endl;
    }
    else if (command == "QGET") {
        checkEnd(input);
        cout << boolalpha << obj.peek() << endl;
    }
    else if (command == "QPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runCompleteTree(const string& path, const string& command, istringstream& input, bool text) {
    CompleteTree obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "TINSERT") {
        string v = argument(input);
        checkEnd(input);
        obj.insert(v);
    }
    else if (command == "TGET") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.find(t) << endl;
    }
    else if (command == "TCHECK") {
        checkEnd(input);
        cout << boolalpha << obj.isComplete() << endl;
    }
    else if (command == "TPRINT") {
        checkEnd(input);
        obj.print();
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runHashTable(const string& path, const string& command, istringstream& input, bool text) {
    HashTable obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "HADD") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.add(t,v);
    }
    else if (command == "HGET") {
        string t = argument(input);
        checkEnd(input);
        hashGet(obj,t);
    }
    else if (command == "HDEL") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.remove(t) << endl;
    }
    else if (command == "HSEARCH") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.contains(t) << endl;
    }
    else if (command == "HLEN") {
        checkEnd(input);
        cout << boolalpha << obj.length() << endl;
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

void runCuckooTable(const string& path, const string& command, istringstream& input, bool text) {
    CuckooTable obj;
    if (filesystem::exists(path)) {
        if (text) obj.loadFromText(path); else obj.loadFromBinary(path);
    }
    if (command == "CADD") {
        string t = argument(input);
        string v = argument(input);
        checkEnd(input);
        obj.add(t,v);
    }
    else if (command == "CGET") {
        string t = argument(input);
        checkEnd(input);
        hashGet(obj,t);
    }
    else if (command == "CDEL") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.remove(t) << endl;
    }
    else if (command == "CSEARCH") {
        string t = argument(input);
        checkEnd(input);
        cout << boolalpha << obj.contains(t) << endl;
    }
    else if (command == "CLEN") {
        checkEnd(input);
        cout << boolalpha << obj.length() << endl;
    }
    else {
        throw runtime_error("Unknown command");
    }
    if (text) obj.saveToText(path); else obj.saveToBinary(path);
}

int main(int argc, char* argv[]) {
    try {
        bool text = argc == 6 && string(argv[5]) == "--text";
        if ((argc != 5 && !text) || string(argv[1]) != "--file" || string(argv[3]) != "--query") {
            throw runtime_error("Usage: dbms --file file --query 'COMMAND name args'");
        }
        istringstream input(argv[4]);
        string command = argument(input);
        string name = argument(input);
        if (name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") != string::npos) {
            throw runtime_error("Invalid name");
        }
        if (command == "PRINT") {
            command = argument(input) + "PRINT";
        }
        string path = string(argv[2]) + "." + command[0] + "." + name;
        if (text) path += ".txt";
        if (command[0] == 'M') {
            runMyArray(path, command, input, text);
        }
        else if (command[0] == 'F') {
            runSingleList(path, command, input, text);
        }
        else if (command[0] == 'L') {
            runDoubleList(path, command, input, text);
        }
        else if (command[0] == 'S') {
            runMyStack(path, command, input, text);
        }
        else if (command[0] == 'Q') {
            runMyQueue(path, command, input, text);
        }
        else if (command[0] == 'T') {
            runCompleteTree(path, command, input, text);
        }
        else if (command[0] == 'H') {
            runHashTable(path, command, input, text);
        }
        else if (command[0] == 'C') {
            runCuckooTable(path, command, input, text);
        }
        else {
            throw runtime_error("Unknown structure");
        }
    } catch (const exception& error) {
        cerr << error.what() << endl;
        return 1;
    }
    return 0;
}
