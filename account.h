#pragma once
#include <string>
namespace ElectronicsShop {
	class Account {
	public:
		std::string login;
		std::string passwordHash;
		std::string salt;
		int role;
		int access;
		bool operator==(const Account& other) const;
		Account();
	};
}