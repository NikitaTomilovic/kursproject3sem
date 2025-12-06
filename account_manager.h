#pragma once
#include "account.h"
#include "constants.h"
#include "utils.h"
#include <vector>
#include <string>
namespace ElectronicsShop {
	class AccountManager {
	private:
		std::vector<Account> accounts;
		bool isLoginUnique(const std::string& login) const;
	public:
		void readFromFile();
		void writeToFile() const;
		void view() const;
		void add();
		void edit();
		void remove(const std::string& current_login);
		void manageAccess();
		Account login() const;
		const std::vector<Account>& getAccounts() const;
		void displayList() const;
	};
}