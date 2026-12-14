#pragma once

#include "../Payments/IPaymentMethod.h"

class PaymentService
{
public:
    PaymentResult processPayment(
        IPaymentMethod& method,
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    )
    {
        return method.pay(
            sourceWalletId,
            destinationWalletId,
            amount
        );
    }
};