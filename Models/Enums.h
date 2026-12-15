#pragma once

enum class UserRole {
	CUSTOMER,
	ADMIN
};

enum class WalletStatus {
	ACTIVE,
	FROZEN,
	CLOSED
};

enum class TransactionType {
	DEPOSIT,
	WITHDRAWAL,
	TRANSFER,
	PAYMENT
};

enum class TransactionStatus {
	COMPLETED,
	REVIEW,
	HELD,
	FAILED
};

enum class AlertLevel {
	LOW,
	MEDIUM,
	HIGH
};

enum class FraudDecision {
	ALLOW,
	REVIEW,
	HOLD
};
