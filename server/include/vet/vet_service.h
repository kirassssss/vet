#pragma once
#include "i_animal_repository.h"
#include "vet_error.h"
#include <memory>
#include <string>
#include <utility>
#include <vector>

class VetService {
public:
    explicit VetService(IAnimalRepository& repo) : repo_(repo) {}

    std::vector<const Animal*> catalogue() const {
        return repo_.findAll();
    }

    void add(std::unique_ptr<Animal> animal) {
        repo_.save(std::move(animal));
    }

    const Animal& get(int id) const {
        const auto* animal = repo_.findById(id);
        if (!animal) throw NotFoundError(id);
        return *animal;
    }

    Animal& getMutable(int id) {
        auto* animal = repo_.findById(id);
        if (!animal) throw NotFoundError(id);
        return *animal;
    }

    void performProcedure(int id) {
        auto& animal = getMutable(id);
        if (!animal.makeProcedure()) {
            throw ConflictError("Не осталось назначенных процедур для ID: " + std::to_string(id));
        }
    }

    bool remove(int id) {
        return repo_.remove(id);
    }

private:
    IAnimalRepository& repo_;
};
