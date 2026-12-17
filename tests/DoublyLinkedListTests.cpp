#include "../DataStructures/DoublyLinkedList.h"

#include <iostream>
#include <string>

template <typename T>
struct DoublyLinkedListInspector {
    using List = DoublyLinkedList<T>;
    using Node = typename List::Node;

    static Node* head(const List& list) { return list.head; }
    static Node* tail(const List& list) { return list.tail; }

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
            if (forwardCount > list.nodeCount) return false;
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
    CHECK(list.getFirst() == list.getLast());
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

    list.clear();
    CHECK(list.empty());

    list.append(99);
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

struct CharCollector {
    char buffer[16];
    int count;
    CharCollector() : count(0) { buffer[0] = '\0'; }
};

void collectChar(const char& item, void* context) {
    CharCollector* collector = static_cast<CharCollector*>(context);
    collector->buffer[collector->count++] = item;
    collector->buffer[collector->count] = '\0';
}

void sumInts(const int& item, void* context) {
    *static_cast<int*>(context) += item;
}

struct Tracked {
    static int alive;
    int value;
    explicit Tracked(int v = 0) : value(v) { ++alive; }
    Tracked(const Tracked& other) : value(other.value) { ++alive; }
    Tracked& operator=(const Tracked& other) { value = other.value; return *this; }
    ~Tracked() { --alive; }
};
int Tracked::alive = 0;

void testTraversalOrder() {
    std::cout << "testTraversalOrder\n";
    DoublyLinkedList<char> list;
    list.append('A');
    list.append('B');
    list.append('C');

    CharCollector forward;
    list.forEachForward(collectChar, &forward);
    CHECK(forward.count == 3);
    CHECK(std::string(forward.buffer) == "ABC");

    CharCollector backward;
    list.forEachBackward(collectChar, &backward);
    CHECK(backward.count == 3);
    CHECK(std::string(backward.buffer) == "CBA");
}

void testTraversalEmptyAndOneItem() {
    std::cout << "testTraversalEmptyAndOneItem\n";
    DoublyLinkedList<char> list;

    CharCollector empty;
    list.forEachForward(collectChar, &empty);
    list.forEachBackward(collectChar, &empty);
    CHECK(empty.count == 0);

    list.append('X');
    CharCollector one;
    list.forEachForward(collectChar, &one);
    CHECK(std::string(one.buffer) == "X");
    CharCollector oneBack;
    list.forEachBackward(collectChar, &oneBack);
    CHECK(std::string(oneBack.buffer) == "X");

    list.forEachForward(nullptr, nullptr);
    list.forEachBackward(nullptr, nullptr);
    CHECK(list.size() == 1);
}

void testTraversalWithContext() {
    std::cout << "testTraversalWithContext\n";
    IntList list;
    for (int i = 1; i <= 10; ++i) {
        list.append(i);
    }
    int total = 0;
    list.forEachForward(sumInts, &total);
    CHECK(total == 55);

    total = 0;
    list.forEachBackward(sumInts, &total);
    CHECK(total == 55);
}

void testRemoveLastEmpty() {
    std::cout << "testRemoveLastEmpty\n";
    IntList list;
    CHECK(!list.removeLast());
    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(Inspector::linksAreValid(list));
}

void testRemoveLastOneItem() {
    std::cout << "testRemoveLastOneItem\n";
    IntList list;
    list.append(7);
    CHECK(list.removeLast());
    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.getFirst() == nullptr);
    CHECK(list.getLast() == nullptr);
    CHECK(Inspector::linksAreValid(list));
    CHECK(!list.removeLast());

    list.append(8);
    CHECK(list.size() == 1);
    CHECK(*list.getFirst() == 8 && *list.getLast() == 8);
    CHECK(Inspector::linksAreValid(list));
}

