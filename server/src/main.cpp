#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include "owner.h"
#include "repository.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <numeric>
#include <ranges>
#include <vector>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);

    Repository<Pet> petsRepo;
    petsRepo.save(Pet(101, "Кот", "Кокос", 3, 'M', 4));
    petsRepo.save(Pet(102, "Собака", "Стрелка", 6, 'F', 5));

    Repository<Owner> ownersRepo;
    ownersRepo.save(Owner(1, "Иванов Иван", "+375291112233"));

    std::cout << "Repository<Pet> и оператор <<\n";
    for (const auto& pet : petsRepo.all()) {
        std::cout << pet << '\n';
    }

    Pet p1(101, "Кот", "Кокос", 3, 'M', 4);
    Pet p2(102, "Собака", "Стрелка", 6, 'F', 5);
    std::cout << "\nСравнение (p1 < p2): " << std::boolalpha << (p1 < p2) << '\n';

    using AnimalPtr = std::unique_ptr<Animal>;
    std::vector<AnimalPtr> catalog;
    catalog.push_back(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 4));
    catalog.push_back(std::make_unique<Cattle>(102, "Корова", "BY-4920", 4, 'F', 2));
    catalog.push_back(std::make_unique<Exotic>(103, "Паук", "Питер", 1, 'M', 1, 26.0f));
    catalog[2]->makeProcedure(); 

    auto activeSpecies = catalog
        | std::views::filter([](const AnimalPtr& a) { return a->procedureRemained() > 0; })
        | std::views::transform([](const AnimalPtr& a) { return a->species(); });

    std::cout << "\nЖивотные с оставшимися процедурами (std::ranges)\n";
    for (const auto& species : activeSpecies) {
        std::cout << species << '\n';
    }

    const int totalProcedures = std::accumulate(catalog.begin(), catalog.end(), 0,
        [](int sum, const AnimalPtr& a) { return sum + a->procedureRemained(); });
    std::cout << "Всего осталось процедур по клинике: " << totalProcedures << '\n';

    std::cin.get();
}
