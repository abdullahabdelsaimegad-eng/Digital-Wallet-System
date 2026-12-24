#pragma once

#include <string>

#include "Enums.h"

class User {
private:
    int userID;
    std::string name;
    std::string email;
    std::string passwordHash;
    UserRole role;
    bool active;

public:
    User(int id,
         const std::string& userName,
         const std::string& userEmail,
         const std::string& hash,
         UserRole userRole,
         bool isActive)
        : userID(id),
          name(userName),
          email(userEmail),
          passwordHash(hash),
          role(userRole),
          active(isActive) {}

    int getUserID() const {
        return userID;
    }

    std::string getName() const {
        return name;
    }

    std::string getEmail() const {
        return email;
    }

    std::string getPasswordHash() const {
        return passwordHash;
    }

    UserRole getRole() const {
        return role;
    }

    bool isActive() const {
        return active;
    }

    void setName(const std::string& newName) {
        name = newName;
    }

    void setEmail(const std::string& newEmail) {
        email = newEmail;
    }

    void setPasswordHash(const std::string& newHash) {
        passwordHash = newHash;
    }

    void setActive(bool status) {
        active = status;
    }

    void setRole(UserRole newRole) {
        role = newRole;
    }
};