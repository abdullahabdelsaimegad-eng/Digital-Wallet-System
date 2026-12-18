
#pragma once

#include <iostream>
#include <string>

#include "../Models/User.h"
#include "../Models/Wallet.h"
#include "../Models/Transaction.h"
#include "../Models/FraudAlert.h"
#include "../Models/Enums.h"

#include "../Repositories/UserRepository.h"

#include "../Services/AuthenticationService.h"
#include "../Services/WalletService.h"
#include "../Services/TransactionService.h"
#include "../Services/FraudDetectionService.h"

#include "../Storage/DataManager.h"

#include "ConsoleUIHelpers.h"

class AdminMenu {

private:

    AuthenticationService& authenticationService;
    UserRepository& userRepository;
    WalletService& walletService;
    TransactionService& transactionService;
    FraudDetectionService& fraudDetectionService;
    DataManager& dataManager;

    bool running;

    // =========================================
    // Read Menu Choice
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

    // =========================================
    // Read Positive Integer
    // =========================================

    bool readPositiveInt(
        const std::string& prompt,
        int& value
    ) {

        const std::string input =
            ConsoleUI::readLine(prompt);

        if (!ConsoleUI::parsePositiveInt(input, value)) {

            std::cout << "\nInvalid ID.\n";
            return false;
        }

        return true;
    }

    // =========================================
    // Confirm Action
    // =========================================

