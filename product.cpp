#include "product.h"
#include <sstream>
namespace ElectronicsShop {
	int Product::totalProducts = 0;
	Product::Product() : price(0.0), quantity(0) {}
	Product::Product(const std::string& n, double p, const std::string& d, int q)
		: name(n), price(p), description(d), quantity(q) {
	}
	void Product::incrementTotal() { totalProducts++; }
	std::string Product::getName() const { return name; }
	void Product::setName(const std::string& n) { name = n; }
	double Product::getPrice() const { return price; }
	void Product::setPrice(double p) { price = p; }
	std::string Product::getDescription() const { return description; }
	void Product::setDescription(const std::string& d) { description = d; }
	int Product::getQuantity() const { return quantity; }
	void Product::setQuantity(int q) { quantity = q; }
	std::ostream& operator<<(std::ostream& os, const Product& prod) {
		os << "Name: " << prod.name << ", Price: " << prod.price
			<< ", Description: " << prod.description << ", Quantity: " << prod.quantity;
		return os;
	}
	std::istream& operator>>(std::istream& is, Product& prod) {
		is >> prod.name >> prod.price >> prod.description >> prod.quantity;
		return is;
	}
	Phone::Phone() {}
	Phone::Phone(const std::string& n, double p, const std::string& d, int q, const std::string& m)
		: Product(n, p, d, q), model(m) {
	}
	void Phone::display() const {
		std::cout << "Phone - " << *this << ", Model: " << model << std::endl;
	}
	std::string Phone::getType() const { return "Phone"; }
	std::string Phone::serialize() const {
		std::stringstream ss;
		ss << getType() << "|" << name << "|" << price << "|" << description << "|" << quantity << "|" << model;
		return ss.str();
	}
	std::shared_ptr<Product> Phone::clone() const {
		return std::make_shared<Phone>(*this);
	}
	void Phone::setModel(const std::string& m) { model = m; }
	std::string Phone::getModel() const { return model; }
	Laptop::Laptop() {}
	Laptop::Laptop(const std::string& n, double p, const std::string& d, int q, const std::string& proc)
		: Product(n, p, d, q), processor(proc) {
	}
	void Laptop::display() const {
		std::cout << "Laptop - " << *this << ", Processor: " << processor << std::endl;
	}
	std::string Laptop::getType() const { return "Laptop"; }
	std::string Laptop::serialize() const {
		std::stringstream ss;
		ss << getType() << "|" << name << "|" << price << "|" << description << "|" << quantity << "|" << processor;
		return ss.str();
	}
	std::shared_ptr<Product> Laptop::clone() const {
		return std::make_shared<Laptop>(*this);
	}
	void Laptop::setProcessor(const std::string& proc) { processor = proc; }
	std::string Laptop::getProcessor() const { return processor; }
}