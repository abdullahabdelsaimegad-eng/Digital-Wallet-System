#pragma once

#include <ctime>

#include "Enums.h"

class Transaction {

private:

    int transactionID;

    int sourceWalletID;

    int destinationWalletID;

    long long amount;

    std::time_t timestamp;

    TransactionType type;

    TransactionStatus status;

public:

    // Constructor

    Transaction(int id,

                int sourceID,

                int destinationID,

                long long transactionAmount,

                std::time_t transactionTime,

                TransactionType transactionType,

                TransactionStatus transactionStatus)

        : transactionID(id),

          sourceWalletID(sourceID),

          destinationWalletID(destinationID),

          amount(transactionAmount),

          timestamp(transactionTime),

          type(transactionType),

          status(transactionStatus)

    {

    }

    // Getters

    int getTransactionID() const {

        return transactionID;

    }

    int getSourceWalletID() const {

        return sourceWalletID;

    }

    int getDestinationWalletID() const {

        return destinationWalletID;

    }

    long long getAmount() const {

        return amount;

    }

    std::time_t getTimestamp() const {

        return timestamp;

    }

    TransactionType getType() const {

        return type;

    }

    TransactionStatus getStatus() const {

        return status;

    }

    // Setter

    void setStatus(TransactionStatus newStatus) {

        status = newStatus;

    }

};