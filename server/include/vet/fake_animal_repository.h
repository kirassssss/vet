#pragma once
#include "i_animal_repository.h"
#include <memory>
#include <utility>
#include <vector>

class FakeAnimalRepository final : public IAnimalRepository {
public:
    std::vector<const Animal*> findAll() const override {
        std::vector<const Animal*> result;
        for (const auto& animal : animals_) {
            result.push_back(animal.get());
        }
        return result;
    }

    const Animal* findById(int) const override {
        return nullptr;
    }

    Animal* findById(int) override {
        return nullptr;
    }

    void save(std::unique_ptr<Animal> animal) override {
        ++saved_;
        animals_.push_back(std::move(animal));
    }

    bool remove(int) override {
        return false;
    }

    int saved() const noexcept { return saved_; }

private:
    std::vector<std::unique_ptr<Animal>> animals_;
    int saved_ = 0;
};
