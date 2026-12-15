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
        if (findById(user.getId()) != nullptr) {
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
