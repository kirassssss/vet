#include "pet.h"
#include <stdexcept>
#include <utility>

Pet::Pet(int id, std::string species, std::string name, int age, char gender, int procedure)
	: Animal(id, std::move(species), age, gender, procedure),
	name_(std::move(name)) {
	if (name_.empty()) throw std::invalid_argument("Кличка питомца не задана");
}

std::string Pet::describe() const {
	return species_ + " по кличке " + name_ + ", возраст: " + std::to_string(age_) +
		", пол: " + std::string(1, gender_) +
		" (осталось " + std::to_string(procedureRemained_) + " из " + std::to_string(procedureTotal_) + " процедур)";
}

bool operator==(const Pet& a, const Pet& b) {
    return a.species() == b.species()
        && a.name() == b.name()
        && a.age() == b.age();
}

std::strong_ordering operator<=>(const Pet& a, const Pet& b) {
    if (auto cmp = a.species() <=> b.species(); cmp != 0) return cmp;
    if (auto cmp = a.name() <=> b.name(); cmp != 0) return cmp;
    return a.age() <=> b.age();
}

std::ostream& operator<<(std::ostream& out, const Pet& pet) {
    return out << pet.species() << " «" << pet.name() << "» (" << pet.age() << " лет)";
}
