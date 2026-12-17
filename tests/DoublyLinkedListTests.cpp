#include "../DataStructures/DoublyLinkedList.h"

#include <iostream>
#include <string>

// Friend of DoublyLinkedList: lets the tests look at private head/tail links.
template <typename T>
struct DoublyLinkedListInspector {
    using List = DoublyLinkedList<T>;
    using Node = typename List::Node;

    static Node* head(const List& list) { return list.head; }
    static Node* tail(const List& list) { return list.tail; }

    // Walks the whole list through next and prev pointers and checks every link.
    static bool linksAreValid(const List& list) {
        Node* h = list.head;
        Node* t = list.tail;

        if (list.nodeCount == 0) {
            return h == nullptr && t == nullptr;
        }
        if (h == nullptr || t == nullptr) return false;
        if (h->prev != nullptr) return false;
        if (t->next != nullptr) return false;

        int forwardCount = 0;
        Node* last = nullptr;
        for (Node* cur = h; cur != nullptr; cur = cur->next) {
            if (cur->prev != last) return false;
            last = cur;
            ++forwardCount;
            if (forwardCount > list.nodeCount) return false;  // guards against loops
        }
        if (last != t) return false;
        if (forwardCount != list.nodeCount) return false;

        int backwardCount = 0;
        Node* first = nullptr;
        for (Node* cur = t; cur != nullptr; cur = cur->prev) {
            first = cur;
            ++backwardCount;
            if (backwardCount > list.nodeCount) return false;
        }
        return first == h && backwardCount == list.nodeCount;
    }
};

static int testsRun = 0;
static int testsFailed = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        ++testsRun;                                                             \
        if (!(condition)) {                                                     \
            ++testsFailed;                                                      \
            std::cout << "  FAILED line " << __LINE__ << ": " #condition "\n";  \
        }                                                                       \
    } while (0)

using IntList = DoublyLinkedList<int>;
using Inspector = DoublyLinkedListInspector<int>;

void testEmptyList() {
    std::cout << "testEmptyList\n";
    IntList list;
    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.getFirst() == nullptr);
    CHECK(list.getLast() == nullptr);
    CHECK(Inspector::linksAreValid(list));
}

void testOneItem() {
    std::cout << "testOneItem\n";
    IntList list;
    list.append(10);
    CHECK(!list.empty());
    CHECK(list.size() == 1);
    CHECK(list.getFirst() != nullptr && *list.getFirst() == 10);
    CHECK(list.getLast() != nullptr && *list.getLast() == 10);
    CHECK(list.getFirst() == list.getLast());  // head and tail are the same node
    CHECK(Inspector::head(list)->prev == nullptr);
    CHECK(Inspector::tail(list)->next == nullptr);
    CHECK(Inspector::linksAreValid(list));
}

void testThreeItems() {
    std::cout << "testThreeItems\n";
    IntList list;

    list.append(1);
    CHECK(list.size() == 1);
    CHECK(*list.getFirst() == 1 && *list.getLast() == 1);
    CHECK(Inspector::linksAreValid(list));

    list.append(2);
    CHECK(list.size() == 2);
    CHECK(*list.getFirst() == 1 && *list.getLast() == 2);
    CHECK(Inspector::linksAreValid(list));

    list.append(3);
    CHECK(list.size() == 3);
    CHECK(*list.getFirst() == 1 && *list.getLast() == 3);
    CHECK(Inspector::linksAreValid(list));

    // Explicit link check on the middle node.
    auto* first = Inspector::head(list);
    auto* middle = first->next;
    auto* last = Inspector::tail(list);
    CHECK(middle != nullptr && middle->data == 2);
    CHECK(middle->prev == first);
    CHECK(middle->next == last);
    CHECK(last->prev == middle);
}

void testClear() {
    std::cout << "testClear\n";
    IntList list;
    list.append(1);
    list.append(2);
    list.append(3);
    list.clear();
    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.getFirst() == nullptr);
    CHECK(list.getLast() == nullptr);
    CHECK(Inspector::linksAreValid(list));

    list.clear();  // clearing an already empty list must be safe
    CHECK(list.empty());

    list.append(99);  // list must be reusable after clear
    CHECK(list.size() == 1);
    CHECK(*list.getFirst() == 99 && *list.getLast() == 99);
    CHECK(Inspector::linksAreValid(list));
}

void testModifyThroughPointers() {
    std::cout << "testModifyThroughPointers\n";
    IntList list;
    list.append(5);
    list.append(6);
    *list.getFirst() = 50;
    *list.getLast() = 60;
    CHECK(*list.getFirst() == 50);
    CHECK(*list.getLast() == 60);

    const IntList& constRef = list;
    CHECK(*constRef.getFirst() == 50);
    CHECK(*constRef.getLast() == 60);
}

void testStringList() {
    std::cout << "testStringList\n";
    DoublyLinkedList<std::string> list;
    list.append("alpha");
    list.append("beta");
    CHECK(list.size() == 2);
    CHECK(*list.getFirst() == "alpha");
    CHECK(*list.getLast() == "beta");
    CHECK(DoublyLinkedListInspector<std::string>::linksAreValid(list));
}

void testLargeList() {
    std::cout << "testLargeList\n";
    IntList list;
    for (int i = 0; i < 1000; ++i) {
        list.append(i);
    }
    CHECK(list.size() == 1000);
    CHECK(*list.getFirst() == 0);
    CHECK(*list.getLast() == 999);
    CHECK(Inspector::linksAreValid(list));
}

int main() {
    testEmptyList();
    testOneItem();
    testThreeItems();
    testClear();
    testModifyThroughPointers();
    testStringList();
    testLargeList();

    std::cout << "\n" << (testsRun - testsFailed) << "/" << testsRun << " checks passed\n";
    return testsFailed == 0 ? 0 : 1;
}
