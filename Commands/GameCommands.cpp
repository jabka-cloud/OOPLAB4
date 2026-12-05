#include "GameCommands.h"
#include "GameFacade.h"

CreateUnitCommand::CreateUnitCommand(GameFacade& facade, std::string unitType, int x, int y)
    : facade_(facade), unitType_(std::move(unitType)), x_(x), y_(y) {}
std::string CreateUnitCommand::execute() {
    return facade_.createUnit(unitType_, x_, y_);
}

MoveUnitCommand::MoveUnitCommand(GameFacade& facade, int unitId, int x, int y)
    : facade_(facade), unitId_(unitId), x_(x), y_(y) {}
std::string MoveUnitCommand::execute() {
    return facade_.moveUnit(unitId_, x_, y_);
}

AttackCommand::AttackCommand(GameFacade& facade, int attackerId, int targetId)
    : facade_(facade), attackerId_(attackerId), targetId_(targetId) {}
std::string AttackCommand::execute() {
    return facade_.attack(attackerId_, targetId_);
}

CollectResourceCommand::CollectResourceCommand(GameFacade& facade, int unitId, std::string source)
    : facade_(facade), unitId_(unitId), source_(std::move(source)) {}
std::string CollectResourceCommand::execute() {
    return facade_.collectResource(unitId_, source_);
}

HealCommand::HealCommand(GameFacade& facade, int healerId, int targetId)
    : facade_(facade), healerId_(healerId), targetId_(targetId) {}
std::string HealCommand::execute() {
    return facade_.heal(healerId_, targetId_);
}

BuildBuildingCommand::BuildBuildingCommand(GameFacade& facade, std::string buildingType, int x, int y)
    : facade_(facade), buildingType_(std::move(buildingType)), x_(x), y_(y) {}
std::string BuildBuildingCommand::execute() {
    return facade_.buildBuilding(buildingType_, x_, y_);
}

ResearchCommand::ResearchCommand(GameFacade& facade, std::string upgradeName)
    : facade_(facade), upgradeName_(std::move(upgradeName)) {}
std::string ResearchCommand::execute() {
    return facade_.research(upgradeName_);
}

DistributeResourcesCommand::DistributeResourcesCommand(GameFacade& facade, std::string resourceType, std::string target, int amount)
    : facade_(facade), resourceType_(std::move(resourceType)), target_(std::move(target)), amount_(amount) {}
std::string DistributeResourcesCommand::execute() {
    return facade_.distributeResources(resourceType_, target_, amount_);
}

ProduceUnitCommand::ProduceUnitCommand(GameFacade& facade, std::string unitType, int buildingId)
    : facade_(facade), unitType_(std::move(unitType)), buildingId_(buildingId) {}
std::string ProduceUnitCommand::execute() {
    return facade_.produceUnit(unitType_, buildingId_);
}

StatsCommand::StatsCommand(GameFacade& facade, std::string filter)
    : facade_(facade), filter_(std::move(filter)) {}
std::string StatsCommand::execute() {
    return facade_.getStats(filter_);
}

HelpCommand::HelpCommand(GameFacade& facade) : facade_(facade) {}

std::string HelpCommand::execute() {
    return facade_.getHelp();
}
SetLoggerCommand::SetLoggerCommand(GameFacade& facade, std::string loggerType, std::string filename)
    : facade_(facade), loggerType_(std::move(loggerType)), filename_(std::move(filename)) {}
std::string SetLoggerCommand::execute() {
    return facade_.setLogger(loggerType_, filename_);
}

SetFormatCommand::SetFormatCommand(GameFacade& facade, std::string formatType)
    : facade_(facade), formatType_(std::move(formatType)) {}
std::string SetFormatCommand::execute() {
    return facade_.setFormat(formatType_);
}
