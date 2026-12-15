#include "../DataStructures/AVLTree.h"
#include <iostream>
#include <cassert>
#include <string>

void testLL() {
    AVLTree<int, int> tree;
    tree.insert(30, 300);
    tree.insert(20, 200);
    tree.insert(10, 100);
    assert(tree.size() == 3);
    assert(tree.height() == 2);
    assert(tree.search(10) != nullptr);
    std::cout << "LL Rotation Passed!\n";
}

void testRR() {
    AVLTree<int, int> tree;
    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);
    assert(tree.size() == 3);
    assert(tree.height() == 2);
    assert(tree.search(30) != nullptr);
    std::cout << "RR Rotation Passed!\n";
}

void testLR() {
    AVLTree<int, int> tree;
    tree.insert(30, 300);
    tree.insert(10, 100);
    tree.insert(20, 200);
    assert(tree.size() == 3);
    assert(tree.height() == 2);
    assert(tree.search(20) != nullptr);
    std::cout << "LR Rotation Passed!\n";
}

void testRL() {
    AVLTree<int, int> tree;
    tree.insert(10, 100);
    tree.insert(30, 300);
    tree.insert(20, 200);
    assert(tree.size() == 3);
    assert(tree.height() == 2);
    assert(tree.search(20) != nullptr);
    std::cout << "RL Rotation Passed!\n";
}

void testSearchAndContains() {
    AVLTree<int, int> tree;
    tree.insert(10, 100);
    tree.insert(20, 200);
    assert(tree.search(10) != nullptr);
    assert(*tree.search(10) == 100);
    assert(tree.contains(20));
    assert(!tree.contains(50));
    assert(tree.search(50) == nullptr);
    std::cout << "Search and Contains Passed!\n";
}

void testDuplicate() {
    AVLTree<int, int> tree;
    bool firstInserted = tree.insert(10, 100);
    bool duplicateInserted = tree.insert(10, 500);
    assert(firstInserted);
    assert(!duplicateInserted);
    assert(tree.size() == 1);
    assert(*tree.search(10) == 100);
    std::cout << "Duplicate Test Passed!\n";
}

void testRemoveLeaf() {
    AVLTree<int, int> tree;
    tree.insert(20, 200);
    tree.insert(10, 100);
    tree.insert(30, 300);
    bool removed = tree.remove(10);
    assert(removed);
    assert(!tree.contains(10));
    assert(tree.size() == 2);
    std::cout << "Remove Leaf Passed!\n";
}

void testRemoveOneChild() {
    AVLTree<int, int> tree;
    tree.insert(20, 200);
    tree.insert(10, 100);
    bool removed = tree.remove(20);
    assert(removed);
    assert(!tree.contains(20));
    assert(tree.contains(10));
    assert(tree.size() == 1);
    std::cout << "Remove One Child Passed!\n";
}

void testRemoveTwoChildren() {
    AVLTree<int, int> tree;
    tree.insert(20, 200);
    tree.insert(10, 100);
    tree.insert(30, 300);
    bool removed = tree.remove(20);
    assert(removed);
    assert(!tree.contains(20));
    assert(tree.contains(10));
    assert(tree.contains(30));
    assert(tree.size() == 2);
    std::cout << "Remove Two Children Passed!\n";
}

void testRemoveMissingKey() {
    AVLTree<int, int> tree;
    tree.insert(10, 100);
    bool removed = tree.remove(50);
    assert(!removed);
    assert(tree.size() == 1);
    std::cout << "Remove Missing Key Passed!\n";
}

struct TraversalData {
    int keys[3];
    int index = 0;
};

void collectKeys(const int& key, int& value, void* context) {
    TraversalData* data = static_cast<TraversalData*>(context);
    data->keys[data->index++] = key;
}

void testInOrderTraversal() {
    AVLTree<int, int> tree;
    tree.insert(30, 300);
    tree.insert(10, 100);
    tree.insert(20, 200);
    TraversalData data;
    tree.inOrderTraversal(collectKeys, &data);
    assert(data.index == 3);
    assert(data.keys[0] == 10);
    assert(data.keys[1] == 20);
    assert(data.keys[2] == 30);
    std::cout << "In-Order Traversal Passed!\n";
}

void testRemoveRebalancing() {
    AVLTree<int, int> tree;
    tree.insert(4, 40);
    tree.insert(2, 20);
    tree.insert(6, 60);
    tree.insert(1, 10);
    tree.insert(3, 30);
    tree.insert(5, 50);
    tree.insert(7, 70);
    tree.remove(7);
    tree.remove(5);
    tree.remove(6);
    assert(tree.size() == 4);
    assert(tree.contains(4));
    assert(tree.contains(2));
    assert(tree.contains(1));
    assert(tree.contains(3));
    assert(tree.height() == 3);
    std::cout << "Remove Rebalancing Passed!\n";
}

void testEmptyAndClear() {
    AVLTree<int, int> tree;
    assert(tree.empty());
    assert(tree.size() == 0);
    assert(tree.height() == 0);
    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.clear();
    assert(tree.empty());
    assert(tree.size() == 0);
    assert(tree.height() == 0);
    assert(tree.search(10) == nullptr);
    std::cout << "Empty and Clear Passed!\n";
}

void testStringValues() {
    AVLTree<int, std::string> tree;
    bool inserted1 = tree.insert(1, "Hena");
    bool inserted2 = tree.insert(2, "Menna");
    bool inserted3 = tree.insert(3, "Sara");
    assert(inserted1);
    assert(inserted2);
    assert(inserted3);
    assert(tree.size() == 3);
    assert(*tree.search(1) == "Hena");
    assert(*tree.search(2) == "Menna");
    assert(*tree.search(3) == "Sara");
    bool removed = tree.remove(2);
    assert(removed);
    assert(tree.search(2) == nullptr);
    std::cout << "String Values Passed!\n";
}

void testClearAndReuse() {
    AVLTree<int, int> tree;
    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);
    tree.clear();
    assert(tree.empty());
    assert(tree.size() == 0);
    assert(tree.height() == 0);
    bool inserted1 = tree.insert(40, 400);
    bool inserted2 = tree.insert(50, 500);
    assert(inserted1);
    assert(inserted2);
    assert(!tree.empty());
    assert(tree.size() == 2);
    assert(*tree.search(40) == 400);
    std::cout << "Clear and Reuse Passed!\n";
}

int main() {
    testLL();
    testRR();
    testLR();
    testRL();
    testSearchAndContains();
    testDuplicate();
    testRemoveLeaf();
    testRemoveOneChild();
    testRemoveTwoChildren();
    testRemoveMissingKey();
    testInOrderTraversal();
    testRemoveRebalancing();
    testEmptyAndClear();
    testStringValues();
    testClearAndReuse();
    std::cout << "\nAll Tests Passed!\n";
    return 0;
}