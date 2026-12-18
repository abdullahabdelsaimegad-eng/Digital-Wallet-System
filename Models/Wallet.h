
#pragma once

#include <limits>
#include <stdexcept>

#include "Enums.h"

class Wallet {
private:
    int walletID;
    int ownerUserID;
    long long balance;
    WalletStatus status;

public:

    // Default Constructor
    // Required for: new Wallet[newCapacity]
    Wallet()
        : walletID(0),
          ownerUserID(0),
          balance(0),
          status(WalletStatus::ACTIVE) {
    }

    // Parameterized Constructor
    Wallet(
        int id,
        int ownerID,
        long long initialBalance,
        WalletStatus walletStatus
    )
        : walletID(id),
          ownerUserID(ownerID),
          balance(initialBalance),
          status(walletStatus) {

        if (initialBalance < 0) {
            throw std::invalid_argument(
                "Balance cannot be negative"
            );
        }
    }

    // Getters
    int getWalletID() const {
        return walletID;
    }

    int getOwnerUserID() const {
        return ownerUserID;
    }

    int getId() const {
        return walletID;
    }

    int getOwnerId() const {
        return ownerUserID;
    }

    long long getBalance() const {
        return balance;
    }

    WalletStatus getStatus() const {
        return status;
    }

    // Check wallet status
    bool isActive() const {
        return status == WalletStatus::ACTIVE;
    }

    // Check withdrawal possibility
    bool canWithdraw(long long amount) const {
        return isActive() &&
               amount > 0 &&
               amount <= balance;
    }

    // Debit money
    void debit(long long amount) {
        if (amount <= 0) {
            throw std::invalid_argument(
                "Amount must be positive"
            );
        }

        if (!isActive()) {
            throw std::runtime_error(
                "Wallet is not active"
            );
        }

        if (amount > balance) {
            throw std::runtime_error(
                "Insufficient balance"
            );
        }

        balance -= amount;
    }

    // Credit money
    void credit(long long amount) {
        if (amount <= 0) {
            throw std::invalid_argument(
                "Amount must be positive"
            );
        }

        if (!isActive()) {
            throw std::runtime_error(
                "Wallet is not active"
            );
        }

        if (amount >
            std::numeric_limits<long long>::max() - balance) {

            throw std::overflow_error(
                "Balance overflow"
            );
        }

        balance += amount;
    }

    // Alternative method names
    void withdraw(long long amount) {
        debit(amount);
    }

    void deposit(long long amount) {
        credit(amount);
    }

    // Activate wallet
    void activate() {
        status = WalletStatus::ACTIVE;
    }

    // Freeze wallet
    void freeze() {
        status = WalletStatus::FROZEN;
    }

    // Update wallet status
    void setStatus(WalletStatus newStatus) {
        status = newStatus;
    }
};
