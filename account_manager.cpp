#include "account_manager.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
namespace ElectronicsShop {
	bool AccountManager::isLoginUnique(const std::string& login) const {
		std::string trimmedLogin = Utils::toLowerUtf8(Utils::trim(login));
		for (const auto& account : accounts) {
			if (Utils::toLowerUtf8(Utils::trim(account.login)) == trimmedLogin) return false;
		}
		return true;
	}
	void AccountManager::readFromFile() {
		std::ifstream fin(Constants::ACCOUNTS_FILE);
		if (!fin.is_open()) {
			Account admin;
			admin.login = "admin";
			admin.salt = Constants::ADMIN_SALT;
			admin.passwordHash = Utils::hashPassword("admin123", admin.salt);
			admin.role = Constants::ADMIN_ROLE;
			admin.access = 1;
			accounts.push_back(admin);
			writeToFile();
			return;
		}
		std::string line;
		bool adminExists = false;
		while (std::getline(fin, line)) {
			size_t pos = 0;
			std::vector<std::string> fields;
			while (pos < line.length()) {
				size_t next = line.find('|', pos);
				if (next == std::string::npos) next = line.length();
				fields.push_back(line.substr(pos, next - pos));
				pos = next + 1;
			}
			if (fields.size() != 5) continue;
			Account account;
			account.login = fields[0];
			account.passwordHash = fields[1];
			account.salt = fields[2];
			try {
				account.role = std::stoi(fields[3]);
				account.access = std::stoi(fields[4]);
			}
			catch (...) {
				continue;
			}
			if (!account.login.empty() && !account.passwordHash.empty() && !account.salt.empty()) {
				accounts.push_back(account);
				if (account.login == "admin") adminExists = true;
			}
		}
		if (!adminExists) {
			Account admin;
			admin.login = "admin";
			admin.salt = Constants::ADMIN_SALT;
			admin.passwordHash = Utils::hashPassword("admin123", admin.salt);
			admin.role = Constants::ADMIN_ROLE;
			admin.access = 1;
			accounts.push_back(admin);
			writeToFile();
		}
		if (fin.fail() && !fin.eof()) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка чтения файла учетных записей.\n";
			Utils::resetConsoleColor();
		}
		fin.close();
	}
	void AccountManager::writeToFile() const {
		std::ofstream fout(Constants::ACCOUNTS_FILE, std::ios::out | std::ios::trunc);
		if (!fout.is_open()) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка открытия файла учетных записей.\n";
			Utils::resetConsoleColor();
			return;
		}
		for (const auto& account : accounts) {
			fout << account.login << "|" << account.passwordHash << "|" << account.salt << "|"
				<< account.role << "|" << account.access << "\n";
		}
		fout.close();
	}
	void AccountManager::view() const {
		if (accounts.empty()) {
			Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
			std::cout << "\n\t\tУчетные записи отсутствуют.\n";
			Utils::resetConsoleColor();
			Utils::waitForKeyPress();
			return;
		}
		const size_t widths[] = { 5, 25, 20, 20 };
		const std::string headers[] = { "№", "Логин", "Роль", "Доступ" };
		Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
		std::cout << "\n\t\t---------------- Список учётных записей ----------------\n";
		std::cout << "~";
		for (size_t w : widths) std::cout << std::string(w, '-') << "-";
		std::cout << "~\n| ";
		for (size_t i = 0; i < 4; ++i) {
			Utils::printField(headers[i], widths[i]);
			std::cout << " | ";
		}
		std::cout << "\n|";
		for (size_t i = 0; i < 4; ++i) {
			std::cout << std::string(widths[i] + 2, '-') << "|";
		}
		std::cout << "\n";
		for (size_t i = 0; i < accounts.size(); ++i) {
			std::string role = accounts[i].role == Constants::ADMIN_ROLE ? "Администратор" : "Пользователь";
			std::string access = accounts[i].access == 1 ? "Подтверждён" : "Ожидает";
			std::cout << "| ";
			Utils::printField(std::to_string(i + 1), widths[0]);
			std::cout << " | ";
			Utils::printField(accounts[i].login, widths[1]);
			std::cout << " | ";
			Utils::printField(role, widths[2]);
			std::cout << " | ";
			Utils::printField(access, widths[3]);
			std::cout << " |\n";
			std::cout << "|";
			for (size_t j = 0; j < 4; ++j) {
				std::cout << std::string(widths[j] + 2, '-') << "|";
			}
			std::cout << "\n";
		}
		std::cout << "~";
		for (size_t w : widths) std::cout << std::string(w, '-') << "-";
		std::cout << "~\n";
		Utils::resetConsoleColor();
		Utils::waitForKeyPress();
	}
	void AccountManager::displayList() const {
		if (accounts.empty()) {
			Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
			std::cout << "\n\t\tУчетные записи отсутствуют.\n";
			Utils::resetConsoleColor();
			return;
		}
		const size_t widths[] = { 5, 25, 20, 20 };
		const std::string headers[] = { "№", "Логин", "Роль", "Доступ" };
		Utils::setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN);
		std::cout << "\n\t\t---------------- Список учётных записей ----------------\n";
		std::cout << "~";
		for (size_t w : widths) std::cout << std::string(w, '-') << "-";
		std::cout << "~\n| ";
		for (size_t i = 0; i < 4; ++i) {
			Utils::printField(headers[i], widths[i]);
			std::cout << " | ";
		}
		std::cout << "\n|";
		for (size_t i = 0; i < 4; ++i) {
			std::cout << std::string(widths[i] + 2, '-') << "|";
		}
		std::cout << "\n";
		for (size_t i = 0; i < accounts.size(); ++i) {
			std::string role = accounts[i].role == Constants::ADMIN_ROLE ? "Администратор" : "Пользователь";
			std::string access = accounts[i].access == 1 ? "Подтверждён" : "Ожидает";
			std::cout << "| ";
			Utils::printField(std::to_string(i + 1), widths[0]);
			std::cout << " | ";
			Utils::printField(accounts[i].login, widths[1]);
			std::cout << " | ";
			Utils::printField(role, widths[2]);
			std::cout << " | ";
			Utils::printField(access, widths[3]);
			std::cout << " |\n";
			std::cout << "|";
			for (size_t j = 0; j < 4; ++j) {
				std::cout << std::string(widths[j] + 2, '-') << "|";
			}
			std::cout << "\n";
		}
		std::cout << "~";
		for (size_t w : widths) std::cout << std::string(w, '-') << "-";
		std::cout << "~\n";
		Utils::resetConsoleColor();
	}
	void AccountManager::add() {
		std::string login = Utils::inputLogin("Введите логин: ");
		if (login.empty()) return;
		if (!isLoginUnique(login)) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: логин уже существует.\n";
			Utils::resetConsoleColor();
			return;
		}
		std::string password = Utils::inputPassword("Введите пароль: ");
		if (password.empty()) return;
		int role = Utils::safeInputInt("Введите роль (0 - пользователь, 1 - администратор): ", 0, 1);
		if (role == -1) return;
		Account account;
		account.login = login;
		account.salt = Utils::generateSalt();
		account.passwordHash = Utils::hashPassword(password, account.salt);
		account.role = role;
		account.access = 0;
		accounts.push_back(account);
		writeToFile();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Учетная запись успешно добавлена и ожидает подтверждения.\n";
		Utils::resetConsoleColor();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	void AccountManager::edit() {
		displayList();
		if (accounts.empty()) return;
		int index = Utils::safeInputInt("Введите номер учетной записи: ", 1, static_cast<int>(accounts.size()));
		if (index == -1) return;
		index -= 1;
		std::string password = Utils::inputPassword("Введите новый пароль: ");
		if (password.empty()) return;
		int role = Utils::safeInputInt("Введите новую роль (0 - пользователь, 1 - администратор): ", 0, 1);
		if (role == -1) return;
		accounts[index].salt = Utils::generateSalt();
		accounts[index].passwordHash = Utils::hashPassword(password, accounts[index].salt);
		accounts[index].role = role;
		writeToFile();
		Utils::setConsoleColor(FOREGROUND_GREEN);
		std::cout << "Учетная запись успешно обновлена.\n";
		Utils::resetConsoleColor();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	void AccountManager::remove(const std::string& current_login) {
		displayList();
		if (accounts.empty()) return;
		int index = Utils::safeInputInt("Введите номер учетной записи: ", 1, static_cast<int>(accounts.size()));
		if (index == -1) return;
		index -= 1;
		std::string selected_login = Utils::toLowerUtf8(Utils::trim(accounts[index].login));
		std::string curr_login = Utils::toLowerUtf8(Utils::trim(current_login));
		if (selected_login == curr_login) {
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Ошибка: вы не можете удалить собственную учетную запись.\n";
			Utils::resetConsoleColor();
			return;
		}
		if (Utils::inputYesNo("Вы уверены, что хотите удалить учетную запись " + accounts[index].login + "? (y/n): ")) {
			accounts.erase(accounts.begin() + index);
			writeToFile();
			Utils::setConsoleColor(FOREGROUND_GREEN);
			std::cout << "Учетная запись успешно удалена.\n";
			Utils::resetConsoleColor();
			std::this_thread::sleep_for(std::chrono::seconds(1));
		}
	}
	void AccountManager::manageAccess() {
		displayList();
		if (accounts.empty()) return;
		int index = Utils::safeInputInt("Введите номер учетной записи: ", 1, static_cast<int>(accounts.size()));
		if (index == -1) return;
		index -= 1;
		int access = Utils::safeInputInt("Действие (1 - подтвердить, 0 - удалить): ", 0, 1);
		if (access == -1) return;
		if (access == 0) {
			accounts.erase(accounts.begin() + index);
			Utils::setConsoleColor(FOREGROUND_GREEN);
			std::cout << "Учетная запись успешно удалена.\n";
			Utils::resetConsoleColor();
		}
		else {
			accounts[index].access = access;
			Utils::setConsoleColor(FOREGROUND_GREEN);
			std::cout << "Доступ успешно обновлён.\n";
			Utils::resetConsoleColor();
		}
		writeToFile();
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	Account AccountManager::login() const {
		int attempts = 0;
		while (attempts < Constants::MAX_ATTEMPTS) {
			std::string login = Utils::inputLogin("Логин: ");
			if (login.empty()) {
				Account invalid;
				invalid.role = -1;
				return invalid;
			}
			std::string password = Utils::inputPassword("Пароль: ");
			if (password.empty()) {
				Account invalid;
				invalid.role = -1;
				return invalid;
			}
			std::string lowerLogin = Utils::toLowerUtf8(login);
			for (const auto& acc : accounts) {
				if (Utils::toLowerUtf8(acc.login) == lowerLogin && acc.passwordHash == Utils::hashPassword(password, acc.salt) && acc.access == 1) {
					return acc;
				}
			}
			Utils::setConsoleColor(FOREGROUND_RED);
			std::cout << "Неверный логин или пароль.\n";
			Utils::resetConsoleColor();
			std::this_thread::sleep_for(std::chrono::seconds(2));
			attempts++;
		}
		std::cout << "Превышено количество попыток. Возврат в меню.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		Account invalid;
		invalid.role = -1;
		return invalid;
	}
	const std::vector<Account>& AccountManager::getAccounts() const { return accounts; }
}