#pragma once
#include <exception>
namespace ElectronicsShop {
	class ExceptionHandler {
	public:
		static void handle(const std::exception& e);
	};
}