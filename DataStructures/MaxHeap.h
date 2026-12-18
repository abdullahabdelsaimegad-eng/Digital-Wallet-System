
#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <memory>
#include <limits>

template <typename T>
class MaxHeap {
private:
    T* items;
    std::size_t count;
    std::size_t capacity;

    void siftUp(std::size_t index) {
        while (index > 0) {
            std::size_t parent = (index - 1) / 2;

            if (items[parent] < items[index]) {
                std::swap(items[parent], items[index]);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    void siftDown(std::size_t index) {
        while (true) {
            std::size_t largest = index;
            std::size_t left = 2 * index + 1;
            std::size_t right = 2 * index + 2;

            if (left < count && items[largest] < items[left]) {
                largest = left;
            }

            if (right < count && items[largest] < items[right]) {
                largest = right;
            }

            if (largest != index) {
                std::swap(items[index], items[largest]);
                index = largest;
            }
            else {
                break;
            }
        }
    }

    void resize(std::size_t newCapacity) {
        if (newCapacity == 0) {
            newCapacity = 16;
        }

        if (newCapacity < count) {
            throw std::invalid_argument(
                "New capacity cannot be smaller than heap size"
            );
        }

        std::unique_ptr<T[]> newItems(new T[newCapacity]);

        for (std::size_t i = 0; i < count; ++i) {
            newItems[i] = items[i];
        }

        delete[] items;

        items = newItems.release();
        capacity = newCapacity;
    }

    void removeRoot() {
        --count;

        if (count > 0) {
            items[0] = items[count];
            siftDown(0);
        }
    }

    void swap(MaxHeap& other) noexcept {
        std::swap(items, other.items);
        std::swap(count, other.count);
        std::swap(capacity, other.capacity);
    }

public:

    // Constructor
    MaxHeap(int initialCapacity = 16)
        : items(nullptr), count(0), capacity(0) {

        if (initialCapacity <= 0) {
            initialCapacity = 16;
        }

        resize(static_cast<std::size_t>(initialCapacity));
    }

    // Destructor
    ~MaxHeap() {
        delete[] items;
    }

    // Copy Constructor
    MaxHeap(const MaxHeap& other)
        : items(nullptr),
          count(other.count),
          capacity(other.capacity) {

        if (capacity == 0) {
            return;
        }

        std::unique_ptr<T[]> newItems(new T[capacity]);

        for (std::size_t i = 0; i < count; ++i) {
            newItems[i] = other.items[i];
        }

        items = newItems.release();
    }

    // Copy Assignment Operator
    MaxHeap& operator=(const MaxHeap& other) {
        if (this != &other) {
            MaxHeap temp(other);
            swap(temp);
        }

        return *this;
    }

    // Prevent moving
    MaxHeap(MaxHeap&&) = delete;
    MaxHeap& operator=(MaxHeap&&) = delete;

    // Check whether the heap is empty
    bool empty() const {
        return count == 0;
    }

    // Return the number of elements
    int size() const {
        return static_cast<int>(count);
    }

    // Remove all elements
    void clear() {
        count = 0;
    }

    // Insert an element (project interface)
    void insert(const T& value) {
        if (count == capacity) {
            if (capacity >
                std::numeric_limits<std::size_t>::max() / 2) {
                throw std::length_error("Heap capacity overflow");
            }

            resize(capacity * 2);
        }

        items[count] = value;
        siftUp(count);
        ++count;
    }

    // Backward-compatible insertion
    void push(const T& value) {
        insert(value);
    }

    // Get maximum element using output parameter
    bool peekMax(T& out) const {
        if (empty()) {
            return false;
        }

        out = items[0];
        return true;
    }

    // Original peek interface
    const T& peek() const {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }

        return items[0];
    }

    // Remove maximum element using output parameter
    bool extractMax(T& out) {
        if (empty()) {
            return false;
        }

        out = items[0];
        removeRoot();

        return true;
    }

    // Original extractMax interface
    T extractMax() {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }

        T maxValue = items[0];

        removeRoot();

        return maxValue;
    }

    // Remove maximum element without returning it
    void pop() {
        if (empty()) {
            throw std::out_of_range("Heap is empty");
        }

        removeRoot();
    }

    // Build heap from an existing array
    void buildHeap(const T* arr, int n) {
        if (n < 0) {
            throw std::invalid_argument(
                "Heap size cannot be negative"
            );
        }

        if (n > 0 && arr == nullptr) {
            throw std::invalid_argument(
                "Input array cannot be null"
            );
        }

        MaxHeap temp(n);

        for (int i = 0; i < n; ++i) {
            temp.items[i] = arr[i];
        }

        temp.count = static_cast<std::size_t>(n);

        // Bottom-up heap construction
        for (std::size_t i = temp.count / 2; i > 0; --i) {
            temp.siftDown(i - 1);
        }

        swap(temp);
    }

    // Replace the maximum element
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
