#include <iostream>
#include "../Services/TransactionService.h"

static const long long REVIEW_AMOUNT = 500000LL; 
static const long long HOLD_AMOUNT   = 5000000LL; 

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

struct Fixture {
    WalletService wallets;
    FraudDetectionService fraud;
    DoublyLinkedList<Transaction> history;
    WalletGraph graph;
    TransactionService service;
    int a, b, c;
    Fixture() : service(wallets, fraud, history, graph) {
        a = wallets.createWallet(1);
        b = wallets.createWallet(2);
        c = wallets.createWallet(3);
        wallets.deposit(a, 10000000LL);
        wallets.deposit(b, 1000LL);
        wallets.deposit(c, 1000LL);
    }
};


bool graphMatchesOutcome(Fixture& f, bool result) {
    return f.service.getHistory().size() == (result ? 3 : 2);
}

void testSuccessfulTransfer() {
    Fixture f;
    CHECK(f.service.transfer(f.a, f.b, 1000LL));
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL - 1000LL);
    CHECK(f.wallets.findWalletById(f.b)->balance == 2000LL);
    CHECK(f.service.getHistory().size() == 1);
}

void testMissingWallet() {
    Fixture f;
    CHECK(!f.service.transfer(f.a, 999, 100LL));
    CHECK(!f.service.transfer(999, f.a, 100LL));
    CHECK(f.service.getHistory().size() == 0);
}

void testSameSourceAndDestination() {
    Fixture f;
    CHECK(!f.service.transfer(f.a, f.a, 100LL));
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL);
}

void testInsufficientBalance() {
    Fixture f;
    CHECK(!f.service.transfer(f.b, f.a, 5000LL));
    CHECK(f.wallets.findWalletById(f.b)->balance == 1000LL);
    CHECK(f.service.getHistory().size() == 0);
}

void testInactiveWallet() {
    Fixture f;
    f.wallets.findWalletById(f.b)->active = false;
    CHECK(!f.service.transfer(f.a, f.b, 100LL));   // inactive destination
    CHECK(!f.service.transfer(f.b, f.a, 100LL));   // inactive source
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL);
    CHECK(f.service.getHistory().size() == 0);
}

void testNonPositiveAmount() {
    Fixture f;
    CHECK(!f.service.transfer(f.a, f.b, 0LL));
    CHECK(!f.service.transfer(f.a, f.b, -50LL));
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL);
}

void testReviewDoesNotMoveMoney() {
    Fixture f;
    CHECK(!f.service.transfer(f.a, f.b, REVIEW_AMOUNT));
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL);
    CHECK(f.wallets.findWalletById(f.b)->balance == 1000LL);
    CHECK(f.service.getHistory().size() == 0);
}

void testHoldDoesNotMoveMoney() {
    Fixture f;
    CHECK(!f.service.transfer(f.a, f.c, HOLD_AMOUNT));
    CHECK(f.wallets.findWalletById(f.a)->balance == 10000000LL);
    CHECK(f.wallets.findWalletById(f.c)->balance == 1000LL);
    CHECK(f.service.getHistory().size() == 0);
}

void testCycleDetection() {
    Fixture f;
    CHECK(f.service.transfer(f.a, f.b, 100LL));
    CHECK(f.service.transfer(f.b, f.c, 100LL));
  
    bool result = f.service.transfer(f.c, f.a, 100LL);
    CHECK(graphMatchesOutcome(f, result));
}

void testRecentCount() {
    Fixture f;
    f.service.transfer(f.a, f.b, 100LL);
    f.service.transfer(f.a, f.b, 100LL);
    CHECK(f.service.countRecentTransactions(f.a, std::time(nullptr), 60) == 2);
    CHECK(f.service.countRecentTransactions(f.b, std::time(nullptr), 60) == 0);
}

int main() {
    testSuccessfulTransfer();
    testMissingWallet();
    testSameSourceAndDestination();
    testInsufficientBalance();
    testInactiveWallet();
    testNonPositiveAmount();
    testReviewDoesNotMoveMoney();
    testHoldDoesNotMoveMoney();
    testCycleDetection();
    testRecentCount();
    if (failures == 0) std::cout << "All TransactionService tests passed\n";
    return failures == 0 ? 0 : 1;
}