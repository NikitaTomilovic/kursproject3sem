#pragma once
#include <string>
#include <windows.h>
namespace ElectronicsShop {
	class Utils {
	public:
		static void clearScreen();
		static void setConsoleColor(WORD color);
		static void resetConsoleColor();
		static std::string trim(const std::string& str);
		static std::string toLower(const std::string& str);
		static std::string generateSalt();
		static std::string hashPassword(const std::string& password, const std::string& salt);
		static bool isValidLogin(const std::string& login);
		static bool isValidPassword(const std::string& password);
		static bool isValidString(const std::string& str, size_t maxLength);
		static bool isValidDate(const std::string& date);
		static bool isValidDouble(const std::string& str, double& value);
		static bool isValidInt(const std::string& str, int& value);
		static bool isValidNonEmptyInput(const std::string& input);
		static bool inputYesNo(const std::string& prompt);
		static int inputNumberWithRetry(int minVal, int maxVal, const std::string& prompt, bool allowExit = false);
		static std::string inputString(const std::string& prompt, bool allowEmpty, bool allowDelimiter, size_t maxLength, const std::string& type);
		static std::string inputLogin(const std::string& prompt);
		static std::string inputPassword(const std::string& prompt);
		static std::string inputDate(const std::string& prompt);
		static size_t visibleLength(const std::string& s);
		static void printField(const std::string& s, size_t width);
		static std::string toLowerUtf8(const std::string& input);
		static std::string safeInputString(const std::string& prompt);
		static int safeInputInt(const std::string& prompt, int minVal = (std::numeric_limits<int>::min)(), int maxVal = (std::numeric_limits<int>::max)(), bool positiveOnly = false);
		static double safeInputDouble(const std::string& prompt);
		static void waitForKeyPress();
	};
}
