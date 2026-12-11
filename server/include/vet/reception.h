#pragma once
#include "animal.h"
#include "owner.h"
#include <memory>
#include <string>
#include <utility>

class Reception {
public:
    Reception(std::shared_ptr<Owner> owner, std::shared_ptr<Animal> animal, std::string date)
        : owner_(std::move(owner)), animal_(std::move(animal)), date_(std::move(date)) {
    }

    std::shared_ptr<Owner> owner() const { return owner_.lock(); }
    const Animal& animal() const { return *animal_; }
    const std::string& date() const noexcept { return date_; }

private:
    std::weak_ptr<Owner> owner_;
    std::shared_ptr<Animal> animal_;
    std::string date_;
};
