#pragma once
#include "product.h"
#include "utils.h"
#include <vector>
#include <algorithm>
#include <iostream>
namespace ElectronicsShop {
	template <typename T>
	class ProductContainer {
	private:
		std::vector<std::shared_ptr<T>> items;
	public:
		void add(const std::shared_ptr<T>& item) {
			items.push_back(item);
			T::incrementTotal();
		}
		void remove(size_t index) {
			if (index < items.size()) {
				items.erase(items.begin() + index);
			}
		}
		std::shared_ptr<T> get(size_t index) const {
			if (index < items.size()) return items[index];
			return nullptr;
		}
		size_t size() const { return items.size(); }
		void displayAll() const {
			for (size_t i = 0; i < items.size(); ++i) {
				std::cout << (i + 1) << ". ";
				items[i]->display();
			}
		}
		void displayAllNoPause() const {
			for (size_t i = 0; i < items.size(); ++i) {
				std::cout << (i + 1) << ". ";
				items[i]->display();
			}
		}
		std::vector<std::shared_ptr<T>> searchByName(const std::string& name) const {
			std::vector<std::shared_ptr<T>> results;
			std::string lowerName = Utils::toLowerUtf8(name);
			for (const auto& item : items) {
				if (Utils::toLowerUtf8(item->getName()).find(lowerName) != std::string::npos) {
					results.push_back(item);
				}
			}
			return results;
		}
		void sortByPrice() {
			std::sort(items.begin(), items.end(), [](const std::shared_ptr<T>& a, const std::shared_ptr<T>& b) {
				return a->getPrice() < b->getPrice();
				});
		}
		std::vector<std::shared_ptr<T>> filterByPrice(double minP, double maxP) const {
			std::vector<std::shared_ptr<T>> results;
			for (const auto& item : items) {
				if (item->getPrice() >= minP && item->getPrice() <= maxP) {
					results.push_back(item);
				}
			}
			return results;
		}
	};
}
