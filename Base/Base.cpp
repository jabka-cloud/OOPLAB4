#include "Base.h"
#include "UnitTypeInfo.h"
#include <iostream>

Base::Base(int startHealth, int startGold, int startDefense, int startX, int startY,
           size_t unitLimit, int startWood)
    : health(startHealth), maxUnits(unitLimit), defenseLevel(startDefense),
      gold(startGold), wood(startWood), position(startX, startY) {}

void Base::registerUnit(Unit& unit) {
    if (unit.isAlive() && trackedUnitIds.insert(unit.getId()).second) {
        unit.subscribe(this);
        unit.notify(UnitEvent::Created);
    }
}

std::unique_ptr<Unit> Base::produceUnit(const UnitFactory& factory, UnitType type, int x, int y) {
    if (trackedUnitIds.size() >= maxUnits) {
        return nullptr;
    }
    const auto& info = UnitTypeInfo::getInfo(type);
    if (gold < info.getCost()) {
        return nullptr;
    }

    std::unique_ptr<Unit> newUnit = factory.createUnit(type);
    if (!newUnit) {
        return nullptr;
    }

    gold -= info.getCost();
    newUnit->setCoordinates(x, y);
    return newUnit;
}

void Base::onUnitEvent(const Unit& unit, UnitEvent event) {
    switch (event) {
        case UnitEvent::Created:
            std::cout << "[Base] Юнит #" << unit.getId() << " (" << unit.getName() << ") принят на учет.\n";
            break;
        case UnitEvent::Damaged:
            std::cout << "[Base] Юнит #" << unit.getId() << " получил урон (HP: " << unit.getHealthValue() << ").\n";
            break;
        case UnitEvent::Healed:
            std::cout << "[Base] Юнит #" << unit.getId() << " восстановлен (HP: " << unit.getHealthValue() << ").\n";
            break;
        case UnitEvent::Died:
            if (trackedUnitIds.erase(unit.getId()) > 0) {
                std::cout << "[Base] Юнит #" << unit.getId() << " погиб, лимит освобожден.\n";
            }
            break;
    }
}

bool Base::hasBuildingAt(int x, int y) const {
    for (const auto& b : buildings) {
        if (b.pos.x == x && b.pos.y == y) return true;
    }
    return false;
}

const Building* Base::getBuildingById(int id) const {
    for (const auto& b : buildings) {
        if (b.id == id) return &b;
    }
    return nullptr;
}

Building* Base::getBuildingById(int id) {
    for (auto& b : buildings) {
        if (b.id == id) return &b;
    }
    return nullptr;
}

int Base::getBuildingCost(const std::string& buildingType) const {
    if (buildingType == "barracks") return 60;
    if (buildingType == "archery")  return 70;
    if (buildingType == "stable")   return 85;
    return 60;
}

int Base::getResearchCost(const std::string& upgradeName) const {
    if (upgradeName == "attack_upgrade" || upgradeName == "sharpen_blades") return 80;
    if (upgradeName == "armor_upgrade"  || upgradeName == "reinforced_armor") return 80;
    return -1;
}

int Base::buildStructure(const std::string& buildingType, int x, int y) {
    int cost = getBuildingCost(buildingType);
    if (cost < 0 || gold < cost || hasBuildingAt(x, y)) {
        return -1;
    }
    gold -= cost;
    int id = nextBuildingId++;
    buildings.push_back({id, buildingType, Position(x, y), 0, 0});
    return id;
}

bool Base::isResearched(const std::string& upgradeName) const {
    return completedResearches.find(upgradeName) != completedResearches.end();
}

bool Base::researchUpgrade(const std::string& upgradeName) {
    int cost = getResearchCost(upgradeName);
    if (cost < 0 || gold < cost || isResearched(upgradeName)) {
        return false;
    }
    gold -= cost;
    completedResearches.insert(upgradeName);
    return true;
}

bool Base::distributeResource(const std::string& resourceType, const std::string& target, int amount) {
    if (amount <= 0) return false;

    Building* targetBuilding = nullptr;
    for (auto& b : buildings) {
        if (b.type == target || std::to_string(b.id) == target) {
            targetBuilding = &b;
            break;
        }
    }
    if (!targetBuilding) return false;

    if (resourceType == "wood") {
        if (wood < amount) return false;
        wood -= amount;
        targetBuilding->allocatedWood += amount;
        return true;
    }
    if (resourceType == "gold") {
        if (gold < amount) return false;
        gold -= amount;
        targetBuilding->allocatedGold += amount;
        return true;
    }
    return false;
}

void Base::addGold(int amount) {
    if (amount > 0) gold += amount;
}

void Base::addWood(int amount) {
    if (amount > 0) wood += amount;
}

std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << "Base (pos=(" << base.getPosition().x << "," << base.getPosition().y << ")"
       << ", HP=" << base.getHealth()
       << ", Gold=" << base.getGold()
       << ", Wood=" << base.getWood()
       << ", Units=" << base.getActiveUnitCount() << "/" << base.getMaxUnits() << ")";
    return os;
}
