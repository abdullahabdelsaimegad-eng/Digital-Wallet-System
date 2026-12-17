#pragma once

#include <string>
#include "Enums.h"

class FraudAlert {
private:
	int transactionID;
	int riskScore;
	AlertLevel level;
	std::string reason;

public:
	FraudAlert(int transactionID, int riskScore,
			   AlertLevel level, const std::string& reason)
		: transactionID(transactionID),
		  riskScore(riskScore),
		  level(level),
		  reason(reason) {
	}

	int getTransactionID() const {
		return transactionID;
	}

	int getRiskScore() const {
		return riskScore;
	}

	AlertLevel getLevel() const {
		return level;
	}

	std::string getReason() const {
		return reason;
	}
};
