
#pragma once

#include <string>

#include "IPaymentMethod.h"
#include "../Models/Enums.h"
#include "../Services/TransactionService.h"

class BankTransferPayment : public IPaymentMethod {
private:
    TransactionService& transactionService;

public:
    explicit BankTransferPayment(TransactionService& service)
        : transactionService(service) {
    }

    PaymentResult pay(
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    ) override {
        // Local bank transfer simulation.
        TransactionStatus status = transactionService.transfer(
            sourceWalletId,
            destinationWalletId,
            amount
        );

        if (status == TransactionStatus::COMPLETED) {
            return {
                true,
                "Bank transfer simulation completed successfully.",
                status
            };
        }

        return {
            false,
            "Bank transfer simulation was not completed.",
            status
        };
    }

    std::string getMethodName() const override {
        return "Bank Transfer (Simulation)";
    }
};
