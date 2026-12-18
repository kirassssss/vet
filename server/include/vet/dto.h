#pragma once
#include "animal.h"
#include <nlohmann/json.hpp>
#include <optional>
#include <string>

struct AnimalDto {
    int id = 0;
    std::string type;
    std::string species;
    int age = 0;
    std::string gender;
    int procedureTotal = 0;
    int procedureRemained = 0;

    std::optional<std::string> name;
    std::optional<std::string> tag;
    std::optional<float> temperature;
};

void to_json(nlohmann::json& j, const AnimalDto& d);
nlohmann::json to_json(const Animal& animal);
