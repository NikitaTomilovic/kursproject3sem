#include "order_manager.h"
#include "product_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <chrono>
#include <thread>
namespace ElectronicsShop {
	void OrderManager::readFromFile() {
		std::ifstream fin(Constants::ORDERS_FILE);
		if (!fin.is_open()) return;
		std::string line;
		int maxId = 0;
		while (std::getline(fin, line)) {
			std::vector<std::string> fields;
			std::stringstream ss(line);
			std::string field;
			while (std::getline(ss, field, '|')) {
				fields.push_back(field);
			}
			if (fields.size() < 4) continue;
			int id;
			try {
				id = std::stoi(fields[0]);
			}
			catch (...) { continue; }
			std::string userLogin = fields[1];
			std::string date = fields[2];
			double total;
			try {
				total = std::stod(fields[3]);
			}
			catch (...) { continue; }
			std::vector<std::shared_ptr<Product>> prods;
			if (fields.size() > 4) {
				std::string prodStr = fields[4];
				std::stringstream prodSs(prodStr);
				std::string prodField;
				while (std::getline(prodSs, prodField, ';')) {
					std::vector<std::string> pFields;
					std::stringstream pSs(prodField);
					std::string pF;
					while (std::getline(pSs, pF, '|')) {
						pFields.push_back(pF);
					}
					if (pFields.size() < 5) continue;
					std::string type = pFields[0];
					std::string name = pFields[1];
					double price;
					try {
						price = std::stod(pFields[2]);
					}
					catch (...) { continue; }
					std::string desc = pFields[3];
					int qty;
					try {
						qty = std::stoi(pFields[4]);
					}
					catch (...) { continue; }
					std::shared_ptr<Product> prod;
					if (type == "Phone") {
						if (pFields.size() < 6) continue;
						std::string model = pFields[5];
						prod = std::make_shared<Phone>(name, price, desc, qty, model);
					}
					else if (type == "Laptop") {
						if (pFields.size() < 6) continue;
						std::string proc = pFields[5];
						prod = std::make_shared<Laptop>(name, price, desc, qty, proc);
					}
					else {
						continue;
					}
					prods.push_back(prod);
				}
			}
			Order order;
			order.setId(id);
			order.setUserLogin(userLogin);
			order.setDate(date);
			order.setTotalPrice(total);
			order.setProducts(prods);
			orders.push_back(order);
			if (id > maxId) maxId = id;
		}
		Order::orderCount = maxId;
		fin.close();
	}
	void OrderManager::writeToFile() const {
		std::ofstream fout(Constants::ORDERS_FILE, std::ios::out | std::ios::trunc);
		if (!fout.is_open()) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка открытия файла заказов.\n";
			Utils::resetConsoleColor();
			return;
		}
		for (const auto& order : orders) {
			fout << order.serialize() << "\n";
		}
		fout.close();
	}
	void OrderManager::create(ProductContainer<Product>& products, const std::string& userLogin) {
		ElectronicsShop::ProductManager pm;
		pm.getProducts() = products; // Temporary to use displayList
		pm.displayList();
		std::vector<std::shared_ptr<Product>> selectedProds;
		std::map<std::shared_ptr<Product>, int> pending_deduct;
		while (true) {
			int index = Utils::safeInputInt("Выберите продукт (0 для завершения): ", 0, static_cast<int>(products.size()));
			if (index == -1) return;
			if (index == 0) break;
			index -= 1;
			auto prod = products.get(index);
			int pending = pending_deduct[prod];
			int avail = prod->getQuantity() - pending;
			if (avail < 1) {
				Utils::setConsoleColor(FOREGROUND_RED);
				std::cout << "Недостаточно товара в наличии.\n";
				Utils::resetConsoleColor();
				continue;
			}
			int qty = Utils::safeInputInt("Количество: ", 1, avail, true);
			if (qty == -1) return;
			pending_deduct[prod] += qty;
			auto orderProd = prod->clone();
			orderProd->setQuantity(qty);
			selectedProds.push_back(orderProd);
		}
		if (selectedProds.empty()) return;
		std::string date = Utils::inputDate("Дата заказа: ");
		for (const auto& pd : pending_deduct) {
			pd.first->setQuantity(pd.first->getQuantity() - pd.second);
		}
		int id = Order::orderCount + 1;
		Order order(id, userLogin, selectedProds, date);
		Order::incrementOrderCount();
		orders.push_back(order);
		writeToFile();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Заказ создан.\n";
		Utils::resetConsoleColor();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	void OrderManager::view(const std::string& userLogin, bool isAdmin) const {
		bool found = false;
		for (size_t i = 0; i < orders.size(); ++i) {
			if (isAdmin || orders[i].getUserLogin() == userLogin) {
				std::cout << (i + 1) << ". ";
				orders[i].display();
				found = true;
			}
		}
		if (!found) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Нет заказов.\n";
			Utils::resetConsoleColor();
		}
		Utils::waitForKeyPress();
	}
	void OrderManager::generateReport() const {
		double totalRevenue = 0.0;
		for (const auto& order : orders) {
			totalRevenue += order.getTotalPrice();
			order.display();
		}
		std::cout << "Общий доход: " << totalRevenue << std::endl;
		Utils::waitForKeyPress();
	}
	std::vector<Order>& OrderManager::getOrders() { return orders; }
	const std::vector<Order>& OrderManager::getOrders() const { return orders; }
}