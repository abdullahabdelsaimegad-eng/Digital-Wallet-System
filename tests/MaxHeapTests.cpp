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

    int extracted = heap.extractMax();
    assert(extracted == 80);
    assert(heap.size() == 3);
    assert(heap.peek() == 45);

    int replaced = heap.replaceMax(25);
    assert(replaced == 45);
    assert(heap.size() == 3);
    assert(heap.peek() == 25);

    int rawScores[] = {15, 95, 30, 60, 120, 5};
    heap.buildHeap(rawScores, 6);
    assert(heap.size() == 6);
    assert(heap.extractMax() == 120);
    assert(heap.extractMax() == 95);
    assert(heap.extractMax() == 60);
    assert(heap.extractMax() == 30);
    assert(heap.extractMax() == 15);
    assert(heap.extractMax() == 5);
    assert(heap.empty());

    bool threwOnPop = false;
    try {
        heap.pop();
    } catch (const std::out_of_range&) {
        threwOnPop = true;
    }
    assert(threwOnPop);

    std::cout << "Day 4 tests passed!\n";
    return 0;
}