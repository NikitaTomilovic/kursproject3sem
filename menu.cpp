#include "menu.h"
#include "utils.h"
#include "exception_handler.h"
#include <iostream>
namespace ElectronicsShop {
	AdminMenu::AdminMenu(AccountManager& am, ProductManager& pm, OrderManager& om, const std::string& cl)
		: accountManager(am), productManager(pm), orderManager(om), currentLogin(cl) {
	}
	void AdminMenu::show() {
		while (true) {
			Utils::clearScreen();
			std::cout << "Админ меню:\n1. Просмотр аккаунтов\n2. Добавить аккаунт\n3. Редактировать аккаунт\n4. Удалить аккаунт\n5. Управление доступом\n6. Добавить продукт\n7. Редактировать продукт\n8. Удалить продукт\n9. Просмотр продуктов\n10. Поиск продуктов\n11. Сортировка продуктов\n12. Фильтрация продуктов\n13. Просмотр заказов\n14. Генерация отчета\n0. Выход\n";
			int choice = Utils::safeInputInt("Выбор: ", 0, 14);
			if (choice == -1) return;
			try {
				switch (choice) {
				case 1: accountManager.view(); break;
				case 2: accountManager.add(); break;
				case 3: accountManager.edit(); break;
				case 4: accountManager.remove(currentLogin); break;
				case 5: accountManager.manageAccess(); break;
				case 6: productManager.add(); break;
				case 7: productManager.edit(); break;
				case 8: productManager.remove(); break;
				case 9: productManager.view(); break;
				case 10: productManager.search(); break;
				case 11: productManager.sort(); break;
				case 12: productManager.filter(); break;
				case 13: orderManager.view("", true); break;
				case 14: orderManager.generateReport(); break;
				case 0: return;
				default: std::cout << "Неверный выбор.\n";
				}
			}
			catch (const std::exception& e) {
				ExceptionHandler::handle(e);
			}
		}
	}
	UserMenu::UserMenu(ProductManager& pm, OrderManager& om, const std::string& cl)
		: productManager(pm), orderManager(om), currentLogin(cl) {
	}
	void UserMenu::show() {
		while (true) {
			Utils::clearScreen();
			std::cout << "Пользователь меню:\n1. Просмотр продуктов\n2. Поиск продуктов\n3. Сортировка продуктов\n4. Фильтрация продуктов\n5. Создать заказ\n6. Просмотр заказов\n0. Выход\n";
			int choice = Utils::safeInputInt("Выбор: ", 0, 6);
			if (choice == -1) return;
			try {
				switch (choice) {
				case 1: productManager.view(); break;
				case 2: productManager.search(); break;
				case 3: productManager.sort(); break;
				case 4: productManager.filter(); break;
				case 5: orderManager.create(productManager.getProducts(), currentLogin); break;
				case 6: orderManager.view(currentLogin, false); break;
				case 0: return;
				default: std::cout << "Неверный выбор.\n";
				}
			}
			catch (const std::exception& e) {
				ExceptionHandler::handle(e);
			}
		}
	}
}