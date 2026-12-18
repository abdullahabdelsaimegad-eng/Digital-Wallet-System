
#pragma once

#include <ctime>
#include <limits>

#include "../Models/Transaction.h"
#include "../Models/Enums.h"
#include "../Models/Wallet.h"

#include "WalletService.h"
#include "FraudDetectionService.h"

#include "../DataStructures/DoublyLinkedList.h"
#include "../DataStructures/WalletGraph.h"

class TransactionService {
private:
    WalletService& walletService;
    FraudDetectionService& fraudService;
    DoublyLinkedList<Transaction>& history;
    WalletGraph& graph;

    int nextTransactionId;

    struct RecentTransactionContext {
        int sourceWalletId;
        std::time_t now;
        int windowSeconds;
        int count;
    };

    // Count transactions belonging to a source wallet
    // within the specified time window.
    static void inspectRecentTransaction(
        const Transaction& transaction,
        void* rawContext
    ) {
        auto* context =
            static_cast<RecentTransactionContext*>(rawContext);

        if (context == nullptr) {
            return;
        }

        if (transaction.getSourceWalletID() !=
            context->sourceWalletId) {
            return;
        }

        std::time_t transactionTime =
            transaction.getTimestamp();

        if (transactionTime <= context->now &&
            context->now - transactionTime <=
                context->windowSeconds) {

            ++context->count;
        }
    }

    // Generate the next transaction ID.
    // Returns -1 if IDs are exhausted.
    int generateTransactionId() {
        if (nextTransactionId <= 0) {
            return -1;
        }

        int currentId = nextTransactionId;

        if (nextTransactionId ==
            std::numeric_limits<int>::max()) {

            nextTransactionId = 0;
        }
        else {
            ++nextTransactionId;
        }

        return currentId;
    }

    // Refund the source wallet after source debit
    // if destination credit fails.
    bool refundSourceWallet(
        int sourceWalletId,
        long long amount
    ) {
        return walletService.credit(sourceWalletId, amount);
    }

    // Roll back a completed balance transfer.
    bool rollbackTransfer(
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    ) {
        // Remove the transferred amount from destination.
        if (!walletService.debit(destinationWalletId, amount)) {
            return false;
        }

        // Return the amount to source.
        if (!walletService.credit(sourceWalletId, amount)) {
            // Restore destination if source refund fails.
            walletService.credit(destinationWalletId, amount);
            return false;
        }

        return true;
    }

public:

    // Constructor.
    TransactionService(
        WalletService& walletServiceRef,
        FraudDetectionService& fraudServiceRef,
        DoublyLinkedList<Transaction>& historyRef,
        WalletGraph& graphRef
    )
        : walletService(walletServiceRef),
          fraudService(fraudServiceRef),
          history(historyRef),
          graph(graphRef),
          nextTransactionId(1) {
    }

    // Prevent copying and moving.
    TransactionService(const TransactionService&) = delete;
    TransactionService& operator=(const TransactionService&) = delete;

    TransactionService(TransactionService&&) = delete;
    TransactionService& operator=(TransactionService&&) = delete;

