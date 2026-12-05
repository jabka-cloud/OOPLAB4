#include "Handlers.h"
#include "GameCommands.h"
#include <sstream>

namespace {
    bool parseCoords(const std::string& token, int& x, int& y) {
        size_t comma = token.find(',');
        if (comma == std::string::npos) return false;
        std::string sx = token.substr(0, comma);
        std::string sy = token.substr(comma + 1);
        if (sx.empty() || sy.empty()) return false;
        try {
            size_t i1 = 0, i2 = 0;
            x = std::stoi(sx, &i1);
            y = std::stoi(sy, &i2);
            return i1 == sx.size() && i2 == sy.size();
        } catch (...) {
            return false;
        }
    }

    bool parseInt(const std::string& token, int& val) {
        if (token.empty()) return false;
        try {
            size_t idx = 0;
            val = std::stoi(token, &idx);
            return idx == token.size();
        } catch (...) {
            return false;
        }
    }
}

std::string CreateHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "create") return Handler::handle(cmd);

    std::string w2, type, atWord, coords, extra;
    if (!(iss >> w2 >> type >> atWord >> coords) || w2 != "unit" || atWord != "at" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: create unit <type> at <x>,<y>";
    }
    int x = 0, y = 0;
    if (!parseCoords(coords, x, y)) {
        return "[ERROR] Некорректные координаты: '" + coords + "'";
    }
    CreateUnitCommand command(facade_, type, x, y);
    return command.execute();
}

std::string MoveHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "move") return Handler::handle(cmd);

    std::string w2, idStr, toWord, coords, extra;
    if (!(iss >> w2 >> idStr >> toWord >> coords) || w2 != "unit" || toWord != "to" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: move unit <id> to <x>,<y>";
    }
    int id = 0, x = 0, y = 0;
    if (!parseInt(idStr, id) || !parseCoords(coords, x, y)) {
        return "[ERROR] Некорректный ID или координаты в move.";
    }
    MoveUnitCommand command(facade_, id, x, y);
    return command.execute();
}

std::string AttackHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "attack") return Handler::handle(cmd);

    std::string w2, atkStr, targetWord, tgtStr, extra;
    if (!(iss >> w2 >> atkStr >> targetWord >> tgtStr) || w2 != "unit" || targetWord != "target" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: attack unit <id> target <id>";
    }
    int atkId = 0, tgtId = 0;
    if (!parseInt(atkStr, atkId) || !parseInt(tgtStr, tgtId)) {
        return "[ERROR] ID юнитов в attack должны быть числами.";
    }
    AttackCommand command(facade_, atkId, tgtId);
    return command.execute();
}

std::string CollectHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "collect") return Handler::handle(cmd);

    std::string w2, idStr, fromWord, source, extra;
    if (!(iss >> w2 >> idStr >> fromWord >> source) || w2 != "unit" || fromWord != "from" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: collect unit <id> from <источник>";
    }
    int id = 0;
    if (!parseInt(idStr, id)) {
        return "[ERROR] ID юнита в collect должен быть числом.";
    }
    CollectResourceCommand command(facade_, id, source);
    return command.execute();
}

std::string HealHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "heal") return Handler::handle(cmd);

    std::string w2, healerStr, targetWord, targetStr, extra;
    if (!(iss >> w2 >> healerStr >> targetWord >> targetStr) || w2 != "unit" || targetWord != "target" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: heal unit <id> target <id>";
    }
    int healerId = 0, targetId = 0;
    if (!parseInt(healerStr, healerId) || !parseInt(targetStr, targetId)) {
        return "[ERROR] ID юнитов в heal должны быть числами.";
    }
    HealCommand command(facade_, healerId, targetId);
    return command.execute();
}

std::string BuildHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "build") return Handler::handle(cmd);

    std::string bType, atWord, coords, extra;
    if (!(iss >> bType >> atWord >> coords) || atWord != "at" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: build <type> at <x>,<y>";
    }
    int x = 0, y = 0;
    if (!parseCoords(coords, x, y)) {
        return "[ERROR] Некорректные координаты в build: '" + coords + "'";
    }
    BuildBuildingCommand command(facade_, bType, x, y);
    return command.execute();
}

std::string ResearchHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "research") return Handler::handle(cmd);

    std::string upgrade, extra;
    if (!(iss >> upgrade) || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: research <upgrade>";
    }
    ResearchCommand command(facade_, upgrade);
    return command.execute();
}

std::string ProduceHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "produce") return Handler::handle(cmd);

    std::string uType, inWord, bIdStr, extra;
    if (!(iss >> uType >> inWord >> bIdStr) || inWord != "in" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: produce <type> in <buildingId>";
    }
    int buildingId = 0;
    if (!parseInt(bIdStr, buildingId)) {
        return "[ERROR] ID здания в produce должен быть числом.";
    }
    ProduceUnitCommand command(facade_, uType, buildingId);
    return command.execute();
}

std::string DistributeHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "distribute") return Handler::handle(cmd);

    std::string resource, toWord, target, amtStr, extra;
    if (!(iss >> resource >> toWord >> target >> amtStr) || toWord != "to" || (iss >> extra)) {
        return "[ERROR] Ошибка синтаксиса. Ожидается: distribute <resource> to <target> <amount>";
    }
    int amount = 0;
    if (!parseInt(amtStr, amount)) {
        return "[ERROR] Количество ресурсов в distribute должно быть числом.";
    }
    DistributeResourcesCommand command(facade_, resource, target, amount);
    return command.execute();
}

std::string StatsHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "stats") return Handler::handle(cmd);

    std::string filter, extra;
    if (iss >> filter) {
        if ((filter != "units" && filter != "buildings" && filter != "resources") || (iss >> extra)) {
            return "[ERROR] Ошибка синтаксиса. Ожидается: stats [units|buildings|resources]";
        }
    }
    StatsCommand command(facade_, filter);
    return command.execute();
}
std::string HelpHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1, extra;
    iss >> w1;
    if (w1 != "help") return Handler::handle(cmd);
    if (iss >> extra) {
        return "[ERROR] Команда help не принимает аргументов.";
    }
    HelpCommand command(facade_);
    return command.execute();
}


// set_logger 
std::string SetLoggerHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "set_logger") return Handler::handle(cmd);

    std::string type, filename, extra;
    if (!(iss >> type)) {
        return "[ERROR] Ожидается: set_logger <console|null|file> [filename]";
    }
    if (type == "file") {
        if (!(iss >> filename)) filename = "game_log.json";
    }
    if (iss >> extra) {
        return "[ERROR] Лишние аргументы в set_logger.";
    }
    SetLoggerCommand command(facade_, type, filename);
    return command.execute();
}

// set_format
std::string SetFormatHandler::handle(std::string& cmd) {
    std::istringstream iss(cmd);
    std::string w1;
    iss >> w1;
    if (w1 != "set_format") return Handler::handle(cmd);

    std::string fmt, extra;
    if (!(iss >> fmt) || (iss >> extra)) {
        return "[ERROR] Ожидается: set_format <text|json|csv>";
    }
    SetFormatCommand command(facade_, fmt);
    return command.execute();
}
