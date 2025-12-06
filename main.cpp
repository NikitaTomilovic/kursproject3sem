#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <memory>
#include <thread>
#include <chrono>
#include <random>
#include <regex>
#include <sstream>
#include <cctype>
#include <limits>
#include <windows.h>
#include <conio.h>
#include <map>
#define NOMINMAX
#include "application.h"
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	ElectronicsShop::Application app;
	app.run();
	return 0;
}