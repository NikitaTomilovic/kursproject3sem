#include "exception_handler.h"
#include "utils.h"
#include <iostream>
namespace ElectronicsShop {
	void ExceptionHandler::handle(const std::exception& e) {
		Utils::setConsoleColor(FOREGROUND_RED);
		std::cout << "Îøèáêà: " << e.what() << std::endl;
		Utils::resetConsoleColor();
	}
}