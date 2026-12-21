#include <cstdio>
#define BOOST_TEST_MODULE Structures
#define BOOST_TEST_NO_LIB
#include <boost/test/unit_test.hpp>
#include "array.h"
#include "flist.h"
#include "dlist.h"
#include "stack.h"
#include "queue.h"
#include "complete_tree.h"
#include "hash_table.h"
#include "cuckoo.h"
#include <sstream>

using namespace std;

BOOST_AUTO_TEST_CASE(main_array_test) {
    MyArray a, b;
    a.pushBack("A");
    BOOST_CHECK_EQUAL(a.length(), 1);
    a.pushBack("C");
    a.pushIndex(1, "B");
    BOOST_CHECK_EQUAL(a.getAtIndex(1), "B");
    a.replaceAtIndex(0, "X");
    BOOST_CHECK_EQUAL(a.getAtIndex(0), "X");
    a.removeAtIndex(1);
    BOOST_CHECK_EQUAL(a.length(), 2);
    BOOST_CHECK_EQUAL(a.getAtIndex(1), "C");
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "X C \n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_array_test.tmp");
            b.loadFromBinary("main_array_test.tmp");
        } else {
            a.saveToText("main_array_test.tmp");
            b.loadFromText("main_array_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 2);
        BOOST_CHECK_EQUAL(b.getAtIndex(0), "X");
        BOOST_CHECK_EQUAL(b.getAtIndex(1), "C");
        remove("main_array_test.tmp");
    }
    a.clear();
    BOOST_CHECK_EQUAL(a.length(), 0);
}

BOOST_AUTO_TEST_CASE(main_flist_test) {
    SingleList a, b;
    a.addTail("D");
    a.addHead("A");
    a.addAfter("A", "B");
    a.addBefore("D", "C");
    a.addTail("E");
    BOOST_CHECK_EQUAL(a.length(), 5);
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ A B C D E ]\n");
    a.delBefore("C");
    BOOST_CHECK(!a.find("B"));
    a.delAfter("C");
    BOOST_CHECK(!a.find("D"));
    a.delValue("C");
    BOOST_CHECK(!a.find("C"));
    BOOST_CHECK_EQUAL(a.length(), 2);
    output.str("");
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ A E ]\n");
    output.str("");
    a.printReverse(output);
    BOOST_CHECK_EQUAL(output.str(), "E A \n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_flist_test.tmp");
            b.loadFromBinary("main_flist_test.tmp");
        } else {
            a.saveToText("main_flist_test.tmp");
            b.loadFromText("main_flist_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 2);
        ostringstream restored;
        b.print(restored);
        BOOST_CHECK_EQUAL(restored.str(), "[ A E ]\n");
        remove("main_flist_test.tmp");
    }
    a.delHead();
    BOOST_CHECK(!a.find("A"));
    BOOST_CHECK_EQUAL(a.length(), 1);
    a.delTail();
    BOOST_CHECK_EQUAL(a.length(), 0);
    a.addHead("A");
    a.clear();
    BOOST_CHECK_EQUAL(a.length(), 0);
}

BOOST_AUTO_TEST_CASE(main_dlist_test) {
    DoubleList a, b;
    a.addTail("D");
    a.addHead("A");
    a.addAfter("A", "B");
    a.addBefore("D", "C");
    a.addTail("E");
    BOOST_CHECK_EQUAL(a.length(), 5);
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ A B C D E ]\n");
    a.delBefore("C");
    BOOST_CHECK(!a.find("B"));
    a.delAfter("C");
    BOOST_CHECK(!a.find("D"));
    a.delValue("C");
    BOOST_CHECK(!a.find("C"));
    BOOST_CHECK_EQUAL(a.length(), 2);
    output.str("");
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ A E ]\n");
    output.str("");
    a.printReverse(output);
    BOOST_CHECK_EQUAL(output.str(), "[ E A ]\n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_dlist_test.tmp");
            b.loadFromBinary("main_dlist_test.tmp");
        } else {
            a.saveToText("main_dlist_test.tmp");
            b.loadFromText("main_dlist_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 2);
        ostringstream restored;
        b.print(restored);
        BOOST_CHECK_EQUAL(restored.str(), "[ A E ]\n");
        remove("main_dlist_test.tmp");
    }
    a.delHead();
    BOOST_CHECK(!a.find("A"));
    BOOST_CHECK_EQUAL(a.length(), 1);
    a.delTail();
    BOOST_CHECK_EQUAL(a.length(), 0);
    a.addHead("A");
    a.clear();
    BOOST_CHECK_EQUAL(a.length(), 0);
}

