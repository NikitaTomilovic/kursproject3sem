#pragma once
#include "account_manager.h"
#include "product_manager.h"
#include "order_manager.h"
#include <memory>
#include <string>
namespace ElectronicsShop {
	class Menu {
	public:
		virtual void show() = 0;
		virtual ~Menu() = default;
	};
	class AdminMenu : public Menu {
	private:
		AccountManager& accountManager;
		ProductManager& productManager;
		OrderManager& orderManager;
		std::string currentLogin;
	public:
		AdminMenu(AccountManager& am, ProductManager& pm, OrderManager& om, const std::string& cl);
		void show() override;
	};
	class UserMenu : public Menu {
	private:
		ProductManager& productManager;
		OrderManager& orderManager;
		std::string currentLogin;
	public:
		UserMenu(ProductManager& pm, OrderManager& om, const std::string& cl);
		void show() override;
	};
}