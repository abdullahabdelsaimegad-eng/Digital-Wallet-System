
#pragma once

#include <string>
#include <ctime>
#include <limits>

#include "JsonFileStorage.h"

#include "../Models/User.h"
#include "../Models/Wallet.h"
#include "../Models/Transaction.h"
#include "../Models/FraudAlert.h"
#include "../Models/Enums.h"

#include "../Repositories/UserRepository.h"

#include "../Services/WalletService.h"
#include "../Services/TransactionService.h"
#include "../Services/FraudDetectionService.h"

class DataManager {
private:
    using Json = nlohmann::json;

    static constexpr const char* USERS_PATH =
        "data/users.json";

    static constexpr const char* WALLETS_PATH =
        "data/wallets.json";

    static constexpr const char* TRANSACTIONS_PATH =
        "data/transactions.json";

    static constexpr const char* ALERTS_PATH =
        "data/fraud_alerts.json";

    JsonFileStorage& storage;
    UserRepository& userRepository;
    WalletService& walletService;
    TransactionService& transactionService;
    FraudDetectionService& fraudService;

    // ------------------------------------------------
    // Enum conversion
    // ------------------------------------------------

    static std::string roleToString(UserRole role) {
        switch (role) {
        case UserRole::CUSTOMER:
            return "CUSTOMER";

        case UserRole::ADMIN:
            return "ADMIN";
        }

        throw std::invalid_argument("Invalid UserRole");
    }

    static UserRole roleFromString(const std::string& value) {
        if (value == "CUSTOMER") {
            return UserRole::CUSTOMER;
        }

        if (value == "ADMIN") {
            return UserRole::ADMIN;
        }

        throw std::invalid_argument("Unknown UserRole");
    }

    static std::string walletStatusToString(
        WalletStatus status
    ) {
        switch (status) {
        case WalletStatus::ACTIVE:
            return "ACTIVE";

        case WalletStatus::FROZEN:
            return "FROZEN";

        case WalletStatus::CLOSED:
            return "CLOSED";
        }

        throw std::invalid_argument("Invalid WalletStatus");
    }

    static WalletStatus walletStatusFromString(
        const std::string& value
    ) {
        if (value == "ACTIVE") {
            return WalletStatus::ACTIVE;
        }

        if (value == "FROZEN") {
            return WalletStatus::FROZEN;
        }

        if (value == "CLOSED") {
            return WalletStatus::CLOSED;
        }

        throw std::invalid_argument("Unknown WalletStatus");
    }

    static std::string transactionTypeToString(
        TransactionType type
    ) {
        switch (type) {
        case TransactionType::DEPOSIT:
            return "DEPOSIT";

        case TransactionType::WITHDRAWAL:
            return "WITHDRAWAL";

        case TransactionType::TRANSFER:
            return "TRANSFER";

        case TransactionType::PAYMENT:
            return "PAYMENT";
        }

        throw std::invalid_argument("Invalid TransactionType");
    }

    static TransactionType transactionTypeFromString(
        const std::string& value
    ) {
        if (value == "DEPOSIT") {
            return TransactionType::DEPOSIT;
        }

        if (value == "WITHDRAWAL") {
            return TransactionType::WITHDRAWAL;
        }

        if (value == "TRANSFER") {
            return TransactionType::TRANSFER;
        }

        if (value == "PAYMENT") {
            return TransactionType::PAYMENT;
        }

        throw std::invalid_argument("Unknown TransactionType");
    }

    static std::string transactionStatusToString(
        TransactionStatus status
    ) {
        switch (status) {
        case TransactionStatus::COMPLETED:
            return "COMPLETED";

        case TransactionStatus::REVIEW:
            return "REVIEW";

        case TransactionStatus::HELD:
            return "HELD";

        case TransactionStatus::FAILED:
            return "FAILED";
        }

        throw std::invalid_argument("Invalid TransactionStatus");
    }

    static TransactionStatus transactionStatusFromString(
        const std::string& value
    ) {
        if (value == "COMPLETED") {
            return TransactionStatus::COMPLETED;
        }

        if (value == "REVIEW") {
            return TransactionStatus::REVIEW;
        }

        if (value == "HELD") {
            return TransactionStatus::HELD;
        }

        if (value == "FAILED") {
            return TransactionStatus::FAILED;
        }

        throw std::invalid_argument("Unknown TransactionStatus");
    }

