#include "constants.h"
namespace ElectronicsShop {
	const std::string Constants::ACCOUNTS_FILE = "accounts.txt";
	const std::string Constants::PRODUCTS_FILE = "products.txt";
	const std::string Constants::ORDERS_FILE = "orders.txt";
	const std::string Constants::ADMIN_SALT = "admin_salt_123";
	const int Constants::ADMIN_ROLE = 1;
	const int Constants::USER_ROLE = 0;
	const size_t Constants::SALT_LENGTH = 16;
	const size_t Constants::MAX_LOGIN_LENGTH = 20;
	const size_t Constants::MAX_PASSWORD_LENGTH = 30;
	const size_t Constants::MAX_PRODUCT_NAME_LENGTH = 50;
	const size_t Constants::MAX_DESCRIPTION_LENGTH = 200;
	const double Constants::MAX_PRICE = 1000000.0;
	const int Constants::MAX_ATTEMPTS = 5;
}