
#pragma once

#include <string>

#include "IPaymentMethod.h"
#include "../Models/Enums.h"
#include "../Services/TransactionService.h"

class WalletPayment : public IPaymentMethod {
private:
    TransactionService& transactionService;

public:
    explicit WalletPayment(TransactionService& service)
        : transactionService(service) {
    }

    PaymentResult pay(
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    ) override {
        TransactionStatus status = transactionService.transfer(
            sourceWalletId,
            destinationWalletId,
            amount
        );

        if (status == TransactionStatus::COMPLETED) {
            return {
                true,
                "Wallet payment completed successfully.",
                status
            };
        }

        return {
            false,
            "Wallet payment was not completed.",
            status
        };
    }

    std::string getMethodName() const override {
        return "Wallet Payment";
    }
};
