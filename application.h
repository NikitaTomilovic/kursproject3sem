#pragma once
#include "account_manager.h"
#include "product_manager.h"
#include "order_manager.h"
namespace ElectronicsShop {
	class Application {
	private:
		AccountManager accountManager;
		ProductManager productManager;
		OrderManager orderManager;
	public:
		void run();
	};
}