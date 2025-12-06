#include "account.h"
namespace ElectronicsShop {
	bool Account::operator==(const Account& other) const {
		return login == other.login;
	}
	Account::Account() : role(-1), access(0) {} // Default constructor
}
