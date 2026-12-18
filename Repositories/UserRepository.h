
#pragma once

#include <string>

#include "../Models/User.h"
#include "../DataStructures/AVLTree.h"

class UserRepository {
private:
    AVLTree<int, User> usersById;

    struct EmailMatchContext {
        const std::string* targetEmail;
        bool exists;
    };

    struct EmailSearchContext {
        const std::string* email;
        User* found;
    };

    struct TraversalContext {
        void (*callback)(int, User&, void*);
        void* context;
    };

    static void inspectUserEmail(
        const int& key,
        User& user,
        void* rawContext
    ) {
        (void)key;

        auto* context =
            static_cast<EmailMatchContext*>(rawContext);

        if (context == nullptr || context->exists) {
            return;
        }

        if (user.getEmail() == *context->targetEmail) {
            context->exists = true;
        }
    }

    static void searchUserEmail(
        const int& key,
        User& user,
        void* rawContext
    ) {
        (void)key;

        auto* context =
            static_cast<EmailSearchContext*>(rawContext);

        if (context != nullptr &&
            context->found == nullptr &&
            user.getEmail() == *context->email) {

            context->found = &user;
        }
    }

    static void forwardUser(
        const int& userId,
        User& user,
        void* rawContext
    ) {
        auto* context =
            static_cast<TraversalContext*>(rawContext);

        if (context != nullptr &&
            context->callback != nullptr) {

            context->callback(
                userId,
                user,
                context->context
            );
        }
    }

    bool hasDuplicateEmail(const std::string& email) const {
        EmailMatchContext context{ &email, false };

        // AVLTree currently exposes only a mutable traversal.
        const_cast<AVLTree<int, User>&>(usersById)
            .inOrderTraversal(
                &UserRepository::inspectUserEmail,
                &context
            );

        return context.exists;
    }

public:
    bool addUser(const User& user) {
        const int userId = user.getUserID();

        if (usersById.contains(userId)) {
            return false;
        }

        if (hasDuplicateEmail(user.getEmail())) {
            return false;
        }

        return usersById.insert(userId, user);
    }

    User* findById(int userId) {
        return usersById.search(userId);
    }

    User* findByEmail(const std::string& email) {
        EmailSearchContext context{ &email, nullptr };

        usersById.inOrderTraversal(
            &UserRepository::searchUserEmail,
            &context
        );

        return context.found;
    }

    bool isEmailTaken(const std::string& email) const {
        return hasDuplicateEmail(email);
    }

    bool updateUser(const User& user) {
        const int userId = user.getUserID();

        User* existingUser = findById(userId);

        if (existingUser == nullptr) {
            return false;
        }

        User* emailOwner = findByEmail(user.getEmail());

        if (emailOwner != nullptr &&
            emailOwner->getUserID() != userId) {

            return false;
        }

        *existingUser = user;
        return true;
    }

    bool removeUser(int userId) {
        return usersById.remove(userId);
    }

    int size() const {
        return usersById.size();
    }

    bool empty() const {
        return usersById.empty();
    }

    // Required by DataManager before loading saved users.
    void clear() {
        usersById.clear();
    }

    // Used by AuthenticationService and DataManager.
    void forEachUser(
        void (*callback)(int userId, User& user, void* context),
        void* context
    ) {
        if (callback == nullptr) {
            return;
        }

        TraversalContext traversal{
            callback,
            context
        };

        usersById.inOrderTraversal(
            &UserRepository::forwardUser,
            &traversal
        );
    }
};
