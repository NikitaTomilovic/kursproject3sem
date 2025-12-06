#pragma once
#include "order.h"
#include "product_container.h"
#include "constants.h"
#include "utils.h"
#include <vector>
namespace ElectronicsShop {
	class OrderManager {
	private:
		std::vector<Order> orders;
	public:
		void readFromFile();
		void writeToFile() const;
		void create(ProductContainer<Product>& products, const std::string& userLogin);
		void view(const std::string& userLogin, bool isAdmin) const;
		void generateReport() const;
		std::vector<Order>& getOrders();
		const std::vector<Order>& getOrders() const;
	};
}