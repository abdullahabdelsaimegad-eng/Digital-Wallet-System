#include <cassert>
#include <iostream>
#include "../DataStructures/MaxHeap.h"

int main() {
    MaxHeap<int> heap;
    assert(heap.empty());
    assert(heap.size() == 0);

    heap.push(20);
    heap.push(80);
    heap.push(45);

    assert(!heap.empty());
    assert(heap.size() == 3);
    assert(heap.peek() == 80);

    heap.clear();
    assert(heap.empty());
    assert(heap.size() == 0);

    std::cout << "Day 1 tests passed!\n";
    return 0;
}