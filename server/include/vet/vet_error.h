#pragma once
#include <stdexcept>
#include <string>
#include <utility>

class VetError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
    [[nodiscard]] virtual std::string code() const = 0;
};

class ValidationError final : public VetError {
public:
    ValidationError(std::string field, const std::string& message)
        : VetError(message), field_(std::move(field)) {
    }

    [[nodiscard]] std::string code() const override { return "VALIDATION"; }
    const std::string& field() const noexcept { return field_; }

private:
    std::string field_;
};

class NotFoundError final : public VetError {
public:
    explicit NotFoundError(int id)
        : VetError("Животное не найдено: " + std::to_string(id)) {
    }

    [[nodiscard]] std::string code() const override { return "NOT_FOUND"; }
};

class ConflictError final : public VetError {
public:
    using VetError::VetError;
    [[nodiscard]] std::string code() const override { return "CONFLICT"; }
};
