#pragma once
#include "animal.h"

class Exotic final : public Animal {
public:
	Exotic(int id, std::string species, std::string name, int age, char gender, int procedure, float temperature);

	std::string type() const override { return "Экзотические животные"; }
	std::string describe() const override;
	const std::string& name() const noexcept { return name_; }
	double temperature() const noexcept { return temperature_; }

private:
	std::string name_;
	float temperature_;
};
