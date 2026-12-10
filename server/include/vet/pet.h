#pragma once
#include <string>

class Pet {
public:
	Pet(int id, std::string type, std::string name, int age, 
		char gender, int procedure);

	int id()		const noexcept { return id_; }
	const std::string& type()		const noexcept { return type_; }
	const std::string& name()		const noexcept { return name_; }
	int age()		const noexcept { return age_; }
	char gender()	const noexcept { return gender_; }
	int procedureTotal()	const noexcept { return procedureTotal_; }
	int procedureRemained()		const noexcept { return procedureRemained_; }

	bool makeProcedure();
	void addProcedure();

	std::string describe() const;
private:
	void validate() const;

	int id_;
	std::string type_;
	std::string name_;
	int age_;
	char gender_;
	int procedureTotal_ = 0;
	int procedureRemained_ = 0;
};