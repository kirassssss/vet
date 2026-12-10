#include "pet.h"
#include <iostream>
#include<vector>
#include <windows.h>

int main() {
	SetConsoleOutputCP(CP_UTF8);

	std::vector<Pet> pets;
	pets.emplace_back(101, "Кот", "Кокос", 3, 'M', 4);
	pets.emplace_back(102, "Черепаха", "Донателло", 17, 'M', 2);
	pets.emplace_back(103, "Собака", "Стрелка", 6, 'F', 5);
	pets.emplace_back(104, "Паук", "Питер", 1, 'M', 1);
	pets.emplace_back(105, "Попугай", "Изабелла", 2, 'F', 3);

	for (const auto& pet : pets)
		std::cout << pet.describe() << '\n';

	try {
		Pet invalid(106, "Без клички", "", 1, 'М', 5);
	}
	catch (const std::invalid_argument& e) {
		std::cout << "Ожидаемая ошибка: " << e.what() << '\n';
	}

	std::cin.get();
}

