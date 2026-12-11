#pragma once
#include "i_animal_repository.h"
#include <map>
#include <memory>
#include <utility>
#include <vector>

class InMemoryAnimalRepository final : public IAnimalRepository {
public:
    std::vector<const Animal*> findAll() const override {
        std::vector<const Animal*> result;
        result.reserve(data_.size());
        for (const auto& entry : data_) {
            result.push_back(entry.second.get());
        }
        return result;
    }

    const Animal* findById(int id) const override {
        const auto it = data_.find(id);
        return it == data_.end() ? nullptr : it->second.get();
    }

    Animal* findById(int id) override {
        const auto it = data_.find(id);
        return it == data_.end() ? nullptr : it->second.get();
    }

    void save(std::unique_ptr<Animal> animal) override {
        const int id = animal->id();
        data_[id] = std::move(animal);
    }

    bool remove(int id) override {
        return data_.erase(id) > 0;
    }

private:
    std::map<int, std::unique_ptr<Animal>> data_;
};
