
#include <iostream>
#include <string>

#include "../Repositories/UserRepository.h"

static int passed = 0;
static int failed = 0;

#define CHECK(condition, name)                                      \
    do {                                                            \
        if (condition) {                                            \
            ++passed;                                               \
            std::cout << "[PASS] " << name << std::endl;            \
        } else {                                                    \
            ++failed;                                               \
            std::cout << "[FAIL] " << name << std::endl;            \
        }                                                           \
    } while (0)

// Create a test user using the actual User constructor.
static User makeUser(int id, const std::string& email) {
    return User(
        id,
        "Test User " + std::to_string(id),
        email,
        "test-password-hash",
        UserRole::CUSTOMER,
        true
    );
}

static void countUser(int, User&, void* context) {
    ++(*static_cast<int*>(context));
}

// Test adding a new user.
void testAddUserSuccess() {
    UserRepository repo;

    CHECK(repo.empty(), "new repository is empty");
    CHECK(
        repo.addUser(makeUser(1, "a@test.com")),
        "addUser succeeds for a new ID"
    );
    CHECK(repo.size() == 1, "size is 1 after one insert");
    CHECK(!repo.empty(), "repository is not empty after insert");
}

// Test rejecting duplicate IDs.
void testDuplicateIdRejected() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));

    CHECK(
        !repo.addUser(makeUser(1, "b@test.com")),
        "addUser rejects duplicate ID"
    );
    CHECK(repo.size() == 1, "size unchanged after duplicate ID");
}

// Test finding a user by ID.
void testFindByIdSuccess() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));
    repo.addUser(makeUser(3, "c@test.com"));

    User* found = repo.findById(2);

    CHECK(
        found != nullptr,
        "findById returns a pointer for an existing ID"
    );

    if (found != nullptr) {
        CHECK(
            found->getUserID() == 2,
            "findById returns the correct user"
        );
    }
}

// Test searching for a missing ID.
void testFindByIdMissing() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));

    CHECK(
        repo.findById(99) == nullptr,
        "findById returns nullptr for a missing ID"
    );

    UserRepository emptyRepo;

    CHECK(
        emptyRepo.findById(1) == nullptr,
        "findById on empty repository returns nullptr"
    );
}

// Test AVL behavior after multiple insertions.
void testManyInsertsKeepTreeWorking() {
    UserRepository repo;

    for (int id = 1; id <= 50; ++id) {
        repo.addUser(
            makeUser(
                id,
                "user" + std::to_string(id) + "@test.com"
            )
        );
    }

    CHECK(repo.size() == 50, "50 users inserted");

    CHECK(
        repo.findById(1) != nullptr,
        "first user found after many inserts"
    );

    CHECK(
        repo.findById(25) != nullptr,
        "middle user found after many inserts"
    );

    CHECK(
        repo.findById(50) != nullptr,
        "last user found after many inserts"
    );

    CHECK(
        repo.findById(51) == nullptr,
        "ID 51 not found"
    );
}

// Test rejecting duplicate emails.
void testDuplicateEmailRejected() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));

    CHECK(
        !repo.addUser(makeUser(2, "a@test.com")),
        "addUser rejects duplicate email"
    );

    CHECK(
        repo.size() == 1,
        "size unchanged after duplicate email"
    );

    CHECK(
        repo.findById(2) == nullptr,
        "rejected user was not stored"
    );
}

// Test email case sensitivity.
void testEmailCasePolicy() {
    UserRepository repo;

    repo.addUser(makeUser(1, "Ali@Test.com"));

    CHECK(
        repo.isEmailTaken("Ali@Test.com"),
        "same email (same case) is taken"
    );

    CHECK(
        !repo.isEmailTaken("ali@test.com"),
        "different case is treated as a different email"
    );
}

// Test checking whether an email is taken.
void testIsEmailTaken() {
    UserRepository repo;

    CHECK(
        !repo.isEmailTaken("a@test.com"),
        "email not taken on empty repository"
    );

    repo.addUser(makeUser(1, "a@test.com"));

    CHECK(
        repo.isEmailTaken("a@test.com"),
        "email taken after insert"
    );

    CHECK(
        !repo.isEmailTaken("other@test.com"),
        "different email is not taken"
    );
}

