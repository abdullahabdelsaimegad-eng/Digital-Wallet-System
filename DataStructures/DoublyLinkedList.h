
#pragma once
#include <cstddef>

template <typename T>
struct DoublyLinkedListInspector;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        explicit Node(const T& value)
            : data(value), prev(nullptr), next(nullptr) {
        }
    };

    Node* head;
    Node* tail;
    std::size_t nodeCount;

    friend struct DoublyLinkedListInspector<T>;

public:
    using Callback = void (*)(const T& item, void* context);
    using MutableCallback = void (*)(T& item, void* context);

    // Constructor
    DoublyLinkedList()
        : head(nullptr), tail(nullptr), nodeCount(0) {
    }

    // Destructor
    ~DoublyLinkedList() {
        clear();
    }

    // Prevent copying and moving
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    DoublyLinkedList(DoublyLinkedList&&) = delete;
    DoublyLinkedList& operator=(DoublyLinkedList&&) = delete;

    // Remove all elements
    void clear() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        nodeCount = 0;
    }

    // Add an element at the end
    void append(const T& value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }

        ++nodeCount;
    }

    // Traverse forward and allow modification
    void forEachForward(MutableCallback visit, void* context) {
        if (visit == nullptr) {
            return;
        }

        Node* current = head;

        while (current != nullptr) {
            visit(current->data, context);
            current = current->next;
        }
    }

    // Returns a pointer to the first item
    T* getFirst() {
        return head == nullptr ? nullptr : &head->data;
    }

    const T* getFirst() const {
        return head == nullptr ? nullptr : &head->data;
    }

    // Returns a pointer to the last item
    T* getLast() {
        return tail == nullptr ? nullptr : &tail->data;
    }

    const T* getLast() const {
        return tail == nullptr ? nullptr : &tail->data;
    }

    // Remove the last element
    bool removeLast() {
        if (tail == nullptr) {
            return false;
        }

        Node* oldTail = tail;

        tail = oldTail->prev;

        if (tail == nullptr) {
            head = nullptr;
        }
        else {
            tail->next = nullptr;
        }

        delete oldTail;
        --nodeCount;

        return true;
    }

    // Traverse forward (read-only)
    void forEachForward(Callback callback, void* context) const {
        if (callback == nullptr) {
            return;
        }

        const Node* current = head;

        while (current != nullptr) {
            callback(current->data, context);
            current = current->next;
        }
    }

    // Traverse backward (read-only)
    void forEachBackward(Callback callback, void* context) const {
        if (callback == nullptr) {
            return;
        }

        const Node* current = tail;

        while (current != nullptr) {
            callback(current->data, context);
            current = current->prev;
        }
    }

    // Return the number of elements
    int size() const {
        return static_cast<int>(nodeCount);
    }

    // Check whether the list is empty
    bool empty() const {
        return nodeCount == 0;
    }
};
