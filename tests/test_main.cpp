#include <cassert>
#include <iostream>
#include <stdexcept>
#include "LinkedList.h"
#include "StackQueue.h"
#include "BST.h"
#include "Algorithms.h"

int passed = 0;
int failed = 0;

#define ASSERT(cond, msg) \
    if (cond) { std::cout << "  PASS: " << msg << "\n"; ++passed; } \
    else { std::cout << "  FAIL: " << msg << "\n"; ++failed; }

void testLinkedList() {
    std::cout << "\n[LinkedList]\n";
    LinkedList<int> l;
    l.pushBack(1); l.pushBack(2); l.pushBack(3);
    ASSERT(l.size() == 3,         "size after 3 pushBacks");
    ASSERT(l.front() == 1,        "front is 1");
    ASSERT(l.back()  == 3,        "back is 3");
    l.pushFront(0);
    ASSERT(l.front() == 0,        "pushFront works");
    l.popFront();
    ASSERT(l.front() == 1,        "popFront works");
    l.popBack();
    ASSERT(l.back()  == 2,        "popBack works");
    ASSERT(l.at(1)   == 2,        "at(1) works");

    LinkedList<int> copy = l;
    ASSERT(copy.size() == l.size(), "copy constructor");

    try { LinkedList<int> empty; empty.popFront(); ASSERT(false, "should throw"); }
    catch (const std::underflow_error&) { ASSERT(true, "underflow on empty list"); }
}

void testStack() {
    std::cout << "\n[Stack]\n";
    Stack<int> s;
    ASSERT(s.empty(),     "empty stack");
    s.push(10); s.push(20); s.push(30);
    ASSERT(s.top() == 30, "top is 30");
    ASSERT(s.size() == 3, "size is 3");
    s.pop();
    ASSERT(s.top() == 20, "top after pop is 20");
}

void testBST() {
    std::cout << "\n[BST]\n";
    BST<int> bst;
    for (int v : {50, 30, 70, 20, 40}) bst.insert(v);
    ASSERT(bst.contains(40),   "contains 40");
    ASSERT(!bst.contains(99),  "does not contain 99");
    ASSERT(bst.height() == 3,  "height is 3");
    auto sorted = bst.inorder();
    ASSERT(sorted == std::vector<int>({20,30,40,50,70}), "inorder sorted");
    bst.remove(30);
    ASSERT(!bst.contains(30),  "removed 30");
    ASSERT(bst.contains(40),   "40 still present after remove");
}

void testAlgorithms() {
    std::cout << "\n[Algorithms]\n";
    std::vector<int> arr = {5, 2, 8, 1, 9, 3};
    Algorithms::mergeSort<int>(arr);
    ASSERT((arr == std::vector<int>{1,2,3,5,8,9}), "mergeSort correct");

    std::vector<int> arr2 = {5, 2, 8, 1, 9, 3};
    Algorithms::quickSort(arr2);
    ASSERT((arr2 == std::vector<int>{1,2,3,5,8,9}), "quickSort correct");

    ASSERT(Algorithms::binarySearch(arr, 8) == 4,  "binarySearch finds 8");
    ASSERT(Algorithms::binarySearch(arr, 99) == -1, "binarySearch returns -1 for missing");

    auto [i, j] = Algorithms::twoSum({2,7,11,15}, 9);
    ASSERT(i == 0 && j == 1, "twoSum [2,7,11,15] target=9");

    try { Algorithms::twoSum({1,2,3}, 100); ASSERT(false, "should throw"); }
    catch (const std::runtime_error&) { ASSERT(true, "twoSum throws on no solution"); }
}

int main() {
    std::cout << "=== DSA Library Tests ===";
    testLinkedList();
    testStack();
    testBST();
    testAlgorithms();
    std::cout << "\n--- Results: " << passed << " passed, " << failed << " failed ---\n";
    return failed > 0 ? 1 : 0;
}
