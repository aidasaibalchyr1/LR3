#include <gtest/gtest.h>
#include "array.h"
#include "flist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "complete_tree.h"
#include "hash_table.h"
#include "cuckoo.h"
#include <cstdio>
#include <sstream>

using namespace std;

TEST(Lab3, array_test) {
    MyArray a, b;
    a.pushBack("A");
    a.pushBack("C");
    a.pushIndex(1, "B");
    a.replaceAtIndex(0, "X");

    EXPECT_EQ(a.getAtIndex(0), "X");
    EXPECT_EQ(a.getAtIndex(1), "B");
    EXPECT_EQ(a.length(), 3);

    a.removeAtIndex(1);
    a.removeAtIndex(-1);
    a.pushIndex(99, "Y");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_EQ(b.length(), 2);
    EXPECT_EQ(b.getAtIndex(1), "C");

    remove("test.tmp");
}

TEST(Lab3, flist_test) {
    SingleList a, b;
    a.delHead();
    a.delTail();
    a.addHead("B");
    a.addBefore("B", "A");
    a.addAfter("B", "C");
    a.addTail("D");

    EXPECT_EQ(a.length(), 4);
    EXPECT_TRUE(a.find("A"));

    a.delBefore("B");
    a.delAfter("B");
    a.delValue("D");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_TRUE(b.find("B"));
    EXPECT_EQ(b.length(), 1);

    b.delHead();
    EXPECT_EQ(b.length(), 0);

    remove("test.tmp");
}

TEST(Lab3, dlist_test) {
    DoubleList a, b;
    a.delHead();
    a.delTail();
    a.addHead("B");
    a.addBefore("B", "A");
    a.addAfter("B", "C");
    a.addTail("D");

    EXPECT_EQ(a.length(), 4);

    a.delBefore("B");
    a.delAfter("B");

    ostringstream out;
    a.printReverse(out);
    EXPECT_TRUE(out.str().find("D B") != string::npos);

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_TRUE(b.find("B"));
    EXPECT_TRUE(b.find("D"));

    b.delTail();
    b.delValue("B");
    EXPECT_EQ(b.length(), 0);

    remove("test.tmp");
}

TEST(Lab3, stack_test) {
    MyStack a, b;
    EXPECT_TRUE(a.pop().empty());

    a.push("A");
    a.push("B");

    EXPECT_EQ(a.peek(), "B");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_EQ(b.pop(), "B");
    EXPECT_EQ(b.pop(), "A");
    EXPECT_TRUE(b.isEmpty());

    remove("test.tmp");
}

TEST(Lab3, queue_test) {
    MyQueue a, b;
    EXPECT_TRUE(a.pop().empty());

    a.push("A");
    a.push("B");

    EXPECT_EQ(a.peek(), "A");

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_EQ(b.pop(), "A");
    EXPECT_EQ(b.pop(), "B");
    EXPECT_TRUE(b.isEmpty());

    remove("test.tmp");
}

TEST(Lab3, hash_test) {
    HashTable a(2), b;
    string value;

    for (int i = 0; i < 100; i++) {
        a.add(to_string(i), to_string(i));
    }

    a.add("1", "new");
    EXPECT_TRUE(a.get("1", value));
    EXPECT_EQ(value, "new");

    EXPECT_TRUE(a.remove("2"));
    EXPECT_FALSE(a.remove("2"));

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_TRUE(b.contains("1"));
    EXPECT_FALSE(b.contains("2"));
    EXPECT_EQ(b.length(), 99);

    remove("test.tmp");
}

TEST(Lab3, cuckoo_test) {
    CuckooTable a(2), b;
    string value;

    for (int i = 0; i < 100; i++) {
        a.add(to_string(i), to_string(i));
    }

    a.add("1", "new");
    EXPECT_TRUE(a.get("1", value));
    EXPECT_EQ(value, "new");

    EXPECT_TRUE(a.remove("2"));
    EXPECT_FALSE(a.remove("2"));

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_TRUE(b.contains("1"));
    EXPECT_FALSE(b.contains("2"));
    EXPECT_EQ(b.length(), 99);

    remove("test.tmp");
}

TEST(Lab3, tree_test) {
    CompleteTree a, b;

    for (int i = 1; i <= 7; i++) {
        a.insert(to_string(i));
        EXPECT_TRUE(a.isComplete());
    }

    EXPECT_TRUE(a.find("5"));
    EXPECT_FALSE(a.find("99"));

    a.saveToText("test.tmp");
    b.loadFromText("test.tmp");

    EXPECT_EQ(b.length(), 7);
    EXPECT_TRUE(b.isComplete());
    EXPECT_TRUE(b.find("7"));

    b.clear();
    EXPECT_EQ(b.length(), 0);

    remove("test.tmp");
}