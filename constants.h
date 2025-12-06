#pragma once
#include <string>
namespace ElectronicsShop {
	class Constants {
	public:
		static const std::string ACCOUNTS_FILE;
		static const std::string PRODUCTS_FILE;
		static const std::string ORDERS_FILE;
		static const std::string ADMIN_SALT;
		static const int ADMIN_ROLE;
		static const int USER_ROLE;
		static const size_t SALT_LENGTH;
		static const size_t MAX_LOGIN_LENGTH;
		static const size_t MAX_PASSWORD_LENGTH;
		static const size_t MAX_PRODUCT_NAME_LENGTH;
		static const size_t MAX_DESCRIPTION_LENGTH;
		static const double MAX_PRICE;
		static const int MAX_ATTEMPTS;
	};
}