    // Transfer money between two wallets.
    TransactionStatus transfer(
        int sourceWalletId,
        int destinationWalletId,
        long long amount
    ) {
        // 1. Validate the amount.
        if (amount <= 0) {
            return TransactionStatus::FAILED;
        }

        // 2. Prevent self-transfer.
        if (sourceWalletId == destinationWalletId) {
            return TransactionStatus::FAILED;
        }

        // 3. Find source and destination wallets.
        Wallet* source =
            walletService.findWalletById(sourceWalletId);

        Wallet* destination =
            walletService.findWalletById(destinationWalletId);

        if (source == nullptr || destination == nullptr) {
            return TransactionStatus::FAILED;
        }

        // 4. Validate wallet status.
        if (!source->isActive() ||
            !destination->isActive()) {

            return TransactionStatus::FAILED;
        }

        // 5. Check source balance.
        if (!source->canWithdraw(amount)) {
            return TransactionStatus::FAILED;
        }

        // 6. Ensure both wallets exist in the graph.
        graph.addWalletNode(sourceWalletId);
        graph.addWalletNode(destinationWalletId);

        // 7. Check whether the proposed edge creates a cycle.
        bool createsCycle = graph.wouldCreateCycle(
            sourceWalletId,
            destinationWalletId
        );

        // 8. Count recent transactions within 60 seconds.
        std::time_t now = std::time(nullptr);

        int recentCount = countRecentTransactions(
            sourceWalletId,
            now,
            60
        );

        // 9. Generate a transaction ID.
        int transactionId = generateTransactionId();

        if (transactionId <= 0) {
            return TransactionStatus::FAILED;
        }

        // 10. Create the transaction.
        Transaction transaction(
            transactionId,
            sourceWalletId,
            destinationWalletId,
            amount,
            now,
            TransactionType::TRANSFER,
            TransactionStatus::REVIEW
        );

        // 11. Evaluate the transaction.
        FraudDecision decision = fraudService.evaluate(
            transaction,
            recentCount,
            createsCycle
        );

        // 12. Reject transactions requiring review or hold.
        if (decision == FraudDecision::REVIEW) {
            return TransactionStatus::REVIEW;
        }

        if (decision == FraudDecision::HOLD) {
            return TransactionStatus::HELD;
        }

        if (decision != FraudDecision::ALLOW) {
            return TransactionStatus::FAILED;
        }

        // 13. Debit the source wallet.
        if (!walletService.debit(sourceWalletId, amount)) {
            return TransactionStatus::FAILED;
        }

        // 14. Credit the destination wallet.
        if (!walletService.credit(destinationWalletId, amount)) {
            // Refund source when destination credit fails.
            refundSourceWallet(sourceWalletId, amount);

            return TransactionStatus::FAILED;
        }

        // 15. Mark transaction as completed.
        transaction.setStatus(TransactionStatus::COMPLETED);

        // 16. Append the transaction to history.
        try {
            history.append(transaction);
        }
        catch (...) {
            // Restore both wallet balances.
            rollbackTransfer(
                sourceWalletId,
                destinationWalletId,
                amount
            );

            return TransactionStatus::FAILED;
        }

        // 17. Add the successful transfer to the graph.
        bool edgeAdded = false;

        try {
            edgeAdded = graph.addTransferEdge(
                sourceWalletId,
                destinationWalletId
            );
        }
        catch (...) {
            // Remove the history record.
            history.removeLast();

            // Restore wallet balances.
            rollbackTransfer(
                sourceWalletId,
                destinationWalletId,
                amount
            );

            return TransactionStatus::FAILED;
        }

        if (!edgeAdded) {
            history.removeLast();

            rollbackTransfer(
                sourceWalletId,
                destinationWalletId,
                amount
            );

            return TransactionStatus::FAILED;
        }

        return TransactionStatus::COMPLETED;
    }

    // Count recent transactions from a specific source wallet.
    int countRecentTransactions(
        int sourceWalletId,
        std::time_t now,
        int windowSeconds
    ) const {
        if (windowSeconds < 0) {
            return 0;
        }

        RecentTransactionContext context{
            sourceWalletId,
            now,
            windowSeconds,
            0
        };

        history.forEachForward(
            &TransactionService::inspectRecentTransaction,
            &context
        );

        return context.count;
    }

    // Get mutable transaction history.
    DoublyLinkedList<Transaction>& getHistory() {
        return history;
    }

    // Get read-only transaction history.
    const DoublyLinkedList<Transaction>& getHistory() const {
        return history;
    }

    // Reset transaction history and rebuild graph vertices
    // from the wallets already loaded by WalletService.
    void resetForLoading() {
        history.clear();
        graph.clear();

        nextTransactionId = 1;

        walletService.forEachWallet(
            [](const Wallet& wallet, void* context) {
                auto* currentGraph =
                    static_cast<WalletGraph*>(context);

                currentGraph->addWalletNode(
                    wallet.getWalletID()
                );
            },
            &graph
        );
    }

    // Load an existing transaction into history.
    // Rebuild graph edges only for completed transfers.
    bool loadTransaction(const Transaction& transaction) {
        int transactionId =
            transaction.getTransactionID();

        if (transactionId <= 0) {
            return false;
        }

        // Ensure transaction wallets exist in the graph.
        graph.addWalletNode(
            transaction.getSourceWalletID()
        );

        graph.addWalletNode(
            transaction.getDestinationWalletID()
        );

        // Append the transaction to history.
        history.append(transaction);

        try {
            // Only completed transfers belong in the graph.
            if (transaction.getStatus() ==
                    TransactionStatus::COMPLETED &&
                transaction.getType() ==
                    TransactionType::TRANSFER) {

                bool added = graph.addTransferEdge(
                    transaction.getSourceWalletID(),
                    transaction.getDestinationWalletID()
                );

                if (!added) {
                    history.removeLast();
                    return false;
                }
            }
        }
        catch (...) {
            history.removeLast();
            throw;
        }

        // Update the next transaction ID.
        if (nextTransactionId > 0 &&
            transactionId >= nextTransactionId) {

            if (transactionId ==
                std::numeric_limits<int>::max()) {

                nextTransactionId = 0;
            }
            else {
                nextTransactionId = transactionId + 1;
            }
        }

        return true;
    }
};
