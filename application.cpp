#include "application.h"
#include "utils.h"
#include "menu.h"
#include <iostream>
#include <memory>
namespace ElectronicsShop {
	void Application::run() {
		accountManager.readFromFile();
		productManager.readFromFile();
		orderManager.readFromFile();
		while (true) {
			Utils::clearScreen();
			std::cout << "1. Вход\n2. Выход\n";
			int choice = Utils::safeInputInt("Выбор: ", 1, 2);
			if (choice == -1 || choice == 2) break;
			if (choice != 1) continue;
			Account acc = accountManager.login();
			if (acc.role == -1) continue;
			std::unique_ptr<Menu> menu;
			if (acc.role == Constants::ADMIN_ROLE) {
				menu = std::make_unique<AdminMenu>(accountManager, productManager, orderManager, acc.login);
			}
			else {
				menu = std::make_unique<UserMenu>(productManager, orderManager, acc.login);
			}
			menu->show();
		}
	}
}a