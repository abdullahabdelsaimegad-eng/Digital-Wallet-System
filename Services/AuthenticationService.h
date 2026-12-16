#pragma once

#include <functional>
#include <string>
#include "../Repositories/UserRepository.h"
#include "../Models/User.h"
#include "../Models/Enums.h"

class AuthenticationService {
private:
	UserRepository& userRepository;
	User* currentUser;

	static std::string hashPassword(const std::string& plainPassword) {
		std::hash<std::string> hasher;
		return std::to_string(hasher(plainPassword));
	}

public:
	explicit AuthenticationService(UserRepository& repo)
		: userRepository(repo), currentUser(nullptr) {}

	bool signUp(const std::string& name, const std::string& email, const std::string& password) {
		if (name.empty() || email.empty() || password.empty()) {
			return false;
		}

		if (userRepository.findByEmail(email) != nullptr) {
			return false;
		}

		std::string hashed = hashPassword(password);
		User newUser(0, name, email, hashed, UserRole::CUSTOMER, true);
		return userRepository.save(newUser);
	}

	bool signIn(const std::string& email, const std::string& password) {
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
