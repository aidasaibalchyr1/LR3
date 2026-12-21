#if __has_include(<catch2/catch_test_macros.hpp>)
#include <catch2/catch_test_macros.hpp>
#else
#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#endif

#include "array.h"
#include "flist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "complete_tree.h"
#include "hash_table.h"
#include "cuckoo.h"
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <sstream>

using namespace std;

TEST_CASE("array_test") {
    MyArray a, b;
    a.pushBack("A");
    a.pushBack("C");
    a.pushIndex(1, "B");
    a.replaceAtIndex(0, "X");
    a.removeAtIndex(1);
    a.replaceAtIndex(-1, "Y");

    CHECK(a.getAtIndex(0) == "X");
    CHECK(a.getAtIndex(-1).empty());

    a.print();
    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.length() == 2);
    CHECK(b.getAtIndex(1) == "C");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.getAtIndex(0) == "X");

    remove("test.tmp");
}

TEST_CASE("flist_test") {
    SingleList a, b;
    a.delHead();
    a.delTail();
    a.delValue("X");
    a.delBefore("X");
    a.addBefore("X", "Y");

    a.addTail("B");
    a.addBefore("B", "A");
    a.addTail("D");
    a.addBefore("D", "C");
    a.addTail("E");

    CHECK(a.length() == 5);

    a.delBefore("D");
    a.delAfter("B");
    a.delBefore("A");
    a.delAfter("E");
    a.delValue("X");

    CHECK_FALSE(a.find("X"));
    CHECK(a.length() == 3);

    a.print();
    a.printReverse();

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.find("B"));
    CHECK(b.length() == 3);

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    CHECK(b.find("E"));

    b.delTail();
    b.delTail();
    b.delTail();

    CHECK(b.length() == 0);

    b.addHead("A");
    b.delValue("A");

    CHECK(b.length() == 0);

    remove("test.tmp");
}

TEST_CASE("dlist_test") {
    DoubleList a, b;
    a.delHead();
    a.delTail();
    a.addHead("B");
    a.addBefore("B", "A");
    a.addAfter("B", "C");
    a.addTail("D");
    a.delBefore("B");
    a.delAfter("B");
    a.delValue("D");
    a.delValue("X");
    a.addBefore("X", "Y");
    a.addAfter("X", "Y");

    a.print();
    a.printReverse();

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.find("B"));
    CHECK(b.length() == 1);

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.find("B"));

    remove("test.tmp");
}

TEST_CASE("stack_test") {
    MyStack a, b;
    a.push("A");
    a.push("B");
    a.print();

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.pop() == "B");
    CHECK(b.pop() == "A");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.peek() == "B");

    remove("test.tmp");
}

TEST_CASE("queue_test") {
    MyQueue a, b;
    a.push("A");
    a.push("B");
    a.print();

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.pop() == "A");
    CHECK(b.pop() == "B");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.peek() == "A");

    remove("test.tmp");
}

TEST_CASE("hash_test") {
    HashTable a(0), b;
    string value;

    for (int i = 0; i < 100; i++) {
        a.add(to_string(i), to_string(i));
    }

    a.add("1", "new");
    a.remove("2");

    CHECK_FALSE(a.remove("2"));
    CHECK_FALSE(a.get("2", value));

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.get("1", value));
    CHECK(value == "new");
    CHECK(b.length() == 99);

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.contains("1"));

    remove("test.tmp");
}

TEST_CASE("cuckoo_test") {
    CuckooTable a(0), b;
    string value;

    for (int i = 0; i < 100; i++) {
        a.add(to_string(i), to_string(i));
    }

    a.add("1", "new");
    a.remove("2");

    CHECK_FALSE(a.remove("2"));
    CHECK_FALSE(a.get("2", value));

    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.get("1", value));
    CHECK(value == "new");
    CHECK(b.length() == 99);

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.contains("1"));

    remove("test.tmp");
}

TEST_CASE("tree_test") {
    CompleteTree a, b;
    a.print();

    CHECK(a.isComplete());
    CHECK_FALSE(a.find("X"));

    for (int i = 1; i <= 7; i++) {
        a.insert(to_string(i));
    }

    a.print();
    a.saveToBinary("test.tmp");
    b.loadFromBinary("test.tmp");

    CHECK(b.length() == 7);
    CHECK(b.isComplete());
    CHECK(b.find("5"));

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");
    CHECK(b.find("7"));

    remove("test.tmp");
}

TEST_CASE("serialization_test") {
    MyStack a;
    remove("test.tmp");

    CHECK_THROWS_AS(a.loadFromBinary("test.tmp"), runtime_error);

    ofstream file("test.tmp");
    file << "invalid";
    file.close();

    CHECK_THROWS_AS(a.loadFromText("test.tmp"), runtime_error);

    remove("test.tmp");
}

TEST_CASE("dlist_main_operations") {
    DoubleList a;

    a.addHead("B");
    a.addTail("D");
    a.addBefore("B", "A");
    a.addAfter("B", "C");

    CHECK(a.length() == 4);
    CHECK(a.find("C"));

    ostringstream out;
    a.print(out);
    CHECK(out.str() == "[ A B C D ]\n");

    out.str("");
    a.printReverse(out);
    CHECK(out.str() == "[ D C B A ]\n");

    a.delBefore("C");
    CHECK(!a.find("B"));

    a.delAfter("A");
    CHECK(!a.find("C"));

    a.addAfter("A", "X");
    a.delValue("X");
    CHECK(!a.find("X"));

    a.delHead();
    CHECK(!a.find("A"));

    a.delTail();
    CHECK(a.length() == 0);
}