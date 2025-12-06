#include "product_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include <thread>
namespace ElectronicsShop {
	void ProductManager::readFromFile() {
		std::ifstream fin(Constants::PRODUCTS_FILE);
		if (!fin.is_open()) return;
		std::string line;
		while (std::getline(fin, line)) {
			std::vector<std::string> fields;
			std::stringstream ss(line);
			std::string field;
			while (std::getline(ss, field, '|')) {
				fields.push_back(field);
			}
			if (fields.size() < 5) continue;
			std::string type = fields[0];
			std::string name = fields[1];
			double price;
			try {
				price = std::stod(fields[2]);
			}
			catch (...) { continue; }
			std::string desc = fields[3];
			int qty;
			try {
				qty = std::stoi(fields[4]);
			}
			catch (...) { continue; }
			std::shared_ptr<Product> prod;
			if (type == "Phone") {
				if (fields.size() < 6) continue;
				std::string model = fields[5];
				prod = std::make_shared<Phone>(name, price, desc, qty, model);
			}
			else if (type == "Laptop") {
				if (fields.size() < 6) continue;
				std::string proc = fields[5];
				prod = std::make_shared<Laptop>(name, price, desc, qty, proc);
			}
			else {
				continue;
			}
			products.add(prod);
		}
		fin.close();
	}
	void ProductManager::writeToFile() const {
		std::ofstream fout(Constants::PRODUCTS_FILE, std::ios::out | std::ios::trunc);
		if (!fout.is_open()) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка открытия файла продуктов.\n";
			Utils::resetConsoleColor();
			return;
		}
		for (size_t i = 0; i < products.size(); ++i) {
			auto prod = products.get(i);
			fout << prod->serialize() << "\n";
		}
		fout.close();
	}
	void ProductManager::add() {
		int type = Utils::safeInputInt("Тип продукта (1 - Phone, 2 - Laptop): ", 1, 2);
		if (type == -1) return;
		std::string name = Utils::safeInputString("Имя продукта: ");
		if (name.empty()) return;
		double price = Utils::safeInputDouble("Цена: ");
		if (price < 0) return;
		std::string desc = Utils::safeInputString("Описание: ");
		if (desc.empty()) return;
		int qty = Utils::safeInputInt("Количество: ", 1, (std::numeric_limits<int>::max)(), true);
		if (qty == -1) return;
		std::shared_ptr<Product> prod;
		if (type == 1) {
			std::string model = Utils::safeInputString("Модель: ");
			if (model.empty()) return;
			prod = std::make_shared<Phone>(name, price, desc, qty, model);
		}
		else {
			std::string proc = Utils::safeInputString("Процессор: ");
			if (proc.empty()) return;
			prod = std::make_shared<Laptop>(name, price, desc, qty, proc);
		}
		products.add(prod);
		writeToFile();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Продукт добавлен.\n";
		Utils::resetConsoleColor();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	void ProductManager::edit() {
		displayList();
		if (products.size() == 0) return;
		int index = Utils::safeInputInt("Номер продукта для редактирования: ", 1, static_cast<int>(products.size()));
		if (index == -1) return;
		index -= 1;
		auto prod = products.get(index);
		std::string name = Utils::safeInputString("Новое имя (" + prod->getName() + "): ");
		if (!name.empty()) prod->setName(name);
		double price = Utils::safeInputDouble("Новая цена (" + std::to_string(prod->getPrice()) + "): ");
		if (price >= 0) prod->setPrice(price);
		std::string desc = Utils::safeInputString("Новое описание (" + prod->getDescription() + "): ");
		if (!desc.empty()) prod->setDescription(desc);
		int qty = Utils::safeInputInt("Новое количество (" + std::to_string(prod->getQuantity()) + "): ", 1, (std::numeric_limits<int>::max)(), true);
		if (qty != -1) prod->setQuantity(qty);
		if (auto phone = dynamic_cast<Phone*>(prod.get())) {
			std::string model = Utils::safeInputString("Новая модель (" + phone->getModel() + "): ");
			if (!model.empty()) phone->setModel(model);
		}
		else if (auto laptop = dynamic_cast<Laptop*>(prod.get())) {
			std::string proc = Utils::safeInputString("Новый процессор (" + laptop->getProcessor() + "): ");
			if (!proc.empty()) laptop->setProcessor(proc);
		}
		writeToFile();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Продукт обновлен.\n";
		Utils::resetConsoleColor();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	void ProductManager::remove() {
		displayList();
		if (products.size() == 0) return;
		int index = Utils::safeInputInt("Номер продукта для удаления: ", 1, static_cast<int>(products.size()));
		if (index == -1) return;
		index -= 1;
		if (Utils::inputYesNo("Уверены? (y/n): ")) {
			products.remove(index);
			writeToFile();
			Utils::setConsoleColor(FOREGROUND_GREEN);
			std::cout << "Продукт удален.\n";
			Utils::resetConsoleColor();
			std::this_thread::sleep_for(std::chrono::seconds(1));
		}
	}
	void ProductManager::view() const {
		if (products.size() == 0) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Нет продуктов.\n";
			Utils::resetConsoleColor();
			Utils::waitForKeyPress();
			return;
		}
		Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
		std::cout << "\n\t\t---------------- Список продуктов ----------------\n";
		products.displayAll();
		Utils::resetConsoleColor();
		Utils::waitForKeyPress();
	}
	void ProductManager::displayList() const {
		if (products.size() == 0) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Нет продуктов.\n";
			Utils::resetConsoleColor();
			return;
		}
		Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
		std::cout << "\n\t\t---------------- Список продуктов ----------------\n";
		products.displayAllNoPause();
		Utils::resetConsoleColor();
	}
	void ProductManager::search() const {
		std::string name = Utils::safeInputString("Имя для поиска: ");
		auto results = products.searchByName(name);
		if (results.empty()) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Нет результатов.\n";
			Utils::resetConsoleColor();
			Utils::waitForKeyPress();
			return;
		}
		for (size_t i = 0; i < results.size(); ++i) {
			std::cout << (i + 1) << ". ";
			results[i]->display();
		}
		Utils::waitForKeyPress();
	}
	void ProductManager::sort() {
		products.sortByPrice();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Продукты отсортированы по цене.\n";
		Utils::resetConsoleColor();
		view();
	}
	void ProductManager::filter() const {
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			double minP = Utils::safeInputDouble("Минимальная цена: ");
			if (minP < 0) return;
			double maxP = Utils::safeInputDouble("Максимальная цена: ");
			if (maxP < 0) return;
			if (minP > maxP) {
				Utils::setConsoleColor(FOREGROUND_RED);
				std::cout << "Ошибка: минимальная цена не может быть больше максимальной.\n";
				Utils::resetConsoleColor();
				attempts++;
				continue;
			}
			auto results = products.filterByPrice(minP, maxP);
			if (results.empty()) {
				Utils::setConsoleColor(FOREGROUND_RED);
				std::cout << "Нет результатов.\n";
				Utils::resetConsoleColor();
				Utils::waitForKeyPress();
				return;
			}
			for (size_t i = 0; i < results.size(); ++i) {
				std::cout << (i + 1) << ". ";
				results[i]->display();
			}
			Utils::waitForKeyPress();
			return;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
	}
	ProductContainer<Product>& ProductManager::getProducts() { return products; }
	const ProductContainer<Product>& ProductManager::getProducts() const { return products; }
}