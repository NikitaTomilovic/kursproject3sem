#include "order.h"
#include <sstream>
namespace ElectronicsShop {
	int Order::orderCount = 0;
	Order::Order() : id(0), totalPrice(0.0) {}
	Order::Order(int i, const std::string& ul, const std::vector<std::shared_ptr<Product>>& prods, const std::string& d)
		: id(i), userLogin(ul), products(prods), date(d), totalPrice(0.0) {
		calculateTotal();
	}
	void Order::calculateTotal() {
		totalPrice = 0.0;
		for (const auto& prod : products) {
			totalPrice += prod->getPrice() * prod->getQuantity();
		}
	}
	void Order::display() const {
		std::cout << "Order ID: " << id << ", User: " << userLogin << ", Date: " << date << ", Total: " << totalPrice << std::endl;
		for (const auto& prod : products) {
			prod->display();
		}
	}
	std::string Order::serialize() const {
		std::stringstream ss;
		ss << id << "|" << userLogin << "|" << date << "|" << totalPrice << "|";
		for (const auto& prod : products) {
			ss << prod->serialize() << ";";
		}
		return ss.str();
	}
	std::ostream& operator<<(std::ostream& os, const Order& order) {
		os << "Order ID: " << order.id << ", Total: " << order.totalPrice;
		return os;
	}
	std::istream& operator>>(std::istream& is, Order& order) {
		is >> order.id >> order.userLogin >> order.date >> order.totalPrice;
		return is;
	}
	void Order::incrementOrderCount() { orderCount++; }
	int Order::getId() const { return id; }
	void Order::setId(int i) { id = i; }
	std::string Order::getUserLogin() const { return userLogin; }
	void Order::setUserLogin(const std::string& ul) { userLogin = ul; }
	std::string Order::getDate() const { return date; }
	void Order::setDate(const std::string& d) { date = d; }
	double Order::getTotalPrice() const { return totalPrice; }
	void Order::setTotalPrice(double tp) { totalPrice = tp; }
	const std::vector<std::shared_ptr<Product>>& Order::getProducts() const { return products; }
	void Order::setProducts(const std::vector<std::shared_ptr<Product>>& prods) { products = prods; }
}