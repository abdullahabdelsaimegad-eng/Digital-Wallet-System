
#pragma once

#include <functional>
#include <string>
#include <limits>

#include "../Repositories/UserRepository.h"
#include "../Models/User.h"
#include "../Models/Enums.h"

class AuthenticationService {
private:
    UserRepository& userRepository;
    User* currentUser;

    struct UserIdContext {
        int maxId = 0;
    };

    // Find the largest existing user ID.
    static void inspectUserId(
        int userId,
        User& user,
        void* rawContext
    ) {
        (void)user;

        auto* context = static_cast<UserIdContext*>(rawContext);

        if (context != nullptr && userId > context->maxId) {
            context->maxId = userId;
        }
    }

    // Generate the next available user ID.
    int generateNextUserId() {
        UserIdContext context;

        userRepository.forEachUser(
            &AuthenticationService::inspectUserId,
            &context
        );

        if (context.maxId == std::numeric_limits<int>::max()) {
            return -1;
        }

        return context.maxId + 1;
    }

    // Demo-only password hashing.
    // Do not use std::hash for real password security.
    static std::string hashPassword(const std::string& plainPassword) {
        std::hash<std::string> hasher;

        return std::to_string(hasher(plainPassword));
    }

public:

    // Constructor
    explicit AuthenticationService(UserRepository& repo)
        : userRepository(repo),
          currentUser(nullptr) {
    }

    // Register a new customer.
    bool signUp(
        const std::string& name,
        const std::string& email,
        const std::string& password
    ) {
        if (name.empty() || email.empty() || password.empty()) {
            return false;
        }

        // Reject an already registered email.
        if (userRepository.isEmailTaken(email)) {
            return false;
        }

        // Generate a unique user ID.
        int newUserId = generateNextUserId();

        if (newUserId <= 0) {
            return false;
        }

        std::string hashedPassword = hashPassword(password);

        User newUser(
            newUserId,
            name,
            email,
            hashedPassword,
            UserRole::CUSTOMER,
            true
        );

        return userRepository.addUser(newUser);
    }

    // Authenticate an existing user.
    bool signIn(
        const std::string& email,
        const std::string& password
    ) {
        if (email.empty() || password.empty()) {
            return false;
        }

        User* user = userRepository.findByEmail(email);

        if (user == nullptr) {
            return false;
        }

        if (!user->isActive()) {
            return false;
        }

        if (user->getPasswordHash() != hashPassword(password)) {
            return false;
        }

        currentUser = user;

        return true;
    }

    // Sign out the current user.
    void signOut() {
        currentUser = nullptr;
    }

    // Get the currently authenticated user.
    User* getCurrentUser() const {
        return currentUser;
    }

    // Check the current user's role.
    bool hasRole(UserRole role) const {
        if (currentUser == nullptr) {
            return false;
        }

        return currentUser->getRole() == role;
    }
};