    static std::string alertLevelToString(AlertLevel level) {
        switch (level) {
        case AlertLevel::LOW:
            return "LOW";

        case AlertLevel::MEDIUM:
            return "MEDIUM";

        case AlertLevel::HIGH:
            return "HIGH";
        }

        throw std::invalid_argument("Invalid AlertLevel");
    }

    static AlertLevel alertLevelFromString(
        const std::string& value
    ) {
        if (value == "LOW") {
            return AlertLevel::LOW;
        }

        if (value == "MEDIUM") {
            return AlertLevel::MEDIUM;
        }

        if (value == "HIGH") {
            return AlertLevel::HIGH;
        }

        throw std::invalid_argument("Unknown AlertLevel");
    }

    // ------------------------------------------------
    // JSON helper functions
    // ------------------------------------------------

    static bool isInteger(const Json& value) {
        return value.is_number_integer() ||
               value.is_number_unsigned();
    }

    // A missing file is an empty collection.
    bool readArray(
        const std::string& path,
        Json& output
    ) const {
        if (!storage.fileExists(path)) {
            output = Json::array();
            return true;
        }

        if (!storage.readJson(path, output)) {
            return false;
        }

        return output.is_array();
    }

    static bool hasDuplicateId(
        const Json& items,
        const char* field
    ) {
        for (std::size_t i = 0; i < items.size(); ++i) {
            for (std::size_t j = i + 1; j < items.size(); ++j) {
                if (items[i].at(field) == items[j].at(field)) {
                    return true;
                }
            }
        }

        return false;
    }

    static bool containsId(
        const Json& items,
        const char* field,
        int id
    ) {
        for (const auto& item : items) {
            if (item.at(field).get<int>() == id) {
                return true;
            }
        }

        return false;
    }

    // ------------------------------------------------
    // Data validation
    // ------------------------------------------------

    static bool validUser(const Json& item) {
        try {
            if (!item.is_object() ||
                !isInteger(item.at("userID")) ||
                !item.at("name").is_string() ||
                !item.at("email").is_string() ||
                !item.at("passwordHash").is_string() ||
                !item.at("role").is_string() ||
                !item.at("active").is_boolean()) {

                return false;
            }

            int id = item.at("userID").get<int>();

            if (id <= 0 ||
                item.at("name").get<std::string>().empty() ||
                item.at("email").get<std::string>().empty()) {

                return false;
            }

            (void)roleFromString(
                item.at("role").get<std::string>()
            );

            return true;
        }
        catch (...) {
            return false;
        }
    }

    static bool validWallet(const Json& item) {
        try {
            if (!item.is_object() ||
                !isInteger(item.at("walletID")) ||
                !isInteger(item.at("ownerUserID")) ||
                !isInteger(item.at("balance")) ||
                !item.at("status").is_string()) {

                return false;
            }

            int id = item.at("walletID").get<int>();
            int ownerId = item.at("ownerUserID").get<int>();

            long long balance =
                item.at("balance").get<long long>();

            if (id <= 0 || ownerId <= 0 || balance < 0) {
                return false;
            }

            (void)walletStatusFromString(
                item.at("status").get<std::string>()
            );

            return true;
        }
        catch (...) {
            return false;
        }
    }

    static bool validTransaction(const Json& item) {
        try {
            if (!item.is_object() ||
                !isInteger(item.at("transactionID")) ||
                !isInteger(item.at("sourceWalletID")) ||
                !isInteger(item.at("destinationWalletID")) ||
                !isInteger(item.at("amount")) ||
                !isInteger(item.at("timestamp")) ||
                !item.at("type").is_string() ||
                !item.at("status").is_string()) {

                return false;
            }

            int id = item.at("transactionID").get<int>();
            int sourceId = item.at("sourceWalletID").get<int>();
            int destinationId =
                item.at("destinationWalletID").get<int>();

            long long amount =
                item.at("amount").get<long long>();

            if (id <= 0 || sourceId <= 0 ||
                destinationId <= 0 || amount <= 0) {

                return false;
            }

            (void)transactionTypeFromString(
                item.at("type").get<std::string>()
            );

            (void)transactionStatusFromString(
                item.at("status").get<std::string>()
            );

            return true;
        }
        catch (...) {
            return false;
        }
    }