// Test finding a user by email.
void testFindByEmail() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));
    repo.addUser(makeUser(3, "c@test.com"));

    User* found = repo.findByEmail("b@test.com");

    CHECK(
        found != nullptr,
        "findByEmail returns a pointer for an existing email"
    );

    if (found != nullptr) {
        CHECK(
            found->getUserID() == 2,
            "findByEmail returns the correct user"
        );
    }

    CHECK(
        repo.findByEmail("missing@test.com") == nullptr,
        "findByEmail returns nullptr for a missing email"
    );
}

// Test successful user updates.
void testUpdateUserSuccess() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));

    CHECK(
        repo.updateUser(makeUser(1, "new@test.com")),
        "updateUser succeeds for an existing ID"
    );

    CHECK(
        repo.size() == 2,
        "size unchanged after update"
    );

    CHECK(
        repo.findByEmail("new@test.com") != nullptr,
        "new email can be found after update"
    );

    CHECK(
        repo.findByEmail("a@test.com") == nullptr,
        "old email is gone after update"
    );
}

// Test updating a user without changing the email.
void testUpdateUserSameEmail() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));

    CHECK(
        repo.updateUser(makeUser(1, "a@test.com")),
        "updateUser with unchanged email succeeds"
    );

    CHECK(
        repo.size() == 1,
        "size unchanged after same-email update"
    );
}

// Test updating a nonexistent user.
void testUpdateUserMissing() {
    UserRepository repo;

    CHECK(
        !repo.updateUser(makeUser(5, "x@test.com")),
        "updateUser fails for a missing ID"
    );

    CHECK(
        repo.size() == 0,
        "size unchanged after failed update"
    );
}

// Test rejecting updates with an email owned by another user.
void testUpdateUserEmailConflict() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));

    CHECK(
        !repo.updateUser(makeUser(1, "b@test.com")),
        "updateUser rejects an email owned by another user"
    );

    CHECK(
        repo.findByEmail("a@test.com") != nullptr,
        "original user untouched after rejected update"
    );
}

// Test removing an existing user.
void testRemoveUser() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));

    CHECK(
        repo.removeUser(1),
        "removeUser succeeds for an existing ID"
    );

    CHECK(
        repo.size() == 1,
        "size decreases after removal"
    );

    CHECK(
        repo.findById(1) == nullptr,
        "removed user is not found by ID"
    );

    CHECK(
        repo.findByEmail("a@test.com") == nullptr,
        "removed user is not found by email"
    );

    CHECK(
        repo.findById(2) != nullptr,
        "other user still exists"
    );
}

// Test removing a nonexistent user.
void testRemoveUserMissing() {
    UserRepository repo;

    CHECK(
        !repo.removeUser(42),
        "removeUser fails for a missing ID"
    );

    CHECK(
        repo.size() == 0,
        "size unchanged after failed removal"
    );
}

// Test adding a user again after removal.
void testReAddAfterRemove() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.removeUser(1);

    CHECK(
        repo.addUser(makeUser(1, "a@test.com")),
        "same ID and email can be added again after removal"
    );

    CHECK(
        repo.size() == 1,
        "size is 1 after re-adding"
    );
}

// Test traversing all users.
void testForEachUser() {
    UserRepository repo;

    repo.addUser(makeUser(1, "a@test.com"));
    repo.addUser(makeUser(2, "b@test.com"));
    repo.addUser(makeUser(3, "c@test.com"));

    int visited = 0;

    repo.forEachUser(countUser, &visited);

    CHECK(
        visited == 3,
        "forEachUser visits every user"
    );
}

int main() {
    testAddUserSuccess();
    testDuplicateIdRejected();
    testFindByIdSuccess();
    testFindByIdMissing();
    testManyInsertsKeepTreeWorking();
    testDuplicateEmailRejected();
    testEmailCasePolicy();
    testIsEmailTaken();
    testFindByEmail();
    testUpdateUserSuccess();
    testUpdateUserSameEmail();
    testUpdateUserMissing();
    testUpdateUserEmailConflict();
    testRemoveUser();
    testRemoveUserMissing();
    testReAddAfterRemove();
    testForEachUser();

    std::cout << "\nPassed: " << passed
              << "  Failed: " << failed
              << std::endl;

    return failed == 0 ? 0 : 1;
}
