#include "../Services/WalletService.h"
#include <cassert>
#include <iostream>

static void testStorageAndLookup() {
    WalletService service;
    assert(service.getWalletCount() == 0);
    assert(service.findWalletById(999) == nullptr);

    int w1 = service.createWallet(101);
    int w2 = service.createWallet(101);
    int w3 = service.createWallet(202);

    assert(service.getWalletCount() == 3);
    assert(w1 != w2);
    assert(service.findWalletById(w1) != nullptr);
    assert(service.findWalletById(w2) != nullptr);
    assert(service.findWalletById(w3) != nullptr);
}

static void testDepositsAndCredits() {
    WalletService service;
    int w1 = service.createWallet(10);

    // Zero and negative amounts rejected
    assert(!service.deposit(w1, 0LL));
    assert(!service.deposit(w1, -250LL));
    assert(!service.credit(w1, 0LL));
    assert(!service.credit(w1, -100LL));
    assert(service.findWalletById(w1)->balance == 0LL);

    // Missing wallet rejected
    assert(!service.deposit(888, 500LL));
    assert(!service.credit(888, 500LL));

    // Valid deposit and credit (in minor units)
    assert(service.deposit(w1, 15000LL));
    assert(service.credit(w1, 5000LL));
    assert(service.findWalletById(w1)->balance == 20000LL);
}

static void testWithdrawalsDebitsAndInactiveWallets() {
    WalletService service;
    int w1 = service.createWallet(10);
    assert(service.deposit(w1, 10000LL));

    // Zero, negative, and insufficient balance rejected; balance unchanged
    assert(!service.withdraw(w1, 0LL));
    assert(!service.withdraw(w1, -100LL));
    assert(!service.withdraw(w1, 10001LL));
    assert(!service.debit(w1, 15000LL));
    assert(service.findWalletById(w1)->balance == 10000LL);

    // Exact balance withdrawal succeeds
    assert(service.withdraw(w1, 10000LL));
    assert(service.findWalletById(w1)->balance == 0LL);

    // Credit back and test inactive wallet rejection
    assert(service.credit(w1, 4000LL));
    service.findWalletById(w1)->active = false;
    assert(!service.deposit(w1, 1000LL));
    assert(!service.credit(w1, 1000LL));
    assert(!service.withdraw(w1, 1000LL));
    assert(!service.debit(w1, 1000LL));
    assert(service.findWalletById(w1)->balance == 4000LL);
}

int main() {
    testStorageAndLookup();
    testDepositsAndCredits();
    testWithdrawalsDebitsAndInactiveWallets();
    std::cout << "All Day 2 WalletService tests passed.\n";
    return 0;
}
