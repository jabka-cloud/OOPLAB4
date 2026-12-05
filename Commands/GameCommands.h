#pragma once
#include <string>
#include "ICommand.h"

class GameFacade;

class CreateUnitCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string unitType_;
    int x_, y_;
public:
    CreateUnitCommand(GameFacade& facade, std::string unitType, int x, int y);
    std::string execute() override;
    std::string getName() const override { return "CreateUnitCommand"; }
};

class MoveUnitCommand : public ICommand {
private:
    GameFacade& facade_;
    int unitId_, x_, y_;
public:
    MoveUnitCommand(GameFacade& facade, int unitId, int x, int y);
    std::string execute() override;
    std::string getName() const override { return "MoveUnitCommand"; }
};

class AttackCommand : public ICommand {
private:
    GameFacade& facade_;
    int attackerId_, targetId_;
public:
    AttackCommand(GameFacade& facade, int attackerId, int targetId);
    std::string execute() override;
    std::string getName() const override { return "AttackCommand"; }
};

class CollectResourceCommand : public ICommand {
private:
    GameFacade& facade_;
    int unitId_;
    std::string source_;
public:
    CollectResourceCommand(GameFacade& facade, int unitId, std::string source);
    std::string execute() override;
    std::string getName() const override { return "CollectResourceCommand"; }
};

class HealCommand : public ICommand {
private:
    GameFacade& facade_;
    int healerId_, targetId_;
public:
    HealCommand(GameFacade& facade, int healerId, int targetId);
    std::string execute() override;
    std::string getName() const override { return "HealCommand"; }
};

class BuildBuildingCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string buildingType_;
    int x_, y_;
public:
    BuildBuildingCommand(GameFacade& facade, std::string buildingType, int x, int y);
    std::string execute() override;
    std::string getName() const override { return "BuildBuildingCommand"; }
};

class ResearchCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string upgradeName_;
public:
    ResearchCommand(GameFacade& facade, std::string upgradeName);
    std::string execute() override;
    std::string getName() const override { return "ResearchCommand"; }
};

class DistributeResourcesCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string resourceType_;
    std::string target_;
    int amount_;
public:
    DistributeResourcesCommand(GameFacade& facade, std::string resourceType, std::string target, int amount);
    std::string execute() override;
    std::string getName() const override { return "DistributeResourcesCommand"; }
};

class ProduceUnitCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string unitType_;
    int buildingId_;
public:
    ProduceUnitCommand(GameFacade& facade, std::string unitType, int buildingId);
    std::string execute() override;
    std::string getName() const override { return "ProduceUnitCommand"; }
};

class StatsCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string filter_;
public:
    StatsCommand(GameFacade& facade, std::string filter = "");
    std::string execute() override;
    std::string getName() const override { return "StatsCommand"; }
};
class HelpCommand : public ICommand {
private:
    GameFacade& facade_;
public:
    explicit HelpCommand(GameFacade& facade);
    std::string execute() override;
    std::string getName() const override { return "HelpCommand"; }
};

class SetLoggerCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string loggerType_;
    std::string filename_;
public:
    SetLoggerCommand(GameFacade& facade, std::string loggerType, std::string filename = "game_log.json");
    std::string execute() override;
    std::string getName() const override { return "SetLoggerCommand"; }
};

class SetFormatCommand : public ICommand {
private:
    GameFacade& facade_;
    std::string formatType_;
public:
    SetFormatCommand(GameFacade& facade, std::string formatType);
    std::string execute() override;
    std::string getName() const override { return "SetFormatCommand"; }
};
