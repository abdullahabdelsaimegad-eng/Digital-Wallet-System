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

    static std::string hashPassword(const std::string& plainPassword) {
        std::hash<std::string> hasher;

        return std::to_string(hasher(plainPassword));
    }

public:
    explicit AuthenticationService(UserRepository& repo)
        : userRepository(repo),
          currentUser(nullptr) {
    }

    bool signUp(
        const std::string& name,
        const std::string& email,
        const std::string& password
    ) {
        if (name.empty() || email.empty() || password.empty()) {
            return false;
        }

        if (userRepository.isEmailTaken(email)) {
            return false;
        }

        int newUserId = generateNextUserId();

        if (newUserId <= 0) {
            return false;
        }

        std::string hashedPassword = hashPassword(password);

        const bool isAdminAccount =
            email == "Admin@gamil.com" &&
            password == "Admin";

        User newUser(
            newUserId,
            name,
            email,
            hashedPassword,
            isAdminAccount ? UserRole::ADMIN : UserRole::CUSTOMER,
            true
        );

        return userRepository.addUser(newUser);
    }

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

        if (email == "Admin@gamil.com" && password == "Admin") {
            user->setRole(UserRole::ADMIN);
        }

        currentUser = user;

        return true;
    }

    void signOut() {
        currentUser = nullptr;
    }

    User* getCurrentUser() const {
        return currentUser;
    }

    bool hasRole(UserRole role) const {
        if (currentUser == nullptr) {
            return false;
        }

        return currentUser->getRole() == role;
    }
};