void testRemoveLastMultipleItems() {
    std::cout << "testRemoveLastMultipleItems\n";
    IntList list;
    list.append(1);
    list.append(2);
    list.append(3);

    CHECK(list.removeLast());
    CHECK(list.size() == 2);
    CHECK(*list.getFirst() == 1 && *list.getLast() == 2);
    CHECK(Inspector::tail(list)->next == nullptr);
    CHECK(Inspector::linksAreValid(list));

    CHECK(list.removeLast());
    CHECK(list.size() == 1);
    CHECK(*list.getFirst() == 1 && *list.getLast() == 1);
    CHECK(list.getFirst() == list.getLast());
    CHECK(Inspector::linksAreValid(list));

    CHECK(list.removeLast());
    CHECK(list.empty());
    CHECK(Inspector::linksAreValid(list));
}

void testTraversalAfterRemoval() {
    std::cout << "testTraversalAfterRemoval\n";
    DoublyLinkedList<char> list;
    list.append('A');
    list.append('B');
    list.append('C');
    list.removeLast();

    CharCollector forward;
    list.forEachForward(collectChar, &forward);
    CHECK(std::string(forward.buffer) == "AB");

    CharCollector backward;
    list.forEachBackward(collectChar, &backward);
    CHECK(std::string(backward.buffer) == "BA");
}

void testRemovedNodesAreDeleted() {
    std::cout << "testRemovedNodesAreDeleted\n";
    CHECK(Tracked::alive == 0);
    {
        DoublyLinkedList<Tracked> list;
        list.append(Tracked(1));
        list.append(Tracked(2));
        list.append(Tracked(3));
        CHECK(Tracked::alive == 3);

        list.removeLast();
        CHECK(Tracked::alive == 2);
        list.removeLast();
        CHECK(Tracked::alive == 1);
        list.removeLast();
        CHECK(Tracked::alive == 0);

        list.removeLast();
        CHECK(Tracked::alive == 0);

        list.append(Tracked(4));
        list.append(Tracked(5));
        CHECK(Tracked::alive == 2);
        list.clear();
        CHECK(Tracked::alive == 0);

        list.append(Tracked(6));
        CHECK(Tracked::alive == 1);
    }
    CHECK(Tracked::alive == 0);
}

struct Transaction {
    int id;
    int sourceWalletId;
    int destinationWalletId;
    long long amount;
};

void serializeTransaction(const Transaction& transaction, void* context) {
    std::string* output = static_cast<std::string*>(context);
    *output += std::to_string(transaction.id) + ":" +
               std::to_string(transaction.sourceWalletId) + ">" +
               std::to_string(transaction.destinationWalletId) + ":" +
               std::to_string(transaction.amount) + ";";
}

void testTransactionHistoryThroughCallback() {
    std::cout << "testTransactionHistoryThroughCallback\n";
    DoublyLinkedList<Transaction> history;

    std::string empty;
    history.forEachForward(serializeTransaction, &empty);
    CHECK(empty.empty());

    history.append(Transaction{1, 10, 20, 5000LL});
    history.append(Transaction{2, 20, 30, 150LL});
    history.append(Transaction{3, 30, 10, 9999999999LL});

    std::string forward;
    history.forEachForward(serializeTransaction, &forward);
    CHECK(forward == "1:10>20:5000;2:20>30:150;3:30>10:9999999999;");

    std::string backward;
    history.forEachBackward(serializeTransaction, &backward);
    CHECK(backward == "3:30>10:9999999999;2:20>30:150;1:10>20:5000;");

    CHECK(history.size() == 3);
    CHECK(history.getFirst()->id == 1);
    CHECK(history.getLast()->id == 3);

    history.removeLast();
    std::string afterRemoval;
    history.forEachForward(serializeTransaction, &afterRemoval);
    CHECK(afterRemoval == "1:10>20:5000;2:20>30:150;");
}

int main() {
    testEmptyList();
    testOneItem();
    testThreeItems();
    testClear();
    testModifyThroughPointers();
    testStringList();
    testLargeList();

    testTraversalOrder();
    testTraversalEmptyAndOneItem();
    testTraversalWithContext();
    testRemoveLastEmpty();
    testRemoveLastOneItem();
    testRemoveLastMultipleItems();
    testTraversalAfterRemoval();
    testRemovedNodesAreDeleted();

    testTransactionHistoryThroughCallback();

    std::cout << "\n" << (testsRun - testsFailed) << "/" << testsRun << " checks passed\n";
    return testsFailed == 0 ? 0 : 1;
}
