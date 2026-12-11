#pragma once
#include <stdexcept>
#include <string>
#include <utility>

class Owner {
public:
    Owner(int id, std::string fullName, std::string phone)
        : id_(id), fullName_(std::move(fullName)), phone_(std::move(phone)) {
        if (id_ <= 0) throw std::invalid_argument("ID владельца должен быть положительным");
        if (fullName_.empty()) throw std::invalid_argument("ФИО владельца не задано");
    }

    int id() const noexcept { return id_; }
    const std::string& fullName() const noexcept { return fullName_; }
    const std::string& phone() const noexcept { return phone_; }

private:
    int id_;
    std::string fullName_;
    std::string phone_;
};
