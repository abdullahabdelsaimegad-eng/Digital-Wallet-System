#pragma once

#include <iostream>
#include <string>

#include "../Models/Transaction.h"
#include "../Models/Enums.h"

#include "../Repositories/UserRepository.h"

#include "../DataStructures/DoublyLinkedList.h"
#include "../DataStructures/WalletGraph.h"

#include "../Services/AuthenticationService.h"
#include "../Services/WalletService.h"
#include "../Services/TransactionService.h"
#include "../Services/FraudDetectionService.h"
#include "../Services/PaymentService.h"

#include "../Payments/WalletPayment.h"
#include "../Payments/CardPayment.h"
#include "../Payments/BankTransferPayment.h"

#include "../Storage/JsonFileStorage.h"
#include "../Storage/DataManager.h"

#include "ConsoleUIHelpers.h"
#include "UserMenu.h"
#include "AdminMenu.h"

class ConsoleApp {

private:

    // =========================================
    // Repositories
    // =========================================

    UserRepository userRepository;

    // =========================================
    // Data Structures
    // =========================================

    DoublyLinkedList<Transaction> transactionHistory;

    WalletGraph walletGraph;

    // =========================================
    // Core Services
    // =========================================

    WalletService walletService;

    FraudDetectionService fraudDetectionService;

    TransactionService transactionService;

    AuthenticationService authenticationService;

    PaymentService paymentService;

    // =========================================
    // Payment Strategies
    // =========================================

    WalletPayment walletPayment;

    CardPayment cardPayment;

    BankTransferPayment bankTransferPayment;

    // =========================================
    // Persistence
    // =========================================

    JsonFileStorage jsonFileStorage;

    DataManager dataManager;

    // =========================================
    // User Interfaces
    // =========================================

    UserMenu userMenu;

    AdminMenu adminMenu;

    bool initialized;

private:

    // =========================================
    // Read Menu Choice
    // =========================================

    int readChoice() {

        std::string input;

        std::cout << "\nSelect an option: ";

        std::getline(std::cin, input);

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
    // Main Screen
    // =========================================

    void showMainScreen() {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("WELCOME");

        std::cout << "\n";

        std::cout << "  1. Sign In\n";
        std::cout << "  2. Create Account\n";
        std::cout << "  0. Exit\n";

        ConsoleUI::printFooter();
    }

    // =========================================
    // Sign In
    // =========================================

    void signIn() {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("SIGN IN");

        std::string email =
            ConsoleUI::readLine("\nEmail: ");

        std::string password =
            ConsoleUI::readLine("Password: ");

        if (email.empty() || password.empty()) {

            ConsoleUI::printActionResult(
                false,
                "Email and password are required."
            );

            ConsoleUI::pause();

            return;
        }

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return authenticationService.signIn(
                        email,
                        password
                    );
                },
                message
            );

        if (!success) {

            ConsoleUI::clearScreen();

            ConsoleUI::printHeader("SIGN IN");

            ConsoleUI::printActionResult(
                false,
                message
            );

            ConsoleUI::pause();

            return;
        }

        ConsoleUI::clearScreen();

        if (authenticationService.hasRole(UserRole::ADMIN)) {

            adminMenu.show();

        } else {

            userMenu.show();

        }

        authenticationService.signOut();
    }

    // =========================================
    // Create Account
    // =========================================

    void createAccount() {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("CREATE ACCOUNT");

        std::string name =
            ConsoleUI::readLine("\nFull Name: ");

        std::string email =
            ConsoleUI::readLine("Email: ");

        std::string password =
            ConsoleUI::readLine("Password: ");

        std::string confirmPassword =
            ConsoleUI::readLine("Confirm Password: ");

        if (
            name.empty() ||
            email.empty() ||
            password.empty() ||
            confirmPassword.empty()
        ) {

            ConsoleUI::printActionResult(
                false,
                "All fields are required."
            );

            ConsoleUI::pause();

            return;
        }

        if (password != confirmPassword) {

            ConsoleUI::printActionResult(
                false,
                "Passwords do not match."
            );

            ConsoleUI::pause();

            return;
        }

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return authenticationService.signUp(
                        name,
                        email,
                        password
                    );
                },
                message
            );

        if (success) {

            const bool saved = dataManager.saveAll();

            if (!saved) {

                message =
                    "Account created, but saving data failed. "
                    "Please check the storage files.";

                ConsoleUI::printActionResult(
                    false,
                    message
                );

                ConsoleUI::pause();

                return;
            }
        }

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("CREATE ACCOUNT");

        ConsoleUI::printActionResult(
            success,
            message
        );

        ConsoleUI::pause();
    }

public:

    // =========================================
    // Constructor
    // =========================================

    ConsoleApp()

        : walletService(),

          fraudDetectionService(),

          transactionService(
              walletService,
              fraudDetectionService,
              transactionHistory,
              walletGraph
          ),

          authenticationService(
              userRepository
          ),

          paymentService(),

          walletPayment(
              transactionService
          ),

          cardPayment(
              transactionService
          ),

          bankTransferPayment(
              transactionService
          ),

          dataManager(
              jsonFileStorage,
              userRepository,
              walletService,
              transactionService,
              fraudDetectionService
          ),

          userMenu(
              authenticationService,
              walletService,
              transactionService,
              paymentService,
              walletPayment,
              cardPayment,
              bankTransferPayment,
              dataManager
          ),

          adminMenu(
              authenticationService,
              userRepository,
              walletService,
              transactionService,
              fraudDetectionService,
              dataManager
          ),

          initialized(false) {
    }

    // =========================================
    // Initialize Application
    // =========================================

    bool initialize() {

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("DIGITAL WALLET");

        std::cout << "\nLoading application data...\n";

        std::string message;

        const bool success =
            ConsoleUI::runServiceAction(
                [&]() {
                    return dataManager.loadAll();
                },
                message
            );

        if (!success) {

            std::cout << "\nUnable to load application data.\n";
            std::cout << message << '\n';

            ConsoleUI::pause();

            return false;
        }

        initialized = true;

        return true;
    }

    // =========================================
    // Main Application Loop
    // =========================================

    void run() {

        if (!initialize())
            return;

        bool running = true;

        while (running) {

            showMainScreen();

            const int choice = readChoice();

            switch (choice) {

                case 1:

                    signIn();

                    break;

                case 2:

                    createAccount();

                    break;

                case 0:

                    running = false;

                    break;

                default:

                    std::cout
                        << "\nInvalid option. Please try again.\n";

                    ConsoleUI::pause();

                    break;
            }
        }

        shutdown();
    }

    // =========================================
    // Shutdown Application
    // =========================================

    void shutdown() {

        if (!initialized)
            return;

        authenticationService.signOut();

        ConsoleUI::clearScreen();

        ConsoleUI::printHeader("DIGITAL WALLET");

        std::cout << "\nSaving application data...\n";

        if (dataManager.saveAll()) {

            std::cout << "\nYour data has been saved successfully.\n";

        } else {

            std::cout
                << "\nWarning: Unable to save all application data.\n";
        }

        std::cout << "\nGoodbye.\n";

        initialized = false;
    }
};