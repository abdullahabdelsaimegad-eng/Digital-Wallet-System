#include <iostream>
#include <cassert>

#include "../Services/AuthenticationService.h"

using namespace std;

void testAuthentication() {

	UserRepository repository;
	AuthenticationService auth(repository);

	cout << "\n===== Authentication Tests =====\n";

	// 1. Test Sign Up
	bool signup = auth.signUp(
		10,
		"Rowan",
		"rowan@gmail.com",
		"123456"
	);

	assert(signup == true);
	cout << "Sign Up Test Passed\n";

	// 2. Test Duplicate Email
	bool duplicate = auth.signUp(
		11,
		"Test",
		"rowan@gmail.com",
		"654321"
	);

	assert(duplicate == false);
	cout << "Duplicate Email Test Passed\n";

	// 3. Test Sign In
	bool login = auth.signIn(
		"rowan@gmail.com",
		"123456"
	);

	assert(login == true);
	cout << "Sign In Test Passed\n";

	// 4. Test Wrong Password
	auth.signOut();

	bool wrongPassword = auth.signIn(
		"rowan@gmail.com",
		"wrong123"
	);

	assert(wrongPassword == false);
	cout << "Wrong Password Test Passed\n";

	// 5. Test Sign Out
	auth.signIn("rowan@gmail.com", "123456");
	auth.signOut();

	assert(auth.isLoggedIn() == false);
	cout << "Sign Out Test Passed\n";

	cout << "\nAll Authentication Tests Passed!\n";
}

int main() {
	testAuthentication();
	return 0;
}
