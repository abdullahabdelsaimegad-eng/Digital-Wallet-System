#pragma once
#include "../Models/Wallet.h"

class WalletService {
private:
    Wallet* wallets;
    int count;
    int capacity;
    int nextWalletId;

    void resize(int newCapacity) {
        if (newCapacity <= 0) {
            newCapacity = 4;
        }
        Wallet* updated = new Wallet[newCapacity];
        for (int i = 0; i < count; ++i) {
            updated[i] = wallets[i];
        }
        delete[] wallets;
        wallets = updated;
        capacity = newCapacity;
    }

    void ensureCapacity() {
        if (count >= capacity) {
            int targetCapacity = (capacity > 0) ? (capacity * 2) : 4;
            resize(targetCapacity);
        }
    }

public:
    explicit WalletService(int initialCapacity = 4)
        : wallets(nullptr), count(0), capacity(0), nextWalletId(1) {
        int cap = (initialCapacity > 0) ? initialCapacity : 4;
        wallets = new Wallet[cap];
        capacity = cap;
    }

    ~WalletService() {
        delete[] wallets;
        wallets = nullptr;
        count = 0;
        capacity = 0;
    }

    WalletService(const WalletService&) = delete;
    WalletService& operator=(const WalletService&) = delete;

    int createWallet(int ownerUserId) {
        ensureCapacity();
        int id = nextWalletId++;
        Wallet w;
        w.id = id;
        w.ownerUserId = ownerUserId;
        w.balance = 0LL;
        w.active = true;
        wallets[count++] = w;
        return id;
    }

    Wallet* findWalletById(int walletId) {
        for (int i = 0; i < count; ++i) {
            if (wallets[i].id == walletId) {
                return &wallets[i];
            }
        }
        return nullptr;
    }

    const Wallet* findWalletById(int walletId) const {
        for (int i = 0; i < count; ++i) {
            if (wallets[i].id == walletId) {
                return &wallets[i];
            }
        }
        return nullptr;
    }

    bool deposit(int walletId, long long amount) {
        if (amount <= 0LL) {
            return false;
        }
        Wallet* wallet = findWalletById(walletId);
        if (wallet == nullptr || !wallet->active) {
            return false;
        }
        wallet->balance += amount;
        return true;
    }

    bool withdraw(int walletId, long long amount) {
        if (amount <= 0LL) {
            return false;
        }
        Wallet* wallet = findWalletById(walletId);
        if (wallet == nullptr || !wallet->active || wallet->balance < amount) {
            return false;
        }
        wallet->balance -= amount;
        return true;
    }

    bool debit(int walletId, long long amount) {
        return withdraw(walletId, amount);
    }

    bool credit(int walletId, long long amount) {
        return deposit(walletId, amount);
    }

    int getWalletCount() const {
        return count;
    }

    void loadWallet(const Wallet& wallet) {
        ensureCapacity();
        wallets[count++] = wallet;
        if (wallet.id >= nextWalletId) {
            nextWalletId = wallet.id + 1;
        }
    }
};