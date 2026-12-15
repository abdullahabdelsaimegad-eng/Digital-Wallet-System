#include <cassert>
#include <iostream>

#include "../Models/User.h"
#include "../Models/Wallet.h"

#include "../Models/Transaction.h"

#include <ctime>

#include <stdexcept>

int main() {
	User user(1, "Rawan", "rawan@gmail.com", "hashed_password",
			  UserRole::CUSTOMER, true);

	assert(user.getUserID() == 1);
	assert(user.getName() == "Rawan");
	assert(user.getEmail() == "rawan@gmail.com");
	assert(user.getPasswordHash() == "hashed_password");
	assert(user.getRole() == UserRole::CUSTOMER);
	assert(user.isActive());

	user.setName("Mariam");
	user.setEmail("mariam@gmail.com");
	user.setPasswordHash("new_hash");
	user.setActive(false);

	assert(user.getName() == "Mariam");
	assert(user.getEmail() == "mariam@gmail.com");
	assert(user.getPasswordHash() == "new_hash");
	assert(!user.isActive());

	std::cout << "All User tests passed!" << std::endl;
	// =========================

    // 1. Test User

    // =========================

    User user2 (

        1,

        "Rawan",

        "rawan@gmail.com",

        "hashed_password",

        UserRole::CUSTOMER,

        true

    );

    assert(user.getUserID() == 1);

    assert(user.getName() == "Rawan");

    assert(user.getEmail() == "rawan@gmail.com");

    assert(user.getPasswordHash() == "hashed_password");

    assert(user.getRole() == UserRole::CUSTOMER);

    assert(user.isActive());

    user.setName("Mariam");

    user.setEmail("mariam@gmail.com");

    user.setPasswordHash("new_hash");

    user.setActive(false);

    assert(user.getName() == "Mariam");

    assert(user.getEmail() == "mariam@gmail.com");

    assert(user.getPasswordHash() == "new_hash");

    assert(!user.isActive());

    // =========================

    // 2. Test Wallet

    // =========================

    Wallet wallet(

        101,

        1,

        5000,

        WalletStatus::ACTIVE

    );

    assert(wallet.getWalletID() == 101);

    assert(wallet.getOwnerUserID() == 1);

    assert(wallet.getBalance() == 5000);

    assert(wallet.getStatus() == WalletStatus::ACTIVE);

    assert(wallet.isActive());

    // Test canWithdraw

    assert(wallet.canWithdraw(2000));

    assert(!wallet.canWithdraw(6000));

    // Test debit

    wallet.debit(1000);

    assert(wallet.getBalance() == 4000);

    // Test credit

    wallet.credit(2000);

    assert(wallet.getBalance() == 6000);

    // Test invalid debit

    bool debitError = false;

    try {

        wallet.debit(7000);

    }

    catch (const std::runtime_error&) {

        debitError = true;

    }

    assert(debitError);

    assert(wallet.getBalance() == 6000);

    // Test invalid credit

    bool creditError = false;

    try {

        wallet.credit(-100);

    }

    catch (const std::invalid_argument&) {

        creditError = true;

    }

    assert(creditError);

    // Test Wallet Status

    wallet.setStatus(WalletStatus::FROZEN);

    assert(!wallet.isActive());

    // =========================

    // 3. Test Transaction

    // =========================

    Transaction transaction(

        201,

        101,

        102,

        2000,

        std::time(nullptr),

        TransactionType::TRANSFER,

        TransactionStatus::COMPLETED

    );

    assert(transaction.getTransactionID() == 201);

    assert(transaction.getSourceWalletID() == 101);

    assert(transaction.getDestinationWalletID() == 102);

    assert(transaction.getAmount() == 2000);

    assert(transaction.getType() == TransactionType::TRANSFER);

    assert(transaction.getStatus() == TransactionStatus::COMPLETED);

    // Test Transaction Status

    transaction.setStatus(TransactionStatus::HELD);

    assert(transaction.getStatus() == TransactionStatus::HELD);

    // =========================

    // All Tests Passed

    // =========================

    std::cout << "All Model Tests Passed Successfully!"

              << std::endl;
	return 0;
}