    static bool validAlert(const Json& item) {
        try {
            if (!item.is_object() ||
                !isInteger(item.at("transactionID")) ||
                !isInteger(item.at("riskScore")) ||
                !item.at("level").is_string() ||
                !item.at("reason").is_string()) {

                return false;
            }

            int transactionId =
                item.at("transactionID").get<int>();

            int score =
                item.at("riskScore").get<int>();

            AlertLevel level = alertLevelFromString(
                item.at("level").get<std::string>()
            );

            if (transactionId <= 0 ||
                score < 30 ||
                score > 100) {

                return false;
            }

            if (score >= 60) {
                return level == AlertLevel::HIGH;
            }

            return level == AlertLevel::MEDIUM;
        }
        catch (...) {
            return false;
        }
    }

    // ------------------------------------------------
    // Export callbacks
    // ------------------------------------------------

    static void collectUser(
        int userId,
        User& user,
        void* context
    ) {
        (void)userId;

        auto* output = static_cast<Json*>(context);

        output->push_back({
            {"userID", user.getUserID()},
            {"name", user.getName()},
            {"email", user.getEmail()},
            {"passwordHash", user.getPasswordHash()},
            {"role", roleToString(user.getRole())},
            {"active", user.isActive()}
        });
    }

    static void collectWallet(
        const Wallet& wallet,
        void* context
    ) {
        auto* output = static_cast<Json*>(context);

        output->push_back({
            {"walletID", wallet.getWalletID()},
            {"ownerUserID", wallet.getOwnerUserID()},
            {"balance", wallet.getBalance()},
            {"status", walletStatusToString(wallet.getStatus())}
        });
    }

    static void collectTransaction(
        const Transaction& transaction,
        void* context
    ) {
        auto* output = static_cast<Json*>(context);

        output->push_back({
            {"transactionID", transaction.getTransactionID()},
            {"sourceWalletID", transaction.getSourceWalletID()},
            {"destinationWalletID",
                transaction.getDestinationWalletID()},
            {"amount", transaction.getAmount()},
            {"timestamp",
                static_cast<long long>(transaction.getTimestamp())},
            {"type", transactionTypeToString(transaction.getType())},
            {"status",
                transactionStatusToString(transaction.getStatus())}
        });
    }

    static void collectAlert(
        const FraudAlert& alert,
        void* context
    ) {
        auto* output = static_cast<Json*>(context);

        output->push_back({
            {"transactionID", alert.getTransactionID()},
            {"riskScore", alert.getRiskScore()},
            {"level", alertLevelToString(alert.getLevel())},
            {"reason", alert.getReason()}
        });
    }

    // ------------------------------------------------
    // Save helpers
    // ------------------------------------------------

    bool saveUsers() const {
        Json users = Json::array();

        userRepository.forEachUser(
            &DataManager::collectUser,
            &users
        );

        return storage.writeJson(USERS_PATH, users);
    }

    bool saveWallets() const {
        Json wallets = Json::array();

        walletService.forEachWallet(
            &DataManager::collectWallet,
            &wallets
        );

        return storage.writeJson(WALLETS_PATH, wallets);
    }

    bool saveTransactions() const {
        Json transactions = Json::array();

        transactionService.getHistory().forEachForward(
            &DataManager::collectTransaction,
            &transactions
        );

        return storage.writeJson(
            TRANSACTIONS_PATH,
            transactions
        );
    }

    bool saveAlerts() const {
        Json alerts = Json::array();

        fraudService.forEachAlert(
            &DataManager::collectAlert,
            &alerts
        );

        return storage.writeJson(ALERTS_PATH, alerts);
    }

    // ------------------------------------------------
    // Load helpers
    // ------------------------------------------------

    bool loadUsers(const Json& users) {
        for (const auto& item : users) {
            User user(
                item.at("userID").get<int>(),
                item.at("name").get<std::string>(),
                item.at("email").get<std::string>(),
                item.at("passwordHash").get<std::string>(),
                roleFromString(item.at("role").get<std::string>()),
                item.at("active").get<bool>()
            );

            if (!userRepository.addUser(user)) {
                return false;
            }
        }

        return true;
    }

    bool loadWallets(const Json& wallets) {
        for (const auto& item : wallets) {
            Wallet wallet(
                item.at("walletID").get<int>(),
                item.at("ownerUserID").get<int>(),
                item.at("balance").get<long long>(),
                walletStatusFromString(
                    item.at("status").get<std::string>()
                )
            );

            walletService.loadWallet(wallet);
        }

        return true;
    }

