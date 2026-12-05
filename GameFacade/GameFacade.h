#pragma once
#include <string>
#include <memory>
#include <vector>
#include "GameMediator.h"
#include "Handlers.h"
#include "LoggingProxy.h"

class GameFacade {
private:
    std::shared_ptr<LoggingProxy> proxyLogger_;
    std::shared_ptr<ILogger> logger_;
    GameMediator mediator_;
    std::unique_ptr<Handler> chainHead_;

public:
    GameFacade(GameField& field,
               TerrainMap& map,
               Base& base,
               std::vector<std::unique_ptr<NeutralObject>>& objects);

    std::string processInput(std::string& input);

    std::string setLogger(const std::string& type, const std::string& filename = "game_log.json");
    std::string setFormat(const std::string& type);

    std::string createUnit(const std::string& typeName, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, const std::string& source);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& upgradeName);
    std::string distributeResources(const std::string& resourceType, const std::string& target, int amount);
    std::string produceUnit(const std::string& typeName, int buildingId);
    std::string getStats(const std::string& filter = "") const;
    std::string getHelp() const;
};
