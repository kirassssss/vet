#include "pet.h" 
#include "cattle.h"
#include "exotic.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>
#include <windows.h>

void printByRef(const Animal& animal) {
    std::cout << '[' << animal.type() << "] " << animal.describe() << '\n';
}

//void printByValue(Animal animal) {
//    std::cout << animal.describe() << '\n';
//}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::vector<std::unique_ptr<Animal>> animals;
    animals.push_back(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 4));
    animals.push_back(std::make_unique<Cattle>(102, "Корова", "BY-4920", 4, 'F', 2));
    animals.push_back(std::make_unique<Exotic>(103, "Паук", "Питер", 1, 'M', 1, 26.0));

    std::sort(animals.begin(), animals.end(), [](const auto& a, const auto& b) {
        return a->species() < b->species();
        });

    for (const auto& animal : animals) {
        printByRef(*animal);
    }
}
