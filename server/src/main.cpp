#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include "in_memory_animal_repository.h"
#include "vet_service.h"
#include "owner.h"
#include "reception.h"
#include "log_file.h"
#include <iostream>
#include <memory>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);

    InMemoryAnimalRepository repo;
    VetService service(repo);
    service.add(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 4));
    service.add(std::make_unique<Cattle>(102, "Корова", "BY-4920", 4, 'F', 2));

    auto owner = std::make_shared<Owner>(1, "Иванов Иван", "+375291112233");
    auto petForVisit = std::make_shared<Pet>(103, "Паук", "Питер", 1, 'M', 1);

    {
        Reception visit(owner, petForVisit, "2026-12-15");
        std::cout << "use_count владельца при активном приёме: " << owner.use_count() << '\n';

        LogFile log("clinic.log");
        if (auto lockedOwner = visit.owner()) {
            log.write("Приём " + visit.date() + ": владелец " + lockedOwner->fullName() +
                ", пациент: " + visit.animal().describe());
        }
    }

    owner.reset();
    std::cout << "use_count после удаления владельца: " << owner.use_count() << '\n';

}
