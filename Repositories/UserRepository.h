#pragma once

#include <string>
#include "../Models/User.h"
#include "../DataStructures/AVLTree.h"

class UserRepository {
private:
    AVLTree<int, User> usersById;

    struct EmailMatchContext {
        std::string targetEmail;
        bool exists = false;
    };

    static void inspectUserEmail(int key, User& user, void* rawContext) {
        (void)key;
        auto* ctx = static_cast<EmailMatchContext*>(rawContext);
        if (ctx == nullptr || ctx->exists) {
            return;
        }
        if (user.getEmail() == ctx->targetEmail) {
            ctx->exists = true;
        }
    }

    bool hasDuplicateEmail(const std::string& email) const {
        EmailMatchContext ctx{email, false};
        const_cast<AVLTree<int, User>&>(usersById).inOrderTraversal(&UserRepository::inspectUserEmail, &ctx);
        return ctx.exists;
    }

public:
    bool addUser(const User& user) {
        if (findById(user.getUserId()) != nullptr) {
            return false;
        }
        if (hasDuplicateEmail(user.getEmail())) {
            return false;
        }
        return usersById.insert(user.getId(), user);
    }

    User* findById(int userId) {
        return usersById.search(userId);
    }

    User* findByEmail(const std::string& email) {
        struct Search {
            const std::string* email;
            User* found;
        };
        Search search{&email, nullptr};
        usersById.inOrderTraversal(
            [](int key, User& user, void* raw) {
                (void)key;
                Search* s = static_cast<Search*>(raw);
                if (s->found == nullptr && user.getEmail() == *s->email) {
                    s->found = &user;
                }
            },
            &search);
        return search.found;
    }

    bool isEmailTaken(const std::string& email) const {
        return hasDuplicateEmail(email);
    }

    bool updateUser(const User& user) {
        const int userId = user.getUserId();
        if (findById(userId) == nullptr) {
            return false;
        }
        User* emailOwner = findByEmail(user.getEmail());
        if (emailOwner != nullptr && emailOwner->getUserId() != userId) {
            return false;
        }
        usersById.remove(userId);
        usersById.insert(userId, user);
        return true;
    }

    bool removeUser(int userId) {
        if (findById(userId) == nullptr) {
            return false;
        }
        usersById.remove(userId);
        return true;
    }

    int size() const {
        int count = 0;
        const_cast<AVLTree<int, User>&>(usersById).inOrderTraversal(
            [](int key, User& user, void* raw) {
                (void)key;
                (void)user;
                ++(*static_cast<int*>(raw));
            },
            &count);
        return count;
    }

    bool empty() const {
        return size() == 0;
    }

    void forEachUser(void (*callback)(int userId, User& user, void* context),
                     void* context) {
        usersById.inOrderTraversal(callback, context);

    };
