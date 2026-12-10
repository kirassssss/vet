#include "pet.h"

#include<stdexcept>
#include<utility>
#include<string>

using namespace std;

Pet::Pet(int id, std::string type, std::string name, int age,
	char gender, int procedure)
	:id_(id),
	type_(std::move(type)),
	name_(std::move(name)),
	age_(age),
	gender_(gender),
	procedureTotal_(procedure), procedureRemained_(procedure){
	validate();
}

void Pet::validate() const {
	if (type_.empty())	throw std::invalid_argument("Вид животного не задан");
	if (name_.empty())	throw std::invalid_argument("Кличка не задана");
	if (age_ < 0 || age_ > 25)	throw std::invalid_argument("Возраст должен быть от 0 до 25");
	if (!(gender_ == 'm' || gender_ == 'M' || gender_ == 'f' || gender_ == 'F'))	
		throw std::invalid_argument("Пол может быть M или F");
}

bool Pet::makeProcedure() {
	if (procedureRemained_ == 0) return false;
	--procedureRemained_;
	return true;
}

void Pet::addProcedure() {
	++procedureTotal_;
	++procedureRemained_;
}


std::string Pet::describe() const {
	return type_ + " по кличке " + name_ + ", возрастом: "
		+ std::to_string(age_) + ", пол: " + std::string(1, gender_) 
		+ " (осталось " + std::to_string(procedureRemained_) + " из "
		+ std::to_string(procedureTotal_) + " процедур)";
}