    bool loadTransactions(const Json& transactions) {
        for (const auto& item : transactions) {
            Transaction transaction(
                item.at("transactionID").get<int>(),
                item.at("sourceWalletID").get<int>(),
                item.at("destinationWalletID").get<int>(),
                item.at("amount").get<long long>(),
                static_cast<std::time_t>(
                    item.at("timestamp").get<long long>()
                ),
                transactionTypeFromString(
                    item.at("type").get<std::string>()
                ),
                transactionStatusFromString(
                    item.at("status").get<std::string>()
                )
            );

            if (!transactionService.loadTransaction(transaction)) {
                return false;
            }
        }

        return true;
    }

    bool loadAlerts(const Json& alerts) {
        for (const auto& item : alerts) {
            FraudAlert alert(
                item.at("transactionID").get<int>(),
                item.at("riskScore").get<int>(),
                alertLevelFromString(
                    item.at("level").get<std::string>()
                ),
                item.at("reason").get<std::string>()
            );

            if (!fraudService.addAlert(alert)) {
                return false;
            }
        }

        return true;
    }

public:

    // ------------------------------------------------
    // Constructor
    // ------------------------------------------------

    DataManager(
        JsonFileStorage& storageRef,
        UserRepository& userRepositoryRef,
        WalletService& walletServiceRef,
        TransactionService& transactionServiceRef,
        FraudDetectionService& fraudServiceRef
    )
        : storage(storageRef),
          userRepository(userRepositoryRef),
          walletService(walletServiceRef),
          transactionService(transactionServiceRef),
          fraudService(fraudServiceRef) {
    }

    // ------------------------------------------------
    // Save all application data
    // ------------------------------------------------

    bool saveAll() const {
        try {
            // Save users first.
            if (!saveUsers()) {
                return false;
            }

            // Save wallets.
            if (!saveWallets()) {
                return false;
            }

            // Save transaction history.
            if (!saveTransactions()) {
                return false;
            }

            // Save pending fraud alerts.
            if (!saveAlerts()) {
                return false;
            }

            return true;
        }
        catch (...) {
            return false;
        }
    }

    // ------------------------------------------------
    // Load all application data
    // ------------------------------------------------

    bool loadAll() {
        try {
            Json users = Json::array();
            Json wallets = Json::array();
            Json transactions = Json::array();
            Json alerts = Json::array();

            // Read all JSON files before changing application state.
            if (!readArray(USERS_PATH, users) ||
                !readArray(WALLETS_PATH, wallets) ||
                !readArray(TRANSACTIONS_PATH, transactions) ||
                !readArray(ALERTS_PATH, alerts)) {

                return false;
            }

            // Validate all records.
            for (const auto& item : users) {
                if (!validUser(item)) {
                    return false;
                }
            }

            for (const auto& item : wallets) {
                if (!validWallet(item)) {
                    return false;
                }
            }

            for (const auto& item : transactions) {
                if (!validTransaction(item)) {
                    return false;
                }
            }

            for (const auto& item : alerts) {
                if (!validAlert(item)) {
                    return false;
                }
            }

            // Reject duplicate records.
            if (hasDuplicateId(users, "userID") ||
                hasDuplicateId(wallets, "walletID") ||
                hasDuplicateId(transactions, "transactionID") ||
                hasDuplicateId(alerts, "transactionID")) {

                return false;
            }

            // Every wallet must belong to an existing user.
            for (const auto& item : wallets) {
                int ownerId = item.at("ownerUserID").get<int>();

                if (!containsId(users, "userID", ownerId)) {
                    return false;
                }
            }

            // Every transfer must refer to existing wallets.
            for (const auto& item : transactions) {
                if (item.at("type").get<std::string>() ==
                    "TRANSFER") {

                    int sourceId =
                        item.at("sourceWalletID").get<int>();

                    int destinationId =
                        item.at("destinationWalletID").get<int>();

                    if (sourceId == destinationId ||
                        !containsId(wallets, "walletID", sourceId) ||
                        !containsId(wallets, "walletID", destinationId)) {

                        return false;
                    }
                }
            }

            // Clear old data.
            userRepository.clear();
            walletService.clear();
            fraudService.clearAlerts();

            // Load users.
            if (!loadUsers(users)) {
                return false;
            }

            // Load wallets.
            if (!loadWallets(wallets)) {
                return false;
            }

            // Clear history and rebuild graph vertices from wallets.
            transactionService.resetForLoading();

            // Load transactions and rebuild successful transfer edges.
            if (!loadTransactions(transactions)) {
                return false;
            }

            // Restore pending fraud alerts.
            if (!loadAlerts(alerts)) {
                return false;
            }

            return true;
        }
        catch (...) {
            return false;
        }
    }
};
