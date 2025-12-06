#include "utils.h"
#include "constants.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <regex>
#include <sstream>
#include <cctype>
#include <limits>
#include <chrono>
#include <thread>
#include <conio.h>
namespace ElectronicsShop {
	void Utils::clearScreen() {
		system("cls");
	}
	void Utils::setConsoleColor(WORD color) {
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hConsole, color);
	}
	void Utils::resetConsoleColor() {
		setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	std::string Utils::trim(const std::string& str) {
		size_t first = str.find_first_not_of(" \t");
		if (first == std::string::npos) return "";
		size_t last = str.find_last_not_of(" \t");
		return str.substr(first, last - first + 1);
	}
	std::string Utils::toLower(const std::string& str) {
		std::string result = str;
		for (char& c : result) {
			c = std::tolower(c);
		}
		return result;
	}
	std::string Utils::generateSalt() {
		static const char chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
		std::string salt;
		salt.reserve(Constants::SALT_LENGTH);
		srand(static_cast<unsigned>(time(nullptr)));
		for (size_t i = 0; i < Constants::SALT_LENGTH; ++i) {
			salt += chars[rand() % (sizeof(chars) - 1)];
		}
		return salt;
	}
	std::string Utils::hashPassword(const std::string& password, const std::string& salt) {
		std::string combined = password + salt;
		unsigned long long hash = 0;
		for (char c : combined) {
			hash = hash * 31 + static_cast<unsigned char>(c);
		}
		return std::to_string(hash);
	}
	bool Utils::isValidLogin(const std::string& login) {
		return !login.empty() && login.length() >= 3 && login.length() <= Constants::MAX_LOGIN_LENGTH;
	}
	bool Utils::isValidPassword(const std::string& password) {
		return !password.empty() && password.length() >= 6 && password.length() <= Constants::MAX_PASSWORD_LENGTH;
	}
	bool Utils::isValidString(const std::string& str, size_t maxLength) {
		return !str.empty() && str.length() <= maxLength && str.find('|') == std::string::npos;
	}
	bool Utils::isValidDate(const std::string& date) {
		std::regex dateRegex("^\d{4}-\d{2}-\d{2}$");
		if (!std::regex_match(date, dateRegex)) return false;
		int year, month, day;
		try {
			year = std::stoi(date.substr(0, 4));
			month = std::stoi(date.substr(5, 2));
			day = std::stoi(date.substr(8, 2));
		}
		catch (...) {
			return false;
		}
		if (year < 2000 || year > 2025 || month < 1 || month > 12 || day < 1) return false;
		int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) daysInMonth[1] = 29;
		return day <= daysInMonth[month - 1];
	}
	bool Utils::inputYesNo(const std::string& prompt) {
		while (true) {
			setConsoleColor(FOREGROUND_BLUE);
			std::cout << prompt;
			resetConsoleColor();
			std::string choice;
			std::getline(std::cin, choice);
			choice = trim(choice);
			if (choice == "y" || choice == "Y") return true;
			if (choice == "n" || choice == "N") return false;
			setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: введите 'y' или 'n'.\n";
			resetConsoleColor();
		}
	}
	int Utils::inputNumberWithRetry(int minVal, int maxVal, const std::string& prompt, bool allowExit) {
		while (true) {
			setConsoleColor(FOREGROUND_BLUE);
			std::cout << prompt;
			resetConsoleColor();
			int number;
			if (std::cin >> number && number >= minVal && number <= maxVal) {
				std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
				return number;
			}
			std::cin.clear();
			std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
			setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: введите число от " << minVal << " до " << maxVal << ".\n";
			resetConsoleColor();
			if (allowExit) {
				if (inputYesNo("Хотите продолжить ввод? (y/n): ")) continue;
				return -1;
			}
		}
	}
	std::string Utils::inputString(const std::string& prompt, bool allowEmpty, bool allowDelimiter, size_t maxLength, const std::string& type) {
		std::string input;
		while (true) {
			setConsoleColor(FOREGROUND_BLUE);
			std::cout << prompt;
			resetConsoleColor();
			std::getline(std::cin, input);
			input = trim(input);
			if (!allowEmpty && input.empty()) {
				setConsoleColor(FOREGROUND_RED);
				std::cout << "Ошибка: " << type << " не может быть пустой.\n";
				resetConsoleColor();
				continue;
			}
			if (!allowDelimiter && input.find('|') != std::string::npos) {
				setConsoleColor(FOREGROUND_RED);
				std::cout << "Ошибка: " << type << " не должна содержать символ '|'.\n";
				resetConsoleColor();
				continue;
			}
			if (input.length() > maxLength) {
				setConsoleColor(FOREGROUND_RED);
				std::cout << "Ошибка: " << type << " слишком длинная (максимум " << maxLength << " символов).\n";
				resetConsoleColor();
				continue;
			}
			if (allowEmpty || !input.empty()) return input;
		}
	}
	std::string Utils::inputLogin(const std::string& prompt) {
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			std::string login = inputString(prompt, false, true, Constants::MAX_LOGIN_LENGTH, "логин");
			if (isValidLogin(login)) return login;
			setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: логин должен быть длиной от 3 до 20 символов.\n";
			resetConsoleColor();
			std::this_thread::sleep_for(std::chrono::seconds(1));
			attempts++;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return "";
	}
	std::string Utils::inputPassword(const std::string& prompt) {
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			setConsoleColor(FOREGROUND_BLUE);
			std::cout << prompt;
			resetConsoleColor();
			std::string password;
			char ch;
			while (true) {
				ch = _getch();
				if (ch == '\r') {
					std::cout << std::endl;
					break;
				}
				if (ch == '\b' && !password.empty()) {
					password.pop_back();
					std::cout << "\b \b";
				}
				else if (ch != '\b') {
					password.push_back(ch);
					std::cout << '*';
				}
			}
			password = trim(password);
			if (isValidPassword(password)) return password;
			setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: пароль должен быть длиной от 6 до 30 символов.\n";
			resetConsoleColor();
			std::this_thread::sleep_for(std::chrono::seconds(1));
			attempts++;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return "";
	}
	std::string Utils::inputDate(const std::string& prompt) {
		while (true) {
			std::string date = inputString(prompt, false, false, 10, "дата");
			if (date.empty()) continue;
			if (isValidDate(date)) return date;
			setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: дата должна быть в формате ГГГГ-ММ-ДД (например, 2023-05-15).\n";
			resetConsoleColor();
		}
	}
	size_t Utils::visibleLength(const std::string& s) {
		size_t len = 0;
		for (size_t i = 0; i < s.length(); ) {
			unsigned char c = s[i];
			if ((c & 0x80) == 0x00) i += 1;
			else if ((c & 0xE0) == 0xC0) i += 2;
			else if ((c & 0xF0) == 0xE0) i += 3;
			else if ((c & 0xF8) == 0xF0) i += 4;
			else i += 1;
			len += 1;
		}
		return len;
	}
	void Utils::printField(const std::string& s, size_t width) {
		size_t visLen = visibleLength(s);
		std::cout << s;
		if (visLen < width) std::cout << std::string(width - visLen, ' ');
	}
	std::string Utils::toLowerUtf8(const std::string& input) {
		int size = MultiByteToWideChar(CP_UTF8, 0, input.c_str(), -1, nullptr, 0);
		std::wstring wideStr(size, 0);
		MultiByteToWideChar(CP_UTF8, 0, input.c_str(), -1, &wideStr[0], size);
		for (wchar_t& c : wideStr) {
			c = towlower(c);
		}
		int utf8Size = WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), -1, nullptr, 0, nullptr, nullptr);
		std::string result(utf8Size, 0);
		WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), -1, &result[0], utf8Size, nullptr, nullptr);
		if (!result.empty() && result.back() == '\0') result.pop_back();
		return result;
	}
	bool Utils::isValidInt(const std::string& str, int& value) {
		try {
			size_t pos;
			value = std::stoi(str, &pos);
			return pos == str.length();
		}
		catch (...) {
			return false;
		}
	}
	bool Utils::isValidDouble(const std::string& str, double& value) {
		try {
			size_t pos;
			value = std::stod(str, &pos);
			return pos == str.length();
		}
		catch (...) {
			return false;
		}
	}
	bool Utils::isValidNonEmptyInput(const std::string& input) {
		return !input.empty() && !std::all_of(input.begin(), input.end(), isspace);
	}
	std::string Utils::safeInputString(const std::string& prompt) {
		std::string input;
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			std::cout << prompt;
			std::cin.unsetf(std::ios::skipws);
			std::getline(std::cin, input);
			if (!std::cin.good()) {
				std::cout << "Ошибка ввода. Очистка потока...\n";
				std::cin.clear();
				std::cin.ignore(1024, '\n');
				attempts++;
				continue;
			}
			if (isValidNonEmptyInput(input)) {
				return input;
			}
			if (input.empty()) {
				std::cout << "Пустой ввод недопустим. Введите данные.\n";
			}
			else {
				std::cout << "Ввод из одних пробелов недопустим. Введите данные.\n";
			}
			attempts++;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return "";
	}
	int Utils::safeInputInt(const std::string& prompt, int minVal, int maxVal, bool positiveOnly) {
		if (minVal > maxVal) {
			std::cout << "Ошибка: минимальное значение не может быть больше максимального.\n";
			return -1;
		}
		std::string input;
		int value;
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			std::cout << prompt;
			std::cin.unsetf(std::ios::skipws);
			std::getline(std::cin, input);
			if (!std::cin.good()) {
				std::cout << "Ошибка ввода. Очистка потока...\n";
				std::cin.clear();
				std::cin.ignore(1024, '\n');
				attempts++;
				continue;
			}
			if (!isValidNonEmptyInput(input)) {
				if (input.empty()) {
					std::cout << "Пустой ввод недопустим. Введите число.\n";
				}
				else {
					std::cout << "Ввод из одних пробелов недопустим. Введите число.\n";
				}
				attempts++;
				continue;
			}
			if (isValidInt(input, value)) {
				if (value >= minVal && value <= maxVal && (!positiveOnly || value > 0)) {
					return value;
				}
				if (positiveOnly && value <= 0) {
					std::cout << "Число должно быть положительным.\n";
				}
				else {
					std::cout << "Число должно быть от " << minVal << " до " << maxVal << ".\n";
				}
				attempts++;
			}
			else {
				std::cout << "Введите корректное число.\n";
				attempts++;
			}
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return -1;
	}
	double Utils::safeInputDouble(const std::string& prompt) {
		std::string input;
		double value;
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			std::cout << prompt;
			std::cin.unsetf(std::ios::skipws);
			std::getline(std::cin, input);
			if (!std::cin.good()) {
				std::cout << "Ошибка ввода. Очистка потока...\n";
				std::cin.clear();
				std::cin.ignore(1024, '\n');
				attempts++;
				continue;
			}
			if (!isValidNonEmptyInput(input)) {
				if (input.empty()) {
					std::cout << "Пустой ввод недопустим. Введите число.\n";
				}
				else {
					std::cout << "Ввод из одних пробелов недопустим. Введите число.\n";
				}
				attempts++;
				continue;
			}
			if (isValidDouble(input, value)) {
				if (value >= 0 && value <= Constants::MAX_PRICE) return value;
				std::cout << "Цена должна быть от 0 до " << Constants::MAX_PRICE << ".\n";
			}
			else {
				std::cout << "Введите корректное число.\n";
			}
			attempts++;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return -1.0;
	}
	void Utils::waitForKeyPress() {
		std::cout << "\nНажмите любую клавишу для продолжения...";
		_getch();
	}
}