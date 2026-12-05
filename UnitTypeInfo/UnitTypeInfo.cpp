#include "UnitTypeInfo.h"
#include <stdexcept>

UnitTypeInfo::UnitTypeInfo(UnitType t, std::string name, int c, int h, int arm, int att)
    : type(t), typeName(std::move(name)), cost(c), baseHealth(h), baseArmor(arm), baseAttack(att) {}

const UnitTypeInfo& UnitTypeInfo::getInfo(UnitType type) {
    static const std::unordered_map<UnitType, UnitTypeInfo> registry = {
        {UnitType::Swordsman,   UnitTypeInfo(UnitType::Swordsman,   "Swordsman",   50, 100, 10, 20)},
        {UnitType::Spearman,    UnitTypeInfo(UnitType::Spearman,    "Spearman",    45,  90,  8, 18)},
        {UnitType::LightArcher, UnitTypeInfo(UnitType::LightArcher, "LightArcher", 60,  60,  5, 25)},
        {UnitType::HeavyArcher, UnitTypeInfo(UnitType::HeavyArcher, "HeavyArcher", 80,  80, 15, 20)},
        {UnitType::Cataphract,  UnitTypeInfo(UnitType::Cataphract,  "Cataphract",  120, 140, 20, 30)},
        {UnitType::HorseArcher, UnitTypeInfo(UnitType::HorseArcher, "HorseArcher", 100,  90, 10, 28)}
    };

    auto it = registry.find(type);
    if (it == registry.end()) {
        throw std::invalid_argument("Unknown UnitType");
    }
    return it->second;
}

UnitType UnitTypeInfo::parseType(const std::string& name) {
    if (name == "Swordsman")   return UnitType::Swordsman;
    if (name == "Spearman")    return UnitType::Spearman;
    if (name == "LightArcher") return UnitType::LightArcher;
    if (name == "HeavyArcher") return UnitType::HeavyArcher;
    if (name == "Cataphract")  return UnitType::Cataphract;
    if (name == "HorseArcher") return UnitType::HorseArcher;
    throw std::invalid_argument("Unknown unit type name: " + name);
}
