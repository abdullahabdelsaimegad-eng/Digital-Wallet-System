#pragma once

#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <cstdlib>
#include <exception>

#include "../Models/Enums.h"

namespace ConsoleUI {

inline void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

inline void pause() {
    std::cout << "\nPress Enter to continue...";
    std::string line;
    std::getline(std::cin, line);
}

inline std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

inline bool parsePositiveInt(const std::string& text, int& value) {
    if (text.empty()) return false;

    long long parsed = 0;

    for (unsigned char ch : text) {
        if (!std::isdigit(ch)) return false;

        parsed = parsed * 10 + (ch - '0');

        if (parsed > std::numeric_limits<int>::max())
            return false;
    }

    if (parsed <= 0) return false;

    value = static_cast<int>(parsed);
    return true;
}

// Money is stored in minor units (piasters).
// The UI accepts ordinary EGP input such as 125 or 125.50.
inline bool parseMoney(const std::string& text, long long& minorUnits) {
    if (text.empty()) return false;

    bool decimalPointSeen = false;
    int decimalDigits = 0;
    bool hasDigit = false;

    long long whole = 0;
    int fraction = 0;

    for (unsigned char ch : text) {

        if (ch == '.' && !decimalPointSeen) {
            decimalPointSeen = true;
            continue;
        }

        if (!std::isdigit(ch)) return false;

        hasDigit = true;
        const int digit = ch - '0';

        if (!decimalPointSeen) {

            if (whole >
                (std::numeric_limits<long long>::max() / 100 - digit) / 10)
                return false;

            whole = whole * 10 + digit;

        } else {

            if (decimalDigits >= 2)
                return false;

            fraction = fraction * 10 + digit;
            ++decimalDigits;
        }
    }

    if (!hasDigit) return false;

    if (decimalDigits == 1)
        fraction *= 10;

    if (whole >
        (std::numeric_limits<long long>::max() - fraction) / 100)
        return false;

    minorUnits = whole * 100 + fraction;

    return minorUnits > 0;
}

inline std::string formatMoney(long long minorUnits) {

    const bool negative = minorUnits < 0;

    const unsigned long long absoluteValue = negative
        ? static_cast<unsigned long long>(-(minorUnits + 1)) + 1ULL
        : static_cast<unsigned long long>(minorUnits);

    std::ostringstream out;

    if (negative)
        out << '-';

    out << "EGP "
        << (absoluteValue / 100)
        << '.'
        << std::setw(2)
        << std::setfill('0')
        << (absoluteValue % 100);

    return out.str();
}

inline std::string formatTimestamp(std::time_t timestamp) {

    if (timestamp == 0)
        return "N/A";

    const std::tm* local = std::localtime(&timestamp);

    if (local == nullptr)
        return "N/A";

    std::ostringstream out;

    out << std::put_time(local, "%Y-%m-%d %H:%M:%S");

    return out.str();
}

inline void printHeader(
    const std::string& title,
    const std::string& rightLabel = ""
) {
    constexpr int width = 62;

    const std::string left = " DIGITAL WALLET";

    std::cout << '+' << std::string(width, '-') << "+\n";

    std::cout << '|'
              << std::left
              << std::setw(width)
              << (left + (rightLabel.empty()
                    ? ""
                    : "                         " + rightLabel))
              << "|\n";

    std::cout << '+' << std::string(width, '=') << "+\n";

    std::cout << "  " << title << "\n";

    std::cout << '+' << std::string(width, '-') << "+\n";
}

inline void printFooter() {
    std::cout << '+' << std::string(62, '-') << "+\n";
}

inline std::string roleName(UserRole role) {

    return role == UserRole::ADMIN
        ? "Administrator"
        : "Customer";
}

inline std::string walletStatusName(WalletStatus status) {

    switch (status) {

        case WalletStatus::ACTIVE:
            return "Active";

        case WalletStatus::FROZEN:
            return "Frozen";

        case WalletStatus::CLOSED:
            return "Closed";
    }

    return "Unknown";
}

inline std::string transactionTypeName(TransactionType type) {

    switch (type) {

        case TransactionType::DEPOSIT:
            return "Deposit";

        case TransactionType::WITHDRAWAL:
            return "Withdrawal";

        case TransactionType::TRANSFER:
            return "Transfer";

        case TransactionType::PAYMENT:
            return "Payment";
    }

    return "Unknown";
}

inline std::string transactionStatusName(TransactionStatus status) {

    switch (status) {

        case TransactionStatus::COMPLETED:
            return "Completed";

        case TransactionStatus::REVIEW:
            return "Under review";

        case TransactionStatus::HELD:
            return "Held";

        case TransactionStatus::FAILED:
            return "Failed";
    }

    return "Unknown";
}

inline std::string alertLevelName(AlertLevel level) {

    switch (level) {

        case AlertLevel::LOW:
            return "Low";

        case AlertLevel::MEDIUM:
            return "Medium";

        case AlertLevel::HIGH:
            return "High";
    }

    return "Unknown";
}

// Detect whether a service result has a .success member.
template <typename T, typename = void>
struct HasSuccessMember : std::false_type {};

template <typename T>
struct HasSuccessMember<
    T,
    std::void_t<decltype(std::declval<T>().success)>
> : std::true_type {};

// Detect whether a service result has a .message member.
template <typename T, typename = void>
struct HasMessageMember : std::false_type {};

template <typename T>
struct HasMessageMember<
    T,
    std::void_t<decltype(std::declval<T>().message)>
> : std::true_type {};

// Execute service operations with different return types:
// void, bool, or a result object containing .success and .message.
template <typename Callable>
inline bool runServiceAction(
    Callable&& callable,
    std::string& message
) {
    try {

        using ReturnType = decltype(callable());

        if constexpr (std::is_void_v<ReturnType>) {

            callable();

            message = "Operation completed.";
            return true;

        } else {

            auto result = callable();

            using ValueType = std::decay_t<ReturnType>;

            if constexpr (HasSuccessMember<ValueType>::value) {

                if constexpr (HasMessageMember<ValueType>::value)
                    message = result.message;
                else
                    message = result.success
                        ? "Operation completed."
                        : "Operation failed.";

                return static_cast<bool>(result.success);

            } else if constexpr (
                std::is_same_v<ValueType, bool>
            ) {

                message = result
                    ? "Operation completed."
                    : "Operation failed.";

                return result;

            } else if constexpr (
                std::is_convertible_v<ValueType, bool>
            ) {

                const bool success = static_cast<bool>(result);

                message = success
                    ? "Operation completed."
                    : "Operation failed.";

                return success;

            } else {

                message = "Operation completed.";
                return true;
            }
        }

    } catch (const std::exception& ex) {

        message = ex.what();
        return false;

    } catch (...) {

        message = "An unexpected error occurred.";
        return false;
    }
}

inline void printActionResult(
    bool success,
    const std::string& message
) {
    std::cout << '\n'
              << (success ? "[SUCCESS] " : "[ERROR] ")
              << message
              << '\n';
}

} // namespace ConsoleUI