#include "../Services/WalletService.h"
#include <cassert>
#include <iostream>

int main() {
    WalletService service;
    assert(service.getWalletCount() == 0);
    assert(service.findWalletById(999) == nullptr);

    int w1 = service.createWallet(101);
    int w2 = service.createWallet(101);
    int w3 = service.createWallet(202);
    assert(service.getWalletCount() == 3);
    assert(service.findWalletById(w1) != nullptr);
    assert(service.findWalletById(w2) != nullptr);
    assert(service.findWalletById(w3) != nullptr);

    assert(!service.deposit(w1, 0LL));
    assert(!service.deposit(w1, -50LL));
    assert(service.findWalletById(w1)->balance == 0LL);

    assert(service.deposit(w1, 10000LL)); // 100.00 EGP in minor units
    assert(service.findWalletById(w1)->balance == 10000LL);

    assert(!service.withdraw(w1, 20000LL));
    assert(service.findWalletById(w1)->balance == 10000LL);

    assert(service.withdraw(w1, 10000LL));
    assert(service.findWalletById(w1)->balance == 0LL);

    service.findWalletById(w3)->active = false;
    assert(!service.deposit(w3, 500LL));
    assert(!service.withdraw(w3, 500LL));

    std::cout << "WalletService tests passed.\n";
    return 0;
}