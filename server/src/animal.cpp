#include "animal.h"

#include <stdexcept>
#include <utility>

Animal::Animal(int id, std::string species, int age, char gender, int procedure)
	: id_(id),
	species_(std::move(species)),
	age_(age),
	gender_(gender),
	procedureTotal_(procedure),
	procedureRemained_(procedure) {
	validate();
}

void Animal::validate() const {
	if (id_ <= 0) throw std::invalid_argument("ID должен быть положительным");
	if (species_.empty()) throw std::invalid_argument("Вид животного не задан");
	if (age_ < 0 || age_ > 150) throw std::invalid_argument("Некорректный возраст");
	if (!(gender_ == 'm' || gender_ == 'M' || gender_ == 'f' || gender_ == 'F'))
		throw std::invalid_argument("Пол может быть M или F");
	if (procedureTotal_ < 1) throw std::invalid_argument("Количество процедур должно быть не меньше 1");
}

bool Animal::makeProcedure() {
	if (procedureRemained_ == 0) return false;
	--procedureRemained_;
	return true;
}

void Animal::addProcedure() {
	++procedureTotal_;
	++procedureRemained_;
}
