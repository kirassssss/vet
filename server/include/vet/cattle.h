#pragma once
#include "animal.h"

class Cattle final : public Animal {
public:
	Cattle(int id, std::string species, std::string tag, int age, char gender, int procedure);

	std::string type() const override { return "Скот"; }
	std::string describe() const override;
	const std::string& tag() const noexcept { return tag_; }

private:
	std::string tag_;
};
