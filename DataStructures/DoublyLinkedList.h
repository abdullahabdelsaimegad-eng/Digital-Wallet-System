#pragma once
#include <cstddef>

// Forward declaration so the unit tests can inspect private prev/next links
// (needed to verify head/tail integrity after every operation).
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
    DoublyLinkedList() : head(nullptr), tail(nullptr), nodeCount(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    // The list owns raw nodes, so copying would cause double deletion.
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Deletes every node and returns the list to its empty state.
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

    // Adds a copy of the value at the end of the list.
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

    // Returns a pointer to the last item, or nullptr if the list is empty.
    T* getLast() {
        return tail == nullptr ? nullptr : &tail->data;
    }

    const T* getLast() const {
        return tail == nullptr ? nullptr : &tail->data;
    }

    int size() const {
        return nodeCount;
    }

    bool empty() const {
        return nodeCount == 0;
    }
};
