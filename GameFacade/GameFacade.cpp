#include "GameFacade.h"
#include "Formatters.h"
#include "Loggers.h"
#include <sstream>

GameFacade::GameFacade(GameField& field,
                       TerrainMap& map,
                       Base& base,
                       std::vector<std::unique_ptr<NeutralObject>>& objects)
    : proxyLogger_(std::make_shared<LoggingProxy>(
          std::make_unique<ConsoleLogger>(std::make_shared<TextFormatter>()),
          std::make_shared<TextFormatter>())),
      logger_(proxyLogger_),
      mediator_(field, map, base, objects) {

    auto createH = std::make_unique<CreateHandler>(*this);
    auto moveH = std::make_unique<MoveHandler>(*this);
    auto attackH = std::make_unique<AttackHandler>(*this);
    auto collectH = std::make_unique<CollectHandler>(*this);
    auto healH = std::make_unique<HealHandler>(*this);
    auto buildH = std::make_unique<BuildHandler>(*this);
    auto researchH = std::make_unique<ResearchHandler>(*this);
    auto produceH = std::make_unique<ProduceHandler>(*this);
    auto distH = std::make_unique<DistributeHandler>(*this);
    auto statsH = std::make_unique<StatsHandler>(*this);
    auto setLogH = std::make_unique<SetLoggerHandler>(*this);
    auto setFmtH = std::make_unique<SetFormatHandler>(*this);
    auto helpH = std::make_unique<HelpHandler>(*this);

    createH->setNext(std::move(moveH))
           ->setNext(std::move(attackH))
           ->setNext(std::move(collectH))
           ->setNext(std::move(healH))
           ->setNext(std::move(buildH))
           ->setNext(std::move(researchH))
           ->setNext(std::move(produceH))
           ->setNext(std::move(distH))
           ->setNext(std::move(statsH))
           ->setNext(std::move(setLogH))
           ->setNext(std::move(setFmtH))
           ->setNext(std::move(helpH));

    chainHead_ = std::move(createH);
}

std::string GameFacade::processInput(std::string& input) {
    if (logger_) {
        logger_->log(LogEvent("INFO", "USER", input));
    }
    if (!chainHead_) {
        return "[ERROR] Цепочка обработчиков не инициализирована.";
    }
    return chainHead_->handle(input);
}

std::string GameFacade::setLogger(const std::string& type, const std::string& filename) {
    if (!proxyLogger_ || !proxyLogger_->setLoggerFromString(type, filename)) {
        return "[ERROR] Не удалось переключить логгер на '" + type + "'.";
    }
    return "[OK] Логгер переключен на '" + type + "'" + (type == "file" ? " (" + filename + ")" : "") + ".";
}

std::string GameFacade::setFormat(const std::string& type) {
    if (!proxyLogger_ || !proxyLogger_->setFormatterFromString(type)) {
        return "[ERROR] Неизвестный формат лога: '" + type + "'.";
    }
    return "[OK] Формат лога переключен на '" + type + "'.";
}

std::string GameFacade::createUnit(const std::string& typeName, int x, int y) {
    std::string res = mediator_.createUnit(typeName, x, y);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "BASE", res));
    }
    return res;
}

std::string GameFacade::moveUnit(int unitId, int x, int y) {
    std::string res = mediator_.moveUnit(unitId, x, y);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "UNIT", res));
    }
    return res;
}

std::string GameFacade::attack(int attackerId, int targetId) {
    std::string res = mediator_.attackUnit(attackerId, targetId);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        bool killed = res.find("погибла") != std::string::npos;
        logger_->log(LogEvent(killed ? "ALERT" : "INFO", "COMBAT", res));
    }
    return res;
}

std::string GameFacade::collectResource(int unitId, const std::string& source) {
    std::string res = mediator_.collectResource(unitId, source);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "ENV", res));
    }
    return res;
}

std::string GameFacade::heal(int healerId, int targetId) {
    std::string res = mediator_.healTarget(healerId, targetId);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "UNIT", res));
    }
    return res;
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    std::string res = mediator_.buildStructure(buildingType, x, y);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "BASE", res));
    }
    return res;
}

std::string GameFacade::research(const std::string& upgradeName) {
    std::string res = mediator_.researchUpgrade(upgradeName);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "BASE", res));
    }
    return res;
}

std::string GameFacade::distributeResources(const std::string& resourceType, const std::string& target, int amount) {
    std::string res = mediator_.distributeResources(resourceType, target, amount);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "BASE", res));
    }
    return res;
}

std::string GameFacade::produceUnit(const std::string& typeName, int buildingId) {
    std::string res = mediator_.produceUnitFromBuilding(typeName, buildingId);
    if (logger_ && res.rfind("[OK]", 0) == 0) {
        logger_->log(LogEvent("INFO", "BASE", res));
    }
    return res;
}

std::string GameFacade::getStats(const std::string& filter) const {
    return mediator_.getStats(filter);
}

std::string GameFacade::getHelp() const {
    return
        "Доступные команды:\n"
        "  create unit <type> at <x>,<y>            - создать юнита за золото базы\n"
        "  move unit <id> to <x>,<y>                - переместить юнита\n"
        "  attack unit <id> target <id>             - атаковать цель\n"
        "  heal unit <id> target <id>               - вылечить юнита\n"
        "  collect unit <id> from <index|x,y>       - активировать объект по номеру (с 1) или координатам x,y\n"
        "  build <type> at <x>,<y>                  - построить здание за золото базы\n"
        "  research <upgrade>                       - провести исследование\n"
        "  produce <type> in <buildingId>           - нанять юнита в здании за золото базы\n"
        "  distribute <wood|gold> to <target> <amt> - распределить ресурсы в здание\n"
        "  stats [units|buildings|resources]        - показать состояние игры\n"
        "  set_logger <console|null|file> [name]    - переключить логгер\n"
        "  set_format <text|json|csv>               - переключить формат лога\n"
        "  help                                     - показать справку\n"
        "  exit                                     - выйти";
}
