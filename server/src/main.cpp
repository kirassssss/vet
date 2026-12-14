#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include "in_memory_animal_repository.h"
#include "vet_service.h"
#include "vet_error.h"
#include <iostream>
#include <memory>
#include <windows.h>

void run() {
    InMemoryAnimalRepository repo;
    VetService service(repo);

    service.add(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 1));

    try {
        service.get(999);
    }
    catch (const VetError& e) {
        std::cout << '[' << e.code() << "] " << e.what() << '\n';
    }

    service.performProcedure(101);
    try {
        service.performProcedure(101);
    }
    catch (const VetError& e) {
        std::cout << '[' << e.code() << "] " << e.what() << '\n';
    }

    throw ValidationError("age", "Возраст должен быть от 0 до 150");
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    try {
        run();
        std::cin.get();
        return 0;
    }
    catch (const VetError& e) {
        std::cerr << '[' << e.code() << "] " << e.what() << '\n';
        std::cin.get();
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "[INTERNAL] " << e.what() << '\n';
        std::cin.get();
        return 2;
    }
}
