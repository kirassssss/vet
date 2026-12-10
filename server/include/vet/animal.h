#pragma once
#include <string>

class Animal {
public:
	virtual ~Animal() = default;

	virtual std::string type() const = 0;
	virtual std::string describe() const = 0;


	const int& id()		const noexcept { return id_; }
	const std::string& species() const noexcept { return species_; }
	int age()					const noexcept { return age_; }
	char gender()				const noexcept { return gender_; }
	int procedureTotal()		const noexcept { return procedureTotal_; }
	int procedureRemained()		const noexcept { return procedureRemained_; }

	bool makeProcedure();
	void addProcedure();

protected:
	Animal(int id, std::string species, int age, char gender, int procedure);

	int id_;
	std::string species_;
	int age_;
	char gender_;
	int procedureTotal_ = 0;
	int procedureRemained_ = 0;

private:
	void validate() const;
};
