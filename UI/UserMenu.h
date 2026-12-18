
#pragma once

#include <iostream>
#include <string>
#include <exception>

#include "../Models/User.h"
#include "../Models/Wallet.h"
#include "../Models/Transaction.h"
#include "../Models/Enums.h"

#include "../Services/AuthenticationService.h"
#include "../Services/WalletService.h"
#include "../Services/TransactionService.h"
#include "../Services/PaymentService.h"

#include "../Payments/IPaymentMethod.h"
#include "../Payments/WalletPayment.h"
#include "../Payments/CardPayment.h"
#include "../Payments/BankTransferPayment.h"

#include "../Storage/DataManager.h"

#include "ConsoleUIHelpers.h"

class UserMenu {
private:

    AuthenticationService& authenticationService;
    WalletService& walletService;
    TransactionService& transactionService;
    PaymentService& paymentService;

    WalletPayment& walletPayment;
    CardPayment& cardPayment;
    BankTransferPayment& bankTransferPayment;

    DataManager& dataManager;

    bool running;

    // =========================================
    // Input Helpers
    // =========================================

    int readChoice() {

        std::string input =
            ConsoleUI::readLine("\nSelect an option: ");

        if (input.empty())
            return -1;

        int value = 0;

        for (unsigned char ch : input) {

            if (ch < '0' || ch > '9')
                return -1;

            value = value * 10 + (ch - '0');

            if (value > 1000)
                return -1;
        }

        return value;
    }

    bool readWalletId(
        const std::string& prompt,
        int& walletId
    ) {

        const std::string input =
            ConsoleUI::readLine(prompt);

        if (!ConsoleUI::parsePositiveInt(input, walletId)) {

            std::cout << "\nInvalid wallet ID.\n";
            return false;
        }

        return true;
    }

    bool readAmount(long long& amount) {

        const std::string input =
            ConsoleUI::readLine("Amount (EGP): ");

        if (!ConsoleUI::parseMoney(input, amount)) {

            std::cout
                << "\nInvalid amount. "
                << "Example: 100 or 100.50\n";

            return false;
        }

        return true;
    }

    bool confirmAction(const std::string& prompt) {

        const std::string answer =
            ConsoleUI::readLine(prompt + " (Y/N): ");

        return answer == "Y" || answer == "y";
    }

    // =========================================
    // Current User
    // =========================================

    User* getCurrentUser() const {

        return authenticationService.getCurrentUser();
    }

    int getCurrentUserId() const {

        User* user = getCurrentUser();

        return user != nullptr
            ? user->getUserID()
            : 0;
    }

    // =========================================
    // Wallet Ownership
    // =========================================

    bool ownsWallet(int walletId) const {

        const int ownerId = getCurrentUserId();

        if (ownerId <= 0)
            return false;

        const Wallet* wallet =
            walletService.findWalletById(walletId);

        return wallet != nullptr &&
               wallet->getOwnerUserID() == ownerId;
    }

    bool walletExists(int walletId) const {

        return walletService.findWalletById(walletId) != nullptr;
    }

    // =========================================
    // Save Data
    // =========================================

    void saveData() {

        if (!dataManager.saveAll()) {

            std::cout
                << "\n[WARNING] The operation was processed, "
                << "but saving data failed.\n";
        }
    }

    // =========================================
    // Display Header
    // =========================================

    void showHeader(const std::string& title) {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader(title, "CUSTOMER");

        User* user = getCurrentUser();

        if (user != nullptr) {

            std::cout
                << "\n  Welcome, "
                << user->getName()
                << "\n";
        }
    }

    // =========================================
    // Main Dashboard
    // =========================================

