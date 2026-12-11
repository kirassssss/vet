#pragma once
#include "i_animal_repository.h"
#include <memory>
#include <stdexcept>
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
        if (!animal) throw std::runtime_error("Не найдено животное с ID: " + std::to_string(id));
        return *animal;
    }

    Animal& getMutable(int id) {
        auto* animal = repo_.findById(id);
        if (!animal) throw std::runtime_error("Не найдено животное с ID: " + std::to_string(id));
        return *animal;
    }

    bool remove(int id) {
        return repo_.remove(id);
    }

private:
    IAnimalRepository& repo_;
};
