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

        explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int nodeCount;

    friend struct DoublyLinkedListInspector<T>;

public:

    using Callback = void (*)(const T& item, void* context);

    DoublyLinkedList() : head(nullptr), tail(nullptr), nodeCount(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    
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

    
    void append(const T& value) {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        ++nodeCount;
    }
void forEachForward(void (*visit)(T&, void*), void* context) {
    if (visit == nullptr) {
        return;
    }

    Node* current = head;
    while (current != nullptr) {
        visit(current->data, context);
        current = current->next;
    }
}
    // Returns a pointer to the first item, or nullptr if the list is empty.
    
    T* getFirst() {
        return head == nullptr ? nullptr : &head->data;
    }

    const T* getFirst() const {
        return head == nullptr ? nullptr : &head->data;
    }

    
    T* getLast() {
        return tail == nullptr ? nullptr : &tail->data;
    }

    const T* getLast() const {
        return tail == nullptr ? nullptr : &tail->data;
    }

    
    bool removeLast() {
        if (tail == nullptr) {
            return false;
        }
        Node* oldTail = tail;
        tail = oldTail->prev;
        if (tail == nullptr) {
            head = nullptr;
        } else {
            tail->next = nullptr;
        }
        delete oldTail;
        --nodeCount;
        return true;
    }

    
    void forEachForward(Callback callback, void* context) const {
        if (callback == nullptr) {
            return;
        }
        for (const Node* current = head; current != nullptr; current = current->next) {
            callback(current->data, context);
        }
    }

    // Calls callback(item, context) for each item from last to first.
    void forEachBackward(Callback callback, void* context) const {
        if (callback == nullptr) {
            return;
        }
        for (const Node* current = tail; current != nullptr; current = current->prev) {
            callback(current->data, context);
        }
    }

    int size() const {
        return nodeCount;
    }

    bool empty() const {
        return nodeCount == 0;
    }
};