    void showDashboard() {

        showHeader("MY ACCOUNT");

        std::cout << "\n  ACCOUNT SERVICES\n\n";

        std::cout << "  1. My Wallets\n";
        std::cout << "  2. Create New Wallet\n";
        std::cout << "  3. Deposit Money\n";
        std::cout << "  4. Withdraw Money\n";
        std::cout << "  5. Transfer Money\n";
        std::cout << "  6. Payments\n";
        std::cout << "  7. Transaction History\n";
        std::cout << "  8. Account Information\n";
        std::cout << "  0. Sign Out\n";

        ConsoleUI::printFooter();
    }

    // =========================================
    // Wallet Display
    // =========================================

    struct WalletDisplayContext {

        int ownerId;
        int displayedCount;
        long long totalBalance;
    };

    static void displayWalletCallback(
        const Wallet& wallet,
        void* context
    ) {

        auto* data =
            static_cast<WalletDisplayContext*>(context);

        if (wallet.getOwnerUserID() != data->ownerId)
            return;

        ++data->displayedCount;

        data->totalBalance += wallet.getBalance();

        std::cout
            << "\n  Wallet ID: "
            << wallet.getWalletID()

            << "\n  Available Balance: "
            << ConsoleUI::formatMoney(wallet.getBalance())

            << "\n  Status: "
            << ConsoleUI::walletStatusName(wallet.getStatus())

            << "\n  --------------------------------------------\n";
    }

    void showWallets() {

        showHeader("MY WALLETS");

        WalletDisplayContext context{
            getCurrentUserId(),
            0,
            0
        };

        walletService.forEachWallet(
            displayWalletCallback,
            &context
        );

        if (context.displayedCount == 0) {

            std::cout
                << "\n  You do not have any wallets yet.\n";
        }

        std::cout
            << "\n  Total Wallets: "
            << context.displayedCount

            << "\n  Total Balance: "
            << ConsoleUI::formatMoney(context.totalBalance)

            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Create Wallet
    // =========================================

    void createWallet() {

        showHeader("CREATE WALLET");

        const int ownerId = getCurrentUserId();

        if (ownerId <= 0) {

            ConsoleUI::printActionResult(
                false,
                "Unable to identify the current account."
            );

            ConsoleUI::pause();
            return;
        }

        std::cout
            << "\n  A new wallet will be created "
            << "for your account.\n";

        if (!confirmAction("\n  Confirm wallet creation?")) {

            std::cout << "\n  Operation cancelled.\n";
            ConsoleUI::pause();
            return;
        }

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return walletService.createWallet(ownerId);
                },
                message
            );

        if (success)
            saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("CREATE WALLET");

        ConsoleUI::printActionResult(
            success,
            message
        );

