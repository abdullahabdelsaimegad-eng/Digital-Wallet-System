
#pragma once

#include <string>

#include "IPaymentMethod.h"
#include "../Models/Enums.h"
#include "../Services/TransactionService.h"

class CardPayment : public IPaymentMethod {
private:
    TransactionService& transactionService;

public:
    explicit CardPayment(TransactionService& service)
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
                "Card payment completed successfully.",
                status
            };
        }

        return {
            false,
            "Card payment failed.",
            status
        };
    }

    std::string getMethodName() const override {
        return "Card Payment ";
    }
};
