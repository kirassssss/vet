#include "Cattle.h"
#include <stdexcept>
#include <utility>

Cattle::Cattle(int id, std::string species, std::string tag, int age, char gender, int procedure)
	: Animal(id, std::move(species), age, gender, procedure),
	tag_(std::move(tag)) {
	if (tag_.empty()) throw std::invalid_argument("Номер бирки не задан");
}

std::string Cattle::describe() const {
	return species_ + " #" + tag_ + ", возраст: " + std::to_string(age_) +
		", пол: " + std::string(1, gender_) +
		" (осталось " + std::to_string(procedureRemained_) + " из " + std::to_string(procedureTotal_) + " процедур)";
}