BOOST_AUTO_TEST_CASE(main_stack_test) {
    MyStack a, b;
    a.push("A");
    a.push("B");
    BOOST_CHECK_EQUAL(a.length(), 2);
    BOOST_CHECK(!a.isEmpty());
    BOOST_CHECK_EQUAL(a.peek(), "B");
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ B A ]\n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_stack_test.tmp");
            b.loadFromBinary("main_stack_test.tmp");
        } else {
            a.saveToText("main_stack_test.tmp");
            b.loadFromText("main_stack_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 2);
        BOOST_CHECK_EQUAL(b.peek(), "B");
        BOOST_CHECK_EQUAL(b.pop(), "B");
        BOOST_CHECK_EQUAL(b.pop(), "A");
        BOOST_CHECK(b.isEmpty());
        remove("main_stack_test.tmp");
    }
    a.clear();
    BOOST_CHECK(a.isEmpty());
}

BOOST_AUTO_TEST_CASE(main_queue_test) {
    MyQueue a, b;
    a.push("A");
    a.push("B");
    BOOST_CHECK_EQUAL(a.length(), 2);
    BOOST_CHECK(!a.isEmpty());
    BOOST_CHECK_EQUAL(a.peek(), "A");
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "[ A B ]\n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_queue_test.tmp");
            b.loadFromBinary("main_queue_test.tmp");
        } else {
            a.saveToText("main_queue_test.tmp");
            b.loadFromText("main_queue_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 2);
        BOOST_CHECK_EQUAL(b.peek(), "A");
        BOOST_CHECK_EQUAL(b.pop(), "A");
        BOOST_CHECK_EQUAL(b.pop(), "B");
        BOOST_CHECK(b.isEmpty());
        remove("main_queue_test.tmp");
    }
    a.clear();
    BOOST_CHECK(a.isEmpty());
}

BOOST_AUTO_TEST_CASE(main_hash_test) {
    HashTable a, b;
    a.add("A", "1");
    a.add("B", "2");
    BOOST_CHECK_EQUAL(a.length(), 2);
    string value;
    BOOST_CHECK(a.get("A", value));
    BOOST_CHECK_EQUAL(value, "1");
    a.add("A", "3");
    BOOST_CHECK_EQUAL(a.length(), 2);
    BOOST_CHECK(a.get("A", value));
    BOOST_CHECK_EQUAL(value, "3");
    BOOST_CHECK(a.remove("B"));
    BOOST_CHECK(!a.contains("B"));
    BOOST_CHECK(a.contains("A"));
    BOOST_CHECK_EQUAL(a.length(), 1);
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_hash_test.tmp");
            b.loadFromBinary("main_hash_test.tmp");
        } else {
            a.saveToText("main_hash_test.tmp");
            b.loadFromText("main_hash_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 1);
        BOOST_CHECK(b.get("A", value));
        BOOST_CHECK_EQUAL(value, "3");
        BOOST_CHECK(!b.contains("B"));
        remove("main_hash_test.tmp");
    }
}

BOOST_AUTO_TEST_CASE(main_cuckoo_test) {
    CuckooTable a, b;
    a.add("A", "1");
    a.add("B", "2");
    BOOST_CHECK_EQUAL(a.length(), 2);
    string value;
    BOOST_CHECK(a.get("A", value));
    BOOST_CHECK_EQUAL(value, "1");
    a.add("A", "3");
    BOOST_CHECK_EQUAL(a.length(), 2);
    BOOST_CHECK(a.get("A", value));
    BOOST_CHECK_EQUAL(value, "3");
    BOOST_CHECK(a.remove("B"));
    BOOST_CHECK(!a.contains("B"));
    BOOST_CHECK(a.contains("A"));
    BOOST_CHECK_EQUAL(a.length(), 1);
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_cuckoo_test.tmp");
            b.loadFromBinary("main_cuckoo_test.tmp");
        } else {
            a.saveToText("main_cuckoo_test.tmp");
            b.loadFromText("main_cuckoo_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 1);
        BOOST_CHECK(b.get("A", value));
        BOOST_CHECK_EQUAL(value, "3");
        BOOST_CHECK(!b.contains("B"));
        remove("main_cuckoo_test.tmp");
    }
}

