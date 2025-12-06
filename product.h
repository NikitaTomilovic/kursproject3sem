#pragma once
#include <string>
#include <memory>
#include <iostream>
namespace ElectronicsShop {
	class Product {
	protected:
		std::string name;
		double price;
		std::string description;
		int quantity;
	public:
		Product();
		Product(const std::string& n, double p, const std::string& d, int q);
		virtual ~Product() = default;
		virtual void display() const = 0;
		virtual std::string getType() const = 0;
		virtual std::string serialize() const = 0;
		virtual std::shared_ptr<Product> clone() const = 0;
		friend std::ostream& operator<<(std::ostream& os, const Product& prod);
		friend std::istream& operator>>(std::istream& is, Product& prod);
		static int totalProducts;
		static void incrementTotal();
		std::string getName() const;
		void setName(const std::string& n);
		double getPrice() const;
		void setPrice(double p);
		std::string getDescription() const;
		void setDescription(const std::string& d);
		int getQuantity() const;
		void setQuantity(int q);
		template <typename T>
		bool compare(const T& other) const {
			return price == other.price;
		}
	};
	class Phone : public Product {
	private:
		std::string model;
	public:
		Phone();
		Phone(const std::string& n, double p, const std::string& d, int q, const std::string& m);
		void display() const override;
		std::string getType() const override;
		std::string serialize() const override;
		std::shared_ptr<Product> clone() const override;
		void setModel(const std::string& m);
		std::string getModel() const;
	};
	class Laptop : public Product {
	private:
		std::string processor;
	public:
		Laptop();
		Laptop(const std::string& n, double p, const std::string& d, int q, const std::string& proc);
		void display() const override;
		std::string getType() const override;
		std::string serialize() const override;
		std::shared_ptr<Product> clone() const override;
		void setProcessor(const std::string& proc);
		std::string getProcessor() const;
	};
}