#include "dto.h"
#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include <stdexcept>

void to_json(nlohmann::json& j, const AnimalDto& d) {
    j = nlohmann::json{
        { "id", d.id },
        { "type", d.type },
        { "species", d.species },
        { "age", d.age },
        { "gender", d.gender },
        { "procedureTotal", d.procedureTotal },
        { "procedureRemained", d.procedureRemained }
    };
    if (d.name)          j["name"] = *d.name;
    if (d.tag)        j["tag"] = *d.tag;
    if (d.temperature) j["temperature"] = *d.temperature;
}

namespace {
    AnimalDto base_dto(const Animal& a, const std::string& typeStr) {
        AnimalDto dto;
        dto.id = a.id();
        dto.type = typeStr;
        dto.species = a.species();
        dto.age = a.age();
        dto.gender = std::string(1, a.gender());
        dto.procedureTotal = a.procedureTotal();
        dto.procedureRemained = a.procedureRemained();
        return dto;
    }

    AnimalDto to_dto(const Pet& pet) {
        auto dto = base_dto(pet, pet.type());
        dto.name = pet.name();
        return dto;
    }

    AnimalDto to_dto(const Cattle& cattle) {
        auto dto = base_dto(cattle, cattle.type());
        dto.tag = cattle.tag();
        return dto;
    }

    AnimalDto to_dto(const Exotic& exotic) {
        auto dto = base_dto(exotic, exotic.type());
        dto.name = exotic.name();
        dto.temperature = exotic.temperature();
        return dto;
    }
}

nlohmann::json to_json(const Animal& animal) {
    if (const auto* pet = dynamic_cast<const Pet*>(&animal))       return to_dto(*pet);
    if (const auto* cattle = dynamic_cast<const Cattle*>(&animal)) return to_dto(*cattle);
    if (const auto* exotic = dynamic_cast<const Exotic*>(&animal)) return to_dto(*exotic);
    throw std::invalid_argument("Неизвестный тип животного при сериализации");
}
