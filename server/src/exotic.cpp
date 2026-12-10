#include "exotic.h"
#include <stdexcept>
#include <utility>

Exotic::Exotic(int id, std::string species, std::string name, int age, char gender, int procedure, float temperature)
	: Animal(id, std::move(species), age, gender, procedure),
	name_(std::move(name)),
	temperature_(temperature) {
	if (name_.empty()) throw std::invalid_argument("Кличка не задана");
	if (temperature_ < 5.0f || temperature_ > 45.0f)
		throw std::invalid_argument("Температура содержания вне диапазона 5..45 °C");
}

std::string Exotic::describe() const {
	return species_ + " по кличке " + name_ + " (температура содержания: " + std::to_string(static_cast<int>(temperature_)) + "°C), возраст: " +
		std::to_string(age_) + ", пол: " + std::string(1, gender_) +
		" (осталось " + std::to_string(procedureRemained_) + " из " + std::to_string(procedureTotal_) + " процедур)";
}
