#pragma once
#include <string>

class IGameMediator {
public:
    virtual ~IGameMediator() = default;

    virtual std::string createUnit(const std::string& typeName, int x, int y) = 0;
    virtual std::string produceUnitFromBuilding(const std::string& typeName, int buildingId) = 0;
    virtual std::string moveUnit(int unitId, int newX, int newY) = 0;
    virtual std::string attackUnit(int attackerId, int targetId) = 0;
    virtual std::string collectResource(int unitId, const std::string& source) = 0;
    virtual std::string healTarget(int healerId, int targetId) = 0;
    virtual std::string buildStructure(const std::string& buildingType, int x, int y) = 0;
    virtual std::string researchUpgrade(const std::string& upgradeName) = 0;
    virtual std::string distributeResources(const std::string& resourceType, const std::string& target, int amount) = 0;
    virtual std::string getStats(const std::string& filter = "") const = 0;
};
