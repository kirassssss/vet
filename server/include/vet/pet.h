#pragma once
#include "animal.h"
#include <compare>
#include <ostream>

class Pet final : public Animal {
public:
	Pet(int id, std::string species, std::string name, int age, char gender, int procedure);

	std::string type() const override { return "Домашние животные"; }
	std::string describe() const override;
	const std::string& name() const noexcept { return name_; }

private:
	std::string name_;
};

bool operator==(const Pet& a, const Pet& b);
std::strong_ordering operator<=>(const Pet& a, const Pet& b);
std::ostream& operator<<(std::ostream& out, const Pet& pet);