BOOST_AUTO_TEST_CASE(main_tree_test) {
    CompleteTree a, b;
    a.insert("A");
    a.insert("B");
    a.insert("C");
    BOOST_CHECK_EQUAL(a.length(), 3);
    BOOST_CHECK(a.find("B"));
    BOOST_CHECK(a.isComplete());
    ostringstream output;
    a.print(output);
    BOOST_CHECK_EQUAL(output.str(), "A \nB C \n");
    for (bool binary : {true, false}) {
        if (binary) {
            a.saveToBinary("main_tree_test.tmp");
            b.loadFromBinary("main_tree_test.tmp");
        } else {
            a.saveToText("main_tree_test.tmp");
            b.loadFromText("main_tree_test.tmp");
        }
        BOOST_CHECK_EQUAL(b.length(), 3);
        BOOST_CHECK(b.find("A"));
        BOOST_CHECK(b.find("B"));
        BOOST_CHECK(b.find("C"));
        BOOST_CHECK(b.isComplete());
        remove("main_tree_test.tmp");
    }
    a.clear();
    BOOST_CHECK_EQUAL(a.length(), 0);
}

BOOST_AUTO_TEST_CASE(arrayBounds) {
    MyArray array;
    array.pushIndex(-1, "X");
    array.pushIndex(1, "X");
    BOOST_CHECK_EQUAL(array.length(), 0);
    array.pushIndex(0, "A");
    array.removeAtIndex(1);
    BOOST_CHECK_EQUAL(array.getAtIndex(0), "A");
    array.removeAtIndex(0);
    BOOST_CHECK_EQUAL(array.length(), 0);
}

BOOST_AUTO_TEST_CASE(singleListEnds) {
    SingleList list;
    list.addHead("A");
    list.delBefore("A");
    list.delAfter("A");
    BOOST_CHECK_EQUAL(list.length(), 1);
    list.delTail();
    BOOST_CHECK(!list.find("A"));
}

BOOST_AUTO_TEST_CASE(doubleListEnds) {
    DoubleList list;
    list.addTail("B");
    list.delHead();
    list.addHead("A");
    list.addTail("C");
    ostringstream out;
    list.printReverse(out);
    BOOST_CHECK(out.str().find("C A") != string::npos);
}

BOOST_AUTO_TEST_CASE(emptyStack) {
    MyStack stack;
    BOOST_CHECK(stack.pop().empty());
    stack.push("A");
    stack.clear();
    BOOST_CHECK(stack.isEmpty());
    BOOST_CHECK(stack.peek().empty());
}

BOOST_AUTO_TEST_CASE(queueReuse) {
    MyQueue queue;
    queue.push("A");
    BOOST_CHECK_EQUAL(queue.pop(), "A");
    BOOST_CHECK(queue.isEmpty());
    queue.push("B");
    BOOST_CHECK_EQUAL(queue.peek(), "B");
}

BOOST_AUTO_TEST_CASE(chainCollision) {
    HashTable table(16);
    table.add("Aa", "1");
    table.add("BB", "2");
    BOOST_REQUIRE(table.remove("BB"));
    table.rehash();
    BOOST_CHECK(table.contains("Aa"));
}

BOOST_AUTO_TEST_CASE(cuckooGrowth) {
    CuckooTable table(1);
    for (int i = 0; i < 50; ++i) {
        table.add(to_string(i), "value");
    }
    BOOST_CHECK_EQUAL(table.length(), 50);
    BOOST_CHECK(table.getCapacity() >= 50);
    for (int i = 0; i < 50; ++i) {
        BOOST_CHECK(table.contains(to_string(i)));
    }
}

BOOST_AUTO_TEST_CASE(treeLevels) {
    CompleteTree tree;
    for (int i = 1; i <= 7; ++i) {
        tree.insert(to_string(i));
        BOOST_CHECK(tree.isComplete());
    }
    ostringstream out;
    tree.print(out);
    BOOST_CHECK_EQUAL(out.str(), "1 \n2 3 \n4 5 6 7 \n");
}
