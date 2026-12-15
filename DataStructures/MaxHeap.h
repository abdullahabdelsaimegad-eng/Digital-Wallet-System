#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MaxHeap {
private:
    T* items;
    int count;
    int capacity;

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (items[parent] < items[index]) {
                std::swap(items[parent], items[index]);
                index = parent;
            } else {
                break;
            }
        }
    }
void siftDown(int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < count && items[largest] < items[left]) {
                largest = left;
            }
            if (right < count && items[largest] < items[right]) {
                largest = right;
            }

            if (largest != index) {
                std::swap(items[index], items[largest]);
                index = largest;
            } else {
                break;
            }
        }
    }
    void resize(int newCapacity) {
        if (newCapacity <= 0) {
            newCapacity = 16;
        }
        T* newItems = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }

public:
    MaxHeap(int initialCapacity = 16) : items(nullptr), count(0), capacity(0) {
        resize(initialCapacity);
    }

    ~MaxHeap() {
        delete[] items;
    }

    MaxHeap(const MaxHeap& other) : items(nullptr), count(other.count), capacity(other.capacity) {
        items = new T[capacity];
        for (int i = 0; i < count; ++i) {
            items[i] = other.items[i];
        }
    }

    MaxHeap& operator=(const MaxHeap& other) {
        if (this != &other) {
            T* newItems = new T[other.capacity];
            for (int i = 0; i < other.count; ++i) {
                newItems[i] = other.items[i];
            }
            delete[] items;
            items = newItems;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }

    bool empty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void clear() {
        count = 0;
    }

    void push(const T& value) {
        if (count == capacity) {
            resize(capacity * 2);
        }
        items[count] = value;
        siftUp(count);
        ++count;
    }

    const T& peek() const {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }
        return items[0];
    }
    void pop() {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }
        --count;
        if (count > 0) {
            items[0] = items[count];
            siftDown(0);
        }
    }
T extractMax() {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }
        T maxValue = items[0];
        --count;
        if (count > 0) {
            items[0] = items[count];
            siftDown(0);
        }
        return maxValue;
    }
    void buildHeap(const T* arr, int n) {
        if (n < 0) {
            throw std::invalid_argument("Heap size cannot be negative");
        }
        if (n > capacity) {
            resize(n);
        }
        for (int i = 0; i < n; ++i) {
            items[i] = arr[i];
        }
        count = n;
        for (int i = (count / 2) - 1; i >= 0; --i) {
            siftDown(i);
        }
    }
    

    T replaceMax(const T& newValue) {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }
        T oldMax = items[0];
        items[0] = newValue;
        siftDown(0);
        return oldMax;
    }
};