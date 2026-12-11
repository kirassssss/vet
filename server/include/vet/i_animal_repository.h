#pragma once
#include"animal.h"

#include<memory>
#include<string>
#include<vector>

class IAnimalRepository {
public:
	virtual ~IAnimalRepository() = default;

	virtual std::vector<const Animal*> findAll() const = 0;

	virtual const Animal* findById(int id) const = 0;
	virtual Animal* findById(int id) = 0;

	virtual void save(std::unique_ptr<Animal> animal) = 0;
	virtual bool remove(int id) = 0;
};