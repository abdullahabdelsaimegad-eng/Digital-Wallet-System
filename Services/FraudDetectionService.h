
#pragma once

#include <string>

#include "../Models/FraudAlert.h"
#include "../Models/Transaction.h"
#include "../Models/Enums.h"
#include "../DataStructures/MaxHeap.h"

class FraudDetectionService {
private:
    MaxHeap<FraudAlert> alerts;

    int calculateRisk(
        const Transaction& transaction,
        int recentTransactionCount,
        bool wouldCreateCycle
    ) const {
        int riskScore = 0;

        if (transaction.getAmount() >= 1000000LL) {
            riskScore += 30;
        }

        if (recentTransactionCount >= 5) {
            riskScore += 25;
        }

        if (wouldCreateCycle) {
            riskScore += 35;
        }

        return riskScore > 100 ? 100 : riskScore;
    }

    static AlertLevel getAlertLevel(int score) {
        if (score >= 60) {
            return AlertLevel::HIGH;
        }

        if (score >= 30) {
            return AlertLevel::MEDIUM;
        }

        return AlertLevel::LOW;
    }

    static FraudDecision getDecision(int score) {
        if (score >= 60) {
            return FraudDecision::HOLD;
        }

        if (score >= 30) {
            return FraudDecision::REVIEW;
        }

        return FraudDecision::ALLOW;
    }

    static std::string buildReason(
        const Transaction& transaction,
        int recentTransactionCount,
        bool wouldCreateCycle
    ) {
        std::string reason;

        if (transaction.getAmount() >= 1000000LL) {
            reason += "Large transaction";
        }

        if (recentTransactionCount >= 5) {
            if (!reason.empty()) {
                reason += "; ";
            }

            reason += "Rapid transactions";
        }

        if (wouldCreateCycle) {
            if (!reason.empty()) {
                reason += "; ";
            }

            reason += "Potential transfer cycle";
        }

        return reason;
    }

public:
    using AlertCallback = void (*)(
        const FraudAlert&,
        void*
    );

    // Evaluate a transaction and save an alert when needed.
    FraudDecision evaluate(
        const Transaction& transaction,
        int recentTransactionCount,
        bool wouldCreateCycle
    ) {
        int riskScore = calculateRisk(
            transaction,
            recentTransactionCount,
            wouldCreateCycle
        );

        FraudDecision decision = getDecision(riskScore);

        if (riskScore >= 30) {
            FraudAlert alert(
                transaction.getTransactionID(),
                riskScore,
                getAlertLevel(riskScore),
                buildReason(
                    transaction,
                    recentTransactionCount,
                    wouldCreateCycle
                )
            );

            alerts.push(alert);
        }

        return decision;
    }

    bool hasAlerts() const {
        return !alerts.empty();
    }

    const FraudAlert* getHighestRiskAlert() const {
        if (alerts.empty()) {
            return nullptr;
        }

        return &alerts.peek();
    }

    bool popHighestRiskAlert() {
        if (alerts.empty()) {
            return false;
        }

        alerts.pop();
        return true;
    }

    int getAlertCount() const {
        return alerts.size();
    }

    // Required by DataManager.
    void clearAlerts() {
        alerts.clear();
    }

    // Restore an alert from JSON.
    bool addAlert(const FraudAlert& alert) {
        int score = alert.getRiskScore();

        if (score < 30 || score > 100) {
            return false;
        }

        if (score >= 60 &&
            alert.getLevel() != AlertLevel::HIGH) {
            return false;
        }

        if (score < 60 &&
            alert.getLevel() != AlertLevel::MEDIUM) {
            return false;
        }

        alerts.push(alert);
        return true;
    }

    // Export alerts without modifying the original heap.
    void forEachAlert(
        AlertCallback callback,
        void* context
    ) const {
        if (callback == nullptr) {
            return;
        }

        MaxHeap<FraudAlert> snapshot(alerts);

        while (!snapshot.empty()) {
            FraudAlert current = snapshot.extractMax();
            callback(current, context);
        }
    }
};
