
#pragma once

#include <memory>
#include <limits>
#include <stdexcept>
#include <exception>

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

        if (newCapacity < count) {
            throw std::invalid_argument(
                "Capacity cannot be smaller than wallet count"
            );
        }

        std::unique_ptr<Wallet[]> updated(
            new Wallet[newCapacity]
        );

        for (int i = 0; i < count; ++i) {
            updated[i] = wallets[i];
        }

        delete[] wallets;
        wallets = updated.release();
        capacity = newCapacity;
    }

    void ensureCapacity() {
        if (count >= capacity) {
            if (capacity > std::numeric_limits<int>::max() / 2) {
                throw std::length_error(
                    "Wallet storage capacity overflow"
                );
            }

            resize(capacity > 0 ? capacity * 2 : 4);
        }
    }

public:
    explicit WalletService(int initialCapacity = 4)
        : wallets(nullptr),
          count(0),
          capacity(0),
          nextWalletId(1) {

        resize(initialCapacity);
    }

    ~WalletService() {
        delete[] wallets;
    }

    WalletService(const WalletService&) = delete;
    WalletService& operator=(const WalletService&) = delete;
    WalletService(WalletService&&) = delete;
    WalletService& operator=(WalletService&&) = delete;

    int createWallet(int ownerUserId) {
        if (ownerUserId <= 0 || nextWalletId <= 0) {
            return -1;
        }

        ensureCapacity();

        int id = nextWalletId;

        Wallet newWallet(
            id,
            ownerUserId,
            0LL,
            WalletStatus::ACTIVE
        );

        wallets[count] = newWallet;
        ++count;

        if (nextWalletId == std::numeric_limits<int>::max()) {
            nextWalletId = 0;
        }
        else {
            ++nextWalletId;
        }

        return id;
    }

    Wallet* findWalletById(int walletId) {
        for (int i = 0; i < count; ++i) {
            if (wallets[i].getWalletID() == walletId) {
                return &wallets[i];
            }
        }

        return nullptr;
    }

    const Wallet* findWalletById(int walletId) const {
        for (int i = 0; i < count; ++i) {
            if (wallets[i].getWalletID() == walletId) {
                return &wallets[i];
            }
        }

        return nullptr;
    }

    bool deposit(int walletId, long long amount) {
        if (amount <= 0) {
            return false;
        }

        Wallet* wallet = findWalletById(walletId);

        if (wallet == nullptr) {
            return false;
        }

        try {
            wallet->credit(amount);
            return true;
        }
        catch (const std::exception&) {
            return false;
        }
    }

    bool withdraw(int walletId, long long amount) {
        if (amount <= 0) {
            return false;
        }

        Wallet* wallet = findWalletById(walletId);

        if (wallet == nullptr) {
            return false;
        }

        try {
            wallet->debit(amount);
            return true;
        }
        catch (const std::exception&) {
            return false;
        }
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
        int walletId = wallet.getWalletID();

        if (walletId <= 0 ||
            findWalletById(walletId) != nullptr) {
            return;
        }

        ensureCapacity();

        wallets[count] = wallet;
        ++count;

        if (nextWalletId > 0 && walletId >= nextWalletId) {
            if (walletId == std::numeric_limits<int>::max()) {
                nextWalletId = 0;
            }
            else {
                nextWalletId = walletId + 1;
            }
        }
    }

    // Required by DataManager before loading saved wallets.
    void clear() {
        count = 0;
        nextWalletId = 1;
    }

    // Required by DataManager to export wallet records.
    void forEachWallet(
        void (*callback)(const Wallet&, void*),
        void* context
    ) const {
        if (callback == nullptr) {
            return;
        }

        for (int i = 0; i < count; ++i) {
            callback(wallets[i], context);
        }
    }
};
