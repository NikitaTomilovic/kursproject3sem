#pragma once
#include "product_container.h"
#include "constants.h"
#include "utils.h"
#include <vector>
namespace ElectronicsShop {
	class ProductManager {
	private:
		ProductContainer<Product> products;
	public:
		void readFromFile();
		void writeToFile() const;
		void add();
		void edit();
		void remove();
		void view() const;
		void search() const;
		void sort();
		void filter() const;
		ProductContainer<Product>& getProducts();
		const ProductContainer<Product>& getProducts() const;
		void displayList() const;
	};
}