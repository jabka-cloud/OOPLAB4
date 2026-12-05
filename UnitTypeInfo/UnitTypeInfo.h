#pragma once
#include <string>
#include <unordered_map>
#include "UnitFactory.h"

class UnitTypeInfo {
private:
    UnitType type;
    std::string typeName;
    int cost;
    int baseHealth;
    int baseArmor;
    int baseAttack;

    UnitTypeInfo(UnitType t, std::string name, int c, int h, int arm, int att);

public:
    static const UnitTypeInfo& getInfo(UnitType type);
    static UnitType parseType(const std::string& name); // пригодится для команд №3

    UnitType getType() const { return type; }
    const std::string& getTypeName() const { return typeName; }
    int getCost() const { return cost; }
    int getBaseHealth() const { return baseHealth; }
    int getBaseArmor() const { return baseArmor; }
    int getBaseAttack() const { return baseAttack; }
};