    bool confirmAction(const std::string& prompt) {

        const std::string answer =
            ConsoleUI::readLine(prompt + " (Y/N): ");

        return answer == "Y" || answer == "y";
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
    // Show Header
    // =========================================

    void showHeader(const std::string& title) {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader(
            title,
            "ADMIN"
        );

        User* admin =
            authenticationService.getCurrentUser();

        if (admin != nullptr) {

            std::cout
                << "\n  Administrator: "
                << admin->getName()
                << "\n";
        }
    }

    // =========================================
    // Main Dashboard
    // =========================================

    void showDashboard() {

        showHeader("ADMINISTRATION");

        std::cout << "\n  MANAGEMENT\n\n";

        std::cout << "  1. Customer Accounts\n";
        std::cout << "  2. Wallet Management\n";
        std::cout << "  3. Transaction Records\n";
        std::cout << "  4. Fraud Alerts\n";
        std::cout << "  5. Risk Monitoring\n";
        std::cout << "  6. Manage Wallet Status\n";
        std::cout << "  0. Sign Out\n";

        ConsoleUI::printFooter();
    }

    // =========================================
    // Customer Accounts
    // =========================================

    struct UserDisplayContext {
        int displayedCount = 0;
    };

    static void displayUserCallback(
        int userId,
        User& user,
        void* context
    ) {

        auto* data =
            static_cast<UserDisplayContext*>(context);

        ++data->displayedCount;

        std::cout
            << "\n  User ID: "
            << userId

            << "\n  Name: "
            << user.getName()

            << "\n  Email: "
            << user.getEmail()

            << "\n  Role: "
            << ConsoleUI::roleName(user.getRole())

            << "\n  Status: "
            << (user.isActive() ? "Active" : "Inactive")

            << "\n  --------------------------------------------\n";
    }

    void showCustomers() {

        showHeader("CUSTOMER ACCOUNTS");

        UserDisplayContext context;

        userRepository.forEachUser(
            displayUserCallback,
            &context
        );

        if (context.displayedCount == 0) {

            std::cout
                << "\n  No accounts found.\n";
        }

        std::cout
            << "\n  Total Accounts: "
            << context.displayedCount
            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Wallet Management
    // =========================================

    struct WalletDisplayContext {
        int displayedCount = 0;
    };

    static void displayWalletCallback(
        const Wallet& wallet,
        void* context
    ) {

        auto* data =
            static_cast<WalletDisplayContext*>(context);

        ++data->displayedCount;

        std::cout
            << "\n  Wallet ID: "
            << wallet.getWalletID()

            << "\n  Owner ID: "
            << wallet.getOwnerUserID()

            << "\n  Balance: "
            << ConsoleUI::formatMoney(wallet.getBalance())

            << "\n  Status: "
            << ConsoleUI::walletStatusName(wallet.getStatus())

            << "\n  --------------------------------------------\n";
    }

    void showAllWallets() {

        showHeader("WALLET MANAGEMENT");

        WalletDisplayContext context;

        walletService.forEachWallet(
            displayWalletCallback,
            &context
        );

        if (context.displayedCount == 0) {

            std::cout
                << "\n  No wallets found.\n";
        }

        std::cout
            << "\n  Total Wallets: "
            << context.displayedCount
            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Transaction Records
    // =========================================

    struct TransactionDisplayContext {
        int displayedCount = 0;
    };

    static void displayTransactionCallback(
        const Transaction& transaction,
        void* context
    ) {

        auto* data =
            static_cast<TransactionDisplayContext*>(context);

        ++data->displayedCount;

        std::cout
            << "\n  Transaction ID: "
            << transaction.getTransactionID()

            << "\n  Source Wallet: "
            << transaction.getSourceWalletID()

            << "\n  Destination Wallet: "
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

    void showTransactions() {

        showHeader("TRANSACTION RECORDS");

        TransactionDisplayContext context;

        const auto& history =
            transactionService.getHistory();

        history.forEachForward(
            displayTransactionCallback,
            &context
        );

        if (context.displayedCount == 0) {

            std::cout
                << "\n  No transactions found.\n";
        }

        std::cout
            << "\n  Total Transactions: "
            << context.displayedCount
            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Fraud Alerts
    // =========================================

    struct AlertDisplayContext {
        int displayedCount = 0;
    };

    static void displayAlertCallback(
        const FraudAlert& alert,
        void* context
    ) {

        auto* data =
            static_cast<AlertDisplayContext*>(context);

        ++data->displayedCount;

        std::cout
            << "\n  Transaction ID: "
            << alert.getTransactionID()

            << "\n  Risk Score: "
            << alert.getRiskScore()
            << " / 100"

            << "\n  Risk Level: "
            << ConsoleUI::alertLevelName(alert.getLevel())

            << "\n  Reason: "
            << alert.getReason()

            << "\n  --------------------------------------------\n";
    }

    void showFraudAlerts() {

        showHeader("FRAUD ALERTS");

        if (!fraudDetectionService.hasAlerts()) {

            std::cout
                << "\n  No fraud alerts found.\n";

            ConsoleUI::pause();
            return;
        }

        AlertDisplayContext context;

        fraudDetectionService.forEachAlert(
            displayAlertCallback,
            &context
        );

        std::cout
            << "\n  Total Alerts: "
            << context.displayedCount
            << "\n";

        ConsoleUI::pause();
    }

    // =========================================
    // Risk Monitoring
    // =========================================

    struct RiskSummaryContext {

        int lowCount = 0;
        int mediumCount = 0;
        int highCount = 0;
    };

    static void countRiskLevels(
        const FraudAlert& alert,
        void* context
    ) {

        auto* data =
            static_cast<RiskSummaryContext*>(context);

        switch (alert.getLevel()) {

            case AlertLevel::LOW:
                ++data->lowCount;
                break;

            case AlertLevel::MEDIUM:
                ++data->mediumCount;
                break;

            case AlertLevel::HIGH:
                ++data->highCount;
                break;
        }
    }

    void showRiskMonitoring() {

        showHeader("RISK MONITORING");

        std::cout
            << "\n  Total Active Alerts: "
            << fraudDetectionService.getAlertCount()
            << "\n";

        if (!fraudDetectionService.hasAlerts()) {

            std::cout
                << "\n  There are currently no fraud alerts.\n";

            ConsoleUI::pause();
            return;
        }

        RiskSummaryContext summary;

        fraudDetectionService.forEachAlert(
            countRiskLevels,
            &summary
        );

        std::cout
            << "\n  RISK SUMMARY\n"
            << "\n  Low Risk: "
            << summary.lowCount

            << "\n  Medium Risk: "
            << summary.mediumCount

            << "\n  High Risk: "
            << summary.highCount
            << "\n";

        const FraudAlert* highestRisk =
            fraudDetectionService.getHighestRiskAlert();

        if (highestRisk != nullptr) {

            std::cout
                << "\n  HIGHEST RISK ALERT\n"

                << "\n  Transaction ID: "
                << highestRisk->getTransactionID()

                << "\n  Risk Score: "
                << highestRisk->getRiskScore()
                << " / 100"

                << "\n  Risk Level: "
                << ConsoleUI::alertLevelName(
                    highestRisk->getLevel()
                )

                << "\n  Reason: "
                << highestRisk->getReason()
                << "\n";
        }

        ConsoleUI::pause();
    }

    // =========================================
    // Manage Wallet Status
    // =========================================

    void manageWalletStatus() {

        showHeader("MANAGE WALLET STATUS");

        int walletId = 0;

        if (!readPositiveInt("Wallet ID: ", walletId)) {

            ConsoleUI::pause();
            return;
        }

        Wallet* wallet =
            walletService.findWalletById(walletId);

        if (wallet == nullptr) {

            ConsoleUI::printActionResult(
                false,
                "Wallet not found."
            );

            ConsoleUI::pause();
            return;
        }

        std::cout
            << "\n  Wallet ID: "
            << wallet->getWalletID()

            << "\n  Owner ID: "
            << wallet->getOwnerUserID()

            << "\n  Current Balance: "
            << ConsoleUI::formatMoney(wallet->getBalance())

            << "\n  Current Status: "
            << ConsoleUI::walletStatusName(wallet->getStatus())

            << "\n";

        std::cout
            << "\n  1. Activate Wallet\n"
            << "  2. Freeze Wallet\n"
            << "  3. Close Wallet\n"
            << "  0. Cancel\n";

        const int choice = readChoice();

        WalletStatus newStatus;

        switch (choice) {

            case 1:
                newStatus = WalletStatus::ACTIVE;
                break;

            case 2:
                newStatus = WalletStatus::FROZEN;
                break;

            case 3:
                newStatus = WalletStatus::CLOSED;
                break;

            case 0:
                return;

            default:

                std::cout
                    << "\n  Invalid option.\n";

                ConsoleUI::pause();
                return;
        }

        if (!confirmAction("\n  Confirm status change?")) {

            std::cout
                << "\n  Operation cancelled.\n";

            ConsoleUI::pause();
            return;
        }

        wallet->setStatus(newStatus);

        saveData();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("WALLET STATUS");

        std::cout
            << "\n  Wallet ID: "
            << walletId

            << "\n  New Status: "
            << ConsoleUI::walletStatusName(newStatus)
            << "\n";

        ConsoleUI::pause();
    }

public:

    // =========================================
    // Constructor
    // =========================================

    AdminMenu(
        AuthenticationService& auth,
        UserRepository& users,
        WalletService& wallets,
        TransactionService& transactions,
        FraudDetectionService& fraud,
        DataManager& data
    )

        : authenticationService(auth),
          userRepository(users),
          walletService(wallets),
          transactionService(transactions),
          fraudDetectionService(fraud),
          dataManager(data),
          running(false) {
    }

    // =========================================
    // Handle Menu Choice
    // =========================================

    void handleChoice(int choice) {

        switch (choice) {

            case 1:

                showCustomers();
                break;

            case 2:

                showAllWallets();
                break;

            case 3:

                showTransactions();
                break;

            case 4:

                showFraudAlerts();
                break;

            case 5:

                showRiskMonitoring();
                break;

            case 6:

                manageWalletStatus();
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
    // Show Admin Menu
    // =========================================

    void show() {

        if (!authenticationService.hasRole(UserRole::ADMIN)) {

            ConsoleUI::clearScreen();

            ConsoleUI::printHeader("ACCESS DENIED");

            std::cout
                << "\n  Administrator access is required.\n";

            ConsoleUI::pause();
            return;
        }

        running = true;

        while (running) {

            showDashboard();

            const int choice = readChoice();

            handleChoice(choice);
        }

        ConsoleUI::clearScreen();
    }
};
