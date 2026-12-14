#pragma once

#include <string>
#include "../Models/Enums.h"

struct PaymentResult
{
    bool success;
    std::string message;
    TransactionStatus status;
};

class IPaymentMethod
{
public:
    virtual PaymentResult pay(
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    ) = 0;

    virtual std::string getMethodName() const = 0;

    virtual ~IPaymentMethod() = default;
};