        ConsoleUI::pause();
    }

    // =========================================
    // Deposit Money
    // =========================================

    void depositMoney() {

        showHeader("DEPOSIT MONEY");

        int walletId = 0;

        if (!readWalletId("Wallet ID: ", walletId)) {

            ConsoleUI::pause();
            return;
        }

        if (!ownsWallet(walletId)) {

            ConsoleUI::printActionResult(
                false,
                "Wallet not found or does not belong to your account."
            );

            ConsoleUI::pause();
            return;
        }

        long long amount = 0;

        if (!readAmount(amount)) {

            ConsoleUI::pause();
            return;
        }

        if (!confirmAction(
            "\n  Confirm deposit of " +
            ConsoleUI::formatMoney(amount) + "?"
        )) {

            std::cout << "\n  Operation cancelled.\n";
            ConsoleUI::pause();
            return;
        }

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return walletService.deposit(walletId, amount);
                },
                message
            );

        if (success)
            saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("DEPOSIT MONEY");

        ConsoleUI::printActionResult(
            success,
            message
        );

        ConsoleUI::pause();
    }

    // =========================================
    // Withdraw Money
    // =========================================

    void withdrawMoney() {

        showHeader("WITHDRAW MONEY");

        int walletId = 0;

        if (!readWalletId("Wallet ID: ", walletId)) {

            ConsoleUI::pause();
            return;
        }

        if (!ownsWallet(walletId)) {

            ConsoleUI::printActionResult(
                false,
                "Wallet not found or does not belong to your account."
            );

            ConsoleUI::pause();
            return;
        }

        const Wallet* wallet =
            walletService.findWalletById(walletId);

        std::cout
            << "\n  Current Balance: "
            << ConsoleUI::formatMoney(wallet->getBalance())
            << "\n";

        long long amount = 0;

        if (!readAmount(amount)) {

            ConsoleUI::pause();
            return;
        }

        if (!confirmAction(
            "\n  Confirm withdrawal of " +
            ConsoleUI::formatMoney(amount) + "?"
        )) {

            std::cout << "\n  Operation cancelled.\n";
            ConsoleUI::pause();
            return;
        }

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return walletService.withdraw(walletId, amount);
                },
                message
            );

        if (success)
            saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("WITHDRAW MONEY");

        ConsoleUI::printActionResult(
            success,
            message
        );

        ConsoleUI::pause();
    }

    // =========================================
    // Transfer Money
    // =========================================

    void transferMoney() {

        showHeader("TRANSFER MONEY");

        int sourceWalletId = 0;
        int destinationWalletId = 0;

        if (!readWalletId(
            "Source Wallet ID: ",
            sourceWalletId
        )) {

            ConsoleUI::pause();
            return;
        }

        if (!ownsWallet(sourceWalletId)) {

            ConsoleUI::printActionResult(
                false,
                "Source wallet does not belong to your account."
            );

            ConsoleUI::pause();
            return;
        }

        if (!readWalletId(
            "Destination Wallet ID: ",
            destinationWalletId
        )) {

            ConsoleUI::pause();
            return;
        }

        if (sourceWalletId == destinationWalletId) {

            ConsoleUI::printActionResult(
                false,
                "Source and destination wallets must be different."
            );

            ConsoleUI::pause();
            return;
        }

        if (!walletExists(destinationWalletId)) {

            ConsoleUI::printActionResult(
                false,
                "Destination wallet was not found."
            );

            ConsoleUI::pause();
            return;
        }

        long long amount = 0;

        if (!readAmount(amount)) {

            ConsoleUI::pause();
            return;
        }

        std::cout
            << "\n  From Wallet: "
            << sourceWalletId

            << "\n  To Wallet: "
            << destinationWalletId

            << "\n  Amount: "
            << ConsoleUI::formatMoney(amount)
            << "\n";

        if (!confirmAction("\n  Confirm transfer?")) {

            std::cout << "\n  Operation cancelled.\n";
            ConsoleUI::pause();
            return;
        }

        TransactionStatus status =
            TransactionStatus::FAILED;

        std::string message;

        const bool executed =
            ConsoleUI::runServiceAction(
                [&]() {
                    status = transactionService.transfer(
                        sourceWalletId,
                        destinationWalletId,
                        amount
                    );

                    return true;
                },
                message
            );

        if (!executed) {

            ConsoleUI::clearScreen();

            ConsoleUI::printHeader("TRANSFER RESULT");

            ConsoleUI::printActionResult(
                false,
                message
            );

            ConsoleUI::pause();
            return;
        }

        // REVIEW and HELD results may create fraud alerts,
        // so the system data must also be saved.
        saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("TRANSFER RESULT");

        std::cout
            << "\n  From Wallet: "
            << sourceWalletId

            << "\n  To Wallet: "
            << destinationWalletId

            << "\n  Amount: "
            << ConsoleUI::formatMoney(amount)

            << "\n  Status: "
            << ConsoleUI::transactionStatusName(status)
            << "\n";

        if (status == TransactionStatus::COMPLETED) {

            std::cout
                << "\n  Transfer completed successfully.\n";

        } else if (status == TransactionStatus::REVIEW) {

            std::cout
                << "\n  Transaction requires additional review.\n";

        } else if (status == TransactionStatus::HELD) {

            std::cout
                << "\n  Transaction has been held for security review.\n";

        } else {

            std::cout
                << "\n  Transaction could not be completed.\n";
        }

        ConsoleUI::pause();
    }

    // =========================================
    // Payments Menu
    // =========================================

    void paymentsMenu() {

        bool paymentMenuRunning = true;

        while (paymentMenuRunning) {

            ConsoleUI::clearScreen();

            ConsoleUI::printHeader("PAYMENTS");

            std::cout << "\n";

            std::cout << "  1. Wallet Payment\n";
            std::cout << "  2. Card Payment\n";
            std::cout << "  3. Bank Transfer Payment\n";
            std::cout << "  0. Back\n";

            ConsoleUI::printFooter();

            const int choice = readChoice();

            switch (choice) {

                case 1:

                    processPayment(walletPayment);
                    break;

                case 2:

                    processPayment(cardPayment);
                    break;

                case 3:

                    processPayment(bankTransferPayment);
                    break;

                case 0:

                    paymentMenuRunning = false;
                    break;

                default:

                    std::cout << "\n  Invalid option.\n";
                    ConsoleUI::pause();
                    break;
            }
        }
    }

    // =========================================
    // Process Payment
    // =========================================

    void processPayment(IPaymentMethod& method) {

        showHeader(
            std::string("PAYMENT - ") + method.getMethodName()
        );

        int sourceWalletId = 0;
        int destinationWalletId = 0;

        if (!readWalletId(
            "Source Wallet ID: ",
            sourceWalletId
        )) {

            ConsoleUI::pause();
            return;
        }

        if (!ownsWallet(sourceWalletId)) {

            ConsoleUI::printActionResult(
                false,
                "Source wallet does not belong to your account."
            );

            ConsoleUI::pause();
            return;
        }

        if (!readWalletId(
            "Destination Wallet ID: ",
            destinationWalletId
        )) {

            ConsoleUI::pause();
            return;
        }

        if (!walletExists(destinationWalletId)) {

            ConsoleUI::printActionResult(
                false,
                "Destination wallet was not found."
            );

            ConsoleUI::pause();
            return;
        }

        long long amount = 0;

        if (!readAmount(amount)) {

            ConsoleUI::pause();
            return;
        }

        std::cout
            << "\n  Payment Method: "
            << method.getMethodName()

            << "\n  Source Wallet: "
            << sourceWalletId

            << "\n  Destination Wallet: "
            << destinationWalletId

            << "\n  Amount: "
            << ConsoleUI::formatMoney(amount)
            << "\n";

        if (!confirmAction("\n  Confirm payment?")) {

            std::cout << "\n  Operation cancelled.\n";
            ConsoleUI::pause();
            return;
        }

        PaymentResult result{
            false,
            "Payment failed.",
            TransactionStatus::FAILED
        };

        try {

            result = paymentService.processPayment(
                method,
                sourceWalletId,
                destinationWalletId,
                amount
            );

        } catch (const std::exception& ex) {

            ConsoleUI::clearScreen();

            ConsoleUI::printHeader("PAYMENT RESULT");

            ConsoleUI::printActionResult(
                false,
                ex.what()
            );

            ConsoleUI::pause();
            return;
        }

        saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("PAYMENT RESULT");

        std::cout
            << "\n  Payment Method: "
            << method.getMethodName()

            << "\n  Status: "
            << ConsoleUI::transactionStatusName(result.status)

            << "\n  Message: "
            << result.message
            << "\n";

        if (result.status == TransactionStatus::COMPLETED) {

            std::cout
                << "\n  Payment completed successfully.\n";
        }

        ConsoleUI::pause();
    }

    // =========================================
    // Transaction History
    // =========================================

    struct HistoryContext {

        const WalletService* walletService;
        int ownerId;
        int displayedCount;
    };

    static void displayTransactionCallback(
        const Transaction& transaction,
        void* context
    ) {

        auto* data =
            static_cast<HistoryContext*>(context);

        const Wallet* source =
            data->walletService->findWalletById(
                transaction.getSourceWalletID()
            );

        const Wallet* destination =
            data->walletService->findWalletById(
                transaction.getDestinationWalletID()
            );

        const bool belongsToUser =
            (source != nullptr &&
             source->getOwnerUserID() == data->ownerId)
            ||
            (destination != nullptr &&
             destination->getOwnerUserID() == data->ownerId);

        if (!belongsToUser)
            return;

        ++data->displayedCount;

        std::cout
            << "\n  Transaction ID: "
            << transaction.getTransactionID()

            << "\n  From Wallet: "
            << transaction.getSourceWalletID()

            << "\n  To Wallet: "
            << transaction.getDestinationWalletID()

            << "\n  Amount: "
            << ConsoleUI::formatMoney(transaction.getAmount())

            << "\n  Type: "
            << ConsoleUI::transactionTypeName(
                transaction.getType()
            )

            << "\n  Status: "
            << ConsoleUI::transactionStatusName(
                transaction.getStatus()
            )

            << "\n  Date: "
            << ConsoleUI::formatTimestamp(
                transaction.getTimestamp()
            )

            << "\n  --------------------------------------------\n";
    }

    void showTransactionHistory() {

        showHeader("TRANSACTION HISTORY");

        HistoryContext context{
            &walletService,
            getCurrentUserId(),
            0
        };

        const auto& history =
            transactionService.getHistory();

        history.forEachForward(
            displayTransactionCallback,
            &context
        );

        if (context.displayedCount == 0) {

            std::cout
                << "\n  No transactions found for your wallets.\n";
        }

        std::cout
            << "\n  Total Transactions: "
            << context.displayedCount
            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Account Information
    // =========================================

    void showAccountInformation() {

        showHeader("ACCOUNT INFORMATION");

        User* user = getCurrentUser();

        if (user == nullptr) {

            std::cout
                << "\n  No active account session.\n";

            ConsoleUI::pause();
            return;
        }

        std::cout
            << "\n  User ID: "
            << user->getUserID()

            << "\n  Name: "
            << user->getName()

            << "\n  Email: "
            << user->getEmail()

            << "\n  Account Type: "
            << ConsoleUI::roleName(user->getRole())

            << "\n  Account Status: "
            << (user->isActive() ? "Active" : "Inactive")

            << "\n";

        ConsoleUI::pause();
    }

public:

    // =========================================
    // Constructor
    // =========================================

    UserMenu(
        AuthenticationService& auth,
        WalletService& wallets,
        TransactionService& transactions,
        PaymentService& payments,
        WalletPayment& walletPay,
        CardPayment& cardPay,
        BankTransferPayment& bankPay,
        DataManager& data
    )

        : authenticationService(auth),
          walletService(wallets),
          transactionService(transactions),
          paymentService(payments),
          walletPayment(walletPay),
          cardPayment(cardPay),
          bankTransferPayment(bankPay),
          dataManager(data),
          running(false) {
    }

    // =========================================
    // Handle Menu Choice
    // =========================================

    void handleChoice(int choice) {

        switch (choice) {

            case 1:

                showWallets();
                break;

            case 2:

                createWallet();
                break;

            case 3:

                depositMoney();
                break;

            case 4:

                withdrawMoney();
                break;

            case 5:

                transferMoney();
                break;

            case 6:

                paymentsMenu();
                break;

            case 7:

                showTransactionHistory();
                break;

            case 8:

                showAccountInformation();
                break;

            case 0:

                running = false;
                break;

            default:

                std::cout
                    << "\n  Invalid option. Please try again.\n";

                ConsoleUI::pause();
                break;
        }
    }

    // =========================================
    // Show User Menu
    // =========================================

    void show() {

        running = true;

        while (running) {

            showDashboard();

            const int choice = readChoice();

            handleChoice(choice);
        }

        ConsoleUI::clearScreen();
    }
};
