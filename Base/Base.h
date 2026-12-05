#pragma once
#include <memory>
#include <string>
#include <vector>
#include <unordered_set>
#include <iostream>
#include "Unit.h"
#include "UnitFactory.h"
#include "IObserver.h"
struct Building {
    int id;
    std::string type;
    Position pos;
    int allocatedWood = 0;
    int allocatedGold = 0;
};

class Base : public IObserver {
private:
    int health;
    size_t maxUnits;
    int defenseLevel;
    int gold;
    int wood;
    int nextBuildingId = 1;

    std::unordered_set<int> trackedUnitIds;
    std::vector<Building> buildings;
    std::unordered_set<std::string> completedResearches;
    Position position;

public:
    Base(int startHealth, int startGold, int startDefense, int startX, int startY,
         size_t unitLimit = 20, int startWood = 200);
    ~Base() override = default;

    void onUnitEvent(const Unit& unit, UnitEvent event) override;
    void registerUnit(Unit& unit);

    std::unique_ptr<Unit> produceUnit(const UnitFactory& factory, UnitType type, int x, int y);

    int buildStructure(const std::string& buildingType, int x, int y);
    bool hasBuildingAt(int x, int y) const;
    const Building* getBuildingById(int id) const;
    Building* getBuildingById(int id);

    bool researchUpgrade(const std::string& upgradeName);
    bool isResearched(const std::string& upgradeName) const;

    bool distributeResource(const std::string& resourceType, const std::string& target, int amount);
    void addGold(int amount);
    void addWood(int amount);

    int getGold() const { return gold; }
    int getWood() const { return wood; }
    int getHealth() const { return health; }
    int getDefenseLevel() const { return defenseLevel; }
    int getBuildingCost(const std::string& buildingType) const;
    int getResearchCost(const std::string& upgradeName) const;
    size_t getMaxUnits() const { return maxUnits; }
    size_t getActiveUnitCount() const { return trackedUnitIds.size(); }
    const Position& getPosition() const { return position; }
    const std::vector<Building>& getBuildings() const { return buildings; }
    const std::unordered_set<std::string>& getResearches() const { return completedResearches; }
};

std::ostream& operator<<(std::ostream& os, const Base& base);
