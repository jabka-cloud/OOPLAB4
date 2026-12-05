#pragma once
#include <memory>
#include <string>
#include <vector>
#include "IGameMediator.h"
#include "GameField.h"
#include "TerrainMap.h"
#include "Base.h"
#include "NeutralObject.h"
#include "InfantryFactory.h"
#include "ArcherFactory.h"
#include "CavalryFactory.h"

class GameMediator : public IGameMediator {
private:
    GameField& field_;
    TerrainMap& terrainMap_;
    Base& base_;
    std::vector<std::unique_ptr<NeutralObject>>& neutralObjects_;

    InfantryFactory infantryFactory_;
    ArcherFactory archerFactory_;
    CavalryFactory cavalryFactory_;

    UnitType resolveUnitType(const std::string& typeName) const;
    const UnitFactory& selectFactory(UnitType type) const;
    NeutralObject* findNeutralAt(int x, int y) const;
    std::string applyNeutralInteraction(Unit& unit, NeutralObject& obj);

public:
    GameMediator(GameField& field,
                 TerrainMap& map,
                 Base& base,
                 std::vector<std::unique_ptr<NeutralObject>>& objects);

    std::string createUnit(const std::string& typeName, int x, int y) override;
    std::string produceUnitFromBuilding(const std::string& typeName, int buildingId) override;
    std::string moveUnit(int unitId, int newX, int newY) override;
    std::string attackUnit(int attackerId, int targetId) override;
    std::string collectResource(int unitId, const std::string& source) override;
    std::string healTarget(int healerId, int targetId) override;
    std::string buildStructure(const std::string& buildingType, int x, int y) override;
    std::string researchUpgrade(const std::string& upgradeName) override;
    std::string distributeResources(const std::string& resourceType, const std::string& target, int amount) override;
    std::string getStats(const std::string& filter = "") const override;
};
