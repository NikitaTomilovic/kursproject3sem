#pragma once
#include "product.h"
#include <vector>
#include <string>
#include <iostream>
namespace ElectronicsShop {
	class Order {
	private:
		int id;
		std::string userLogin;
		std::vector<std::shared_ptr<Product>> products;
		std::string date;
		double totalPrice;
	public:
		Order();
		Order(int i, const std::string& ul, const std::vector<std::shared_ptr<Product>>& prods, const std::string& d);
		void calculateTotal();
		void display() const;
		std::string serialize() const;
		friend std::ostream& operator<<(std::ostream& os, const Order& order);
		friend std::istream& operator>>(std::istream& is, Order& order);
		static int orderCount;
		static void incrementOrderCount();
		int getId() const;
		void setId(int i);
		std::string getUserLogin() const;
		void setUserLogin(const std::string& ul);
		std::string getDate() const;
		void setDate(const std::string& d);
		double getTotalPrice() const;
		void setTotalPrice(double tp);
		const std::vector<std::shared_ptr<Product>>& getProducts() const;
		void setProducts(const std::vector<std::shared_ptr<Product>>& prods);
	};
}