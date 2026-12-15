#include <cassert>
#include <iostream>
#include <stdexcept>
#include "../DataStructures/MaxHeap.h"

int main() {
    MaxHeap<int> heap;
    assert(heap.empty());
    assert(heap.size() == 0);

    heap.push(20);
    heap.push(80);
    heap.push(45);
    heap.push(100);
    heap.push(10);

    assert(heap.size() == 5);
    assert(heap.peek() == 100);

    heap.pop();
    assert(heap.size() == 4);
    assert(heap.peek() == 80);

    heap.pop();
    assert(heap.peek() == 45);

    heap.pop();
    assert(heap.peek() == 20);

    heap.pop();
    assert(heap.peek() == 10);

    heap.pop();
    assert(heap.empty());
    assert(heap.size() == 0);

    bool threwOnPop = false;
    try {
        heap.pop();
    } catch (const std::out_of_range&) {
        threwOnPop = true;
    }
    assert(threwOnPop);

    std::cout << "Day 2 tests passed!\n";
    return 0;
}