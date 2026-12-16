#pragma once
#include <ctime>
#include "../Models/Transaction.h"
#include "../Models/Enums.h"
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

public:
    TransactionService(WalletService& walletServiceRef,
                       FraudDetectionService& fraudServiceRef,
                       DoublyLinkedList<Transaction>& historyRef,
                       WalletGraph& graphRef)
        : walletService(walletServiceRef),
          fraudService(fraudServiceRef),
          history(historyRef),
          graph(graphRef),
          nextTransactionId(1) {}

    bool transfer(int sourceWalletId, int destinationWalletId, long long amount) {
        // 1. basic validation
        if (amount <= 0LL) {
            return false;
        }
        if (sourceWalletId == destinationWalletId) {
            return false;
        }
        Wallet* source = walletService.findWalletById(sourceWalletId);
        Wallet* destination = walletService.findWalletById(destinationWalletId);
        if (source == nullptr || destination == nullptr) {
            return false;
        }
        if (!source->active || !destination->active) {
            return false;
        }
        if (source->balance < amount) {
            return false;
        }

        
        bool createsCycle = graph.wouldCreateCycle(sourceWalletId, destinationWalletId);

        
        std::time_t now = std::time(nullptr);
        int recentCount = countRecentTransactions(sourceWalletId, now, 60);

        
        Transaction tx;
        tx.id = nextTransactionId;
        tx.sourceWalletId = sourceWalletId;
        tx.destinationWalletId = destinationWalletId;
        tx.amount = amount;
        tx.timestamp = now;

        
        FraudDecision decision = fraudService.evaluate(tx, recentCount, createsCycle);
        if (decision != FraudDecision::ALLOW) {
            return false;
        }

        // 6. move money, with rollback if the credit fails
        if (!walletService.debit(sourceWalletId, amount)) {
            return false;
        }
        if (!walletService.credit(destinationWalletId, amount)) {
            walletService.credit(sourceWalletId, amount); // refund
            return false;
        }

        history.pushBack(tx);
        graph.addTransferEdge(sourceWalletId, destinationWalletId);
        ++nextTransactionId;
        return true;
    }

    int countRecentTransactions(int sourceWalletId, std::time_t now, int windowSeconds) const {
        int total = 0;
        for (int i = 0; i < history.size(); ++i) {
            const Transaction& t = history.getAt(i);
            if (t.sourceWalletId == sourceWalletId &&
                t.timestamp <= now &&
                (now - t.timestamp) <= windowSeconds) {
                ++total;
            }
        }
        return total;
    }

    DoublyLinkedList<Transaction>& getHistory() {
        return history;
    }
};