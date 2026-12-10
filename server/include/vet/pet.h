#pragma once
#include "animal.h"

class Pet final : public Animal {
public:
	Pet(int id, std::string species, std::string name, int age, char gender, int procedure);

	std::string type() const override { return "Домашние животные"; }
	std::string describe() const override;
	const std::string& name() const noexcept { return name_; }

private:
	std::string name_;
};
