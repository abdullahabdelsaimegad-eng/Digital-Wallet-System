#include <cassert>
#include <iostream>

#include "../Models/User.h"

int main() {
	User user(1, "Rawan", "rawan@gmail.com", "hashed_password",
			  UserRole::CUSTOMER, true);

	assert(user.getUserID() == 1);
	assert(user.getName() == "Rawan");
	assert(user.getEmail() == "rawan@gmail.com");
	assert(user.getPasswordHash() == "hashed_password");
	assert(user.getRole() == UserRole::CUSTOMER);
	assert(user.isActive());

	user.setName("Mariam");
	user.setEmail("mariam@gmail.com");
	user.setPasswordHash("new_hash");
	user.setActive(false);

	assert(user.getName() == "Mariam");
	assert(user.getEmail() == "mariam@gmail.com");
	assert(user.getPasswordHash() == "new_hash");
	assert(!user.isActive());

	std::cout << "All User tests passed!" << std::endl;
	return 0;
}
