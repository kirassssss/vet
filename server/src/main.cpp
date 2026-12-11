#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include "in_memory_animal_repository.h"
#include "fake_animal_repository.h"
#include "vet_service.h"
#include <iostream>
#include <memory>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);

    InMemoryAnimalRepository realRepo;
    VetService service(realRepo);

    service.add(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 4));
    service.add(std::make_unique<Cattle>(102, "Корова", "BY-4920", 4, 'F', 2));
    service.add(std::make_unique<Exotic>(103, "Паук", "Питер", 1, 'M', 1, 26.0f));

    std::cout << "Каталог\n";
    for (const auto* animal : service.catalogue()) {
        std::cout << '[' << animal->type() << "] " << animal->describe() << '\n';
    }

    service.getMutable(101).makeProcedure();
    std::cout << "\nКаталог псосле процедуры:\n" << service.get(101).describe() << '\n';

    FakeAnimalRepository fakeRepo;
    VetService testService(fakeRepo);
    testService.add(std::make_unique<Pet>(201, "Собака", "Стрелка", 6, 'F', 5));

    std::cout << "\nFake каталог\n";
    std::cout << "Вызовов save(): " << fakeRepo.saved() << '\n';

    std::cin.get();
}
