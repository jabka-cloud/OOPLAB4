#include "GameMediator.h"
#include "GameFieldIterator.h"
#include "UnitTypeInfo.h"
#include "Operators.h"
#include <sstream>
#include <cmath>
#include <algorithm>
#include <stdexcept>

GameMediator::GameMediator(GameField& field,
                           TerrainMap& map,
                           Base& base,
                           std::vector<std::unique_ptr<NeutralObject>>& objects)
    : field_(field), terrainMap_(map), base_(base), neutralObjects_(objects) {}

UnitType GameMediator::resolveUnitType(const std::string& typeName) const {
    if (typeName == "infantry") return UnitType::Swordsman;
    if (typeName == "archer")   return UnitType::LightArcher;
    if (typeName == "cavalry")  return UnitType::Cataphract;
    return UnitTypeInfo::parseType(typeName);
}

const UnitFactory& GameMediator::selectFactory(UnitType type) const {
    switch (type) {
        case UnitType::Swordsman:
        case UnitType::Spearman:
            return infantryFactory_;
        case UnitType::LightArcher:
        case UnitType::HeavyArcher:
            return archerFactory_;
        case UnitType::Cataphract:
        case UnitType::HorseArcher:
            return cavalryFactory_;
    }
    return infantryFactory_;
}

NeutralObject* GameMediator::findNeutralAt(int x, int y) const {
    for (const auto& obj : neutralObjects_) {
        if (obj && obj->getPosition().x == x && obj->getPosition().y == y) {
            return obj.get();
        }
    }
    return nullptr;
}

std::string GameMediator::applyNeutralInteraction(Unit& unit, NeutralObject& obj) {
    if (obj.getIsUsed()) {
        return "[ERROR] Объект '" + obj.getName() + "' уже использован.";
    }

    int hpBefore = unit.getHealthValue();
    int goldBefore = base_.getGold();
    int atkBefore = unit.getAttackValue();

    if (auto* chest = dynamic_cast<TreasureChest*>(&obj)) {
        unit + *chest;
    } else if (auto* trap = dynamic_cast<Trap*>(&obj)) {
        unit - *trap;
    } else if (auto* altar = dynamic_cast<Altar*>(&obj)) {
        unit * *altar;
    } else if (auto* source = dynamic_cast<EnergySource*>(&obj)) {
        unit / *source;
    } else if (!obj.interact(unit)) {
        return "[ERROR] Не удалось применить объект '" + obj.getName() + "'.";
    }

    if (!obj.getIsUsed()) {
        return "[ERROR] Объект '" + obj.getName() + "' не подействовал на этот тип юнита.";
    }

    std::ostringstream out;
    out << "[OK] Взаимодействие с '" << obj.getName() << "' выполнено.";
    if (unit.getHealthValue() != hpBefore) {
        out << " HP #" << unit.getId() << ": " << hpBefore << " -> " << unit.getHealthValue() << ".";
    }
    if (base_.getGold() != goldBefore) {
        out << " Золото базы: " << goldBefore << " -> " << base_.getGold() << ".";
    }
    if (unit.getAttackValue() != atkBefore) {
        out << " Атака #" << unit.getId() << ": " << atkBefore << " -> " << unit.getAttackValue() << ".";
    }
    if (!unit.isAlive()) {
        int deadId = unit.getId();
        field_.removeUnitById(deadId);
        out << " Юнит #" << deadId << " погиб и удален с поля.";
    }

    return out.str();
}

std::string GameMediator::createUnit(const std::string& typeName, int x, int y) {
    UnitType type;
    try {
        type = resolveUnitType(typeName);
    } catch (const std::exception&) {
        return "[ERROR] Неизвестный тип юнита: '" + typeName + "'.";
    }

    if (!field_.isValidCoord(x, y) || !terrainMap_.isValidPosition(x, y)) {
        return "[ERROR] Координаты (" + std::to_string(x) + ", " + std::to_string(y) + ") вне поля.";
    }
    if (field_.getUnit(x, y) != nullptr || base_.hasBuildingAt(x, y) ||
        (base_.getPosition().x == x && base_.getPosition().y == y)) {
        return "[ERROR] Клетка (" + std::to_string(x) + ", " + std::to_string(y) + ") уже занята.";
    }
    if (field_.getUnitCount() >= field_.getMaxUnits() || base_.getActiveUnitCount() >= base_.getMaxUnits()) {
        return "[ERROR] Достигнут лимит юнитов базы.";
    }

    Terrain* cell = terrainMap_.getTerrain(x, y);
    if (!cell || !cell->isPassable(type)) {
        return "[ERROR] Клетка (" + std::to_string(x) + ", " + std::to_string(y) + ") непроходима.";
    }

    const auto& info = UnitTypeInfo::getInfo(type);
    if (base_.getGold() < info.getCost()) {
        return "[ERROR] Недостаточно золота (нужно " + std::to_string(info.getCost()) +
               ", есть " + std::to_string(base_.getGold()) + ").";
    }

    const UnitFactory& factory = selectFactory(type);
    std::unique_ptr<Unit> created = base_.produceUnit(factory, type, x, y);
    if (!created) {
        return "[ERROR] Ошибка создания юнита фабрикой.";
    }

    if (base_.isResearched("attack_upgrade") || base_.isResearched("sharpen_blades")) {
        created->upgradeAttack(5);
    }
    if (base_.isResearched("armor_upgrade") || base_.isResearched("reinforced_armor")) {
        created->upgradeArmor(3);
    }

    Unit* rawPtr = created.get();
    int newId = rawPtr->getId();
    std::string uName = rawPtr->getName();

    if (!field_.addUnit(std::move(created), x, y)) {
        base_.addGold(info.getCost());
        return "[ERROR] Не удалось разместить юнита на поле.";
    }

    base_.registerUnit(*rawPtr); // строго после успешного addUnit

    std::ostringstream out;
    out << "[OK] Создан юнит #" << newId << " (" << uName << ") на (" << x << ", " << y
        << "). Остаток золота: " << base_.getGold() << ".";
    return out.str();
}

std::string GameMediator::produceUnitFromBuilding(const std::string& typeName, int buildingId) {
    const Building* b = base_.getBuildingById(buildingId);
    if (!b) {
        return "[ERROR] Здание #" + std::to_string(buildingId) + " не найдено.";
    }

    UnitType type;
    try {
        type = resolveUnitType(typeName);
    } catch (const std::exception&) {
        return "[ERROR] Неизвестный тип юнита: '" + typeName + "'.";
    }

    const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
    const int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    for (int i = 0; i < 8; ++i) {
        int nx = b->pos.x + dx[i];
        int ny = b->pos.y + dy[i];
        if (!field_.isValidCoord(nx, ny)) continue;
        if (field_.getUnit(nx, ny) != nullptr || base_.hasBuildingAt(nx, ny) ||
            (base_.getPosition().x == nx && base_.getPosition().y == ny)) continue;
        Terrain* cell = terrainMap_.getTerrain(nx, ny);
        if (cell && cell->isPassable(type)) {
            return createUnit(typeName, nx, ny);
        }
    }

    return "[ERROR] Нет свободной проходимой клетки рядом со зданием #" + std::to_string(buildingId) + ".";
}

std::string GameMediator::moveUnit(int unitId, int newX, int newY) {
    Unit* unit = field_.getUnitById(unitId);
    if (!unit || !unit->isAlive()) {
        return "[ERROR] Юнит #" + std::to_string(unitId) + " не найден или мертв.";
    }
    if (!field_.isValidCoord(newX, newY) || !terrainMap_.isValidPosition(newX, newY)) {
        return "[ERROR] Координаты (" + std::to_string(newX) + ", " + std::to_string(newY) + ") вне границ поля.";
    }
    if (unit->getX() == newX && unit->getY() == newY) {
        return "[ERROR] Юнит #" + std::to_string(unitId) + " уже на этой клетке.";
    }
    if (field_.getUnit(newX, newY) != nullptr || base_.hasBuildingAt(newX, newY) ||
        (base_.getPosition().x == newX && base_.getPosition().y == newY)) {
        return "[ERROR] Целевая клетка (" + std::to_string(newX) + ", " + std::to_string(newY) + ") занята.";
    }

    Terrain* destTerrain = terrainMap_.getTerrain(newX, newY);
    if (!destTerrain || !destTerrain->isPassable(unit->getUnitType())) {
        return "[ERROR] Клетка (" + std::to_string(newX) + ", " + std::to_string(newY) + ") непроходима.";
    }

    double speedMod = destTerrain->getSpeedModifier(unit->getUnitType());
    if (speedMod <= 0.0) {
        return "[ERROR] Нулевой модификатор скорости на клетке.";
    }

    int oldX = unit->getX();
    int oldY = unit->getY();
    if (!field_.moveUnit(unitId, newX, newY)) {
        return "[ERROR] Отказ в перемещении юнита #" + std::to_string(unitId) + ".";
    }

    std::ostringstream out;
    out << "[OK] Юнит #" << unitId << " перемещен: (" << oldX << ", " << oldY << ") -> ("
        << newX << ", " << newY << "), speedMod=" << speedMod << ".";
    return out.str();
}

std::string GameMediator::attackUnit(int attackerId, int targetId) {
    if (attackerId == targetId) {
        return "[ERROR] Юнит не может атаковать сам себя.";
    }
    Unit* attacker = field_.getUnitById(attackerId);
    if (!attacker || !attacker->isAlive()) {
        return "[ERROR] Атакующий юнит #" + std::to_string(attackerId) + " не найден или мертв.";
    }
    Unit* target = field_.getUnitById(targetId);
    if (!target || !target->isAlive()) {
        return "[ERROR] Цель #" + std::to_string(targetId) + " не найдена или мертва.";
    }

    int terrainDefBonus = 0;
    if (Terrain* targetCell = terrainMap_.getTerrain(target->getX(), target->getY())) {
        terrainDefBonus = static_cast<int>(targetCell->getDefenseBonus(target->getUnitType()));
    }

    int hpBefore = target->getHealthValue();
    target->takeDamage(attacker->getAttackValue(), terrainDefBonus);
    int dealt = hpBefore - target->getHealthValue();

    std::ostringstream out;
    out << "[OK] Юнит #" << attackerId << " нанес " << dealt << " урона цели #" << targetId
        << " (бонус защиты ландшафта=" << terrainDefBonus << ", HP: "
        << hpBefore << " -> " << target->getHealthValue() << ").";

    if (!target->isAlive()) {
        field_.removeUnitById(targetId);
        out << " Цель #" << targetId << " погибла и удалена с поля.";
    }

    return out.str();
}

std::string GameMediator::buildStructure(const std::string& buildingType, int x, int y) {
    if (!field_.isValidCoord(x, y) || !terrainMap_.isValidPosition(x, y)) {
        return "[ERROR] Координаты (" + std::to_string(x) + ", " + std::to_string(y) + ") вне поля.";
    }
    if (field_.getUnit(x, y) != nullptr || base_.hasBuildingAt(x, y) ||
        (base_.getPosition().x == x && base_.getPosition().y == y)) {
        return "[ERROR] Клетка (" + std::to_string(x) + ", " + std::to_string(y) + ") уже занята.";
    }
    Terrain* cell = terrainMap_.getTerrain(x, y);
    if (!cell || !cell->isPassable(UnitType::Swordsman)) {
        return "[ERROR] Нельзя строить на непроходимой клетке.";
    }

    int cost = base_.getBuildingCost(buildingType);
    if (base_.getGold() < cost) {
        return "[ERROR] Недостаточно золота (нужно " + std::to_string(cost) +
               ", есть " + std::to_string(base_.getGold()) + ").";
    }

    int buildingId = base_.buildStructure(buildingType, x, y);
    if (buildingId < 0) {
        return "[ERROR] Ошибка строительства здания.";
    }

    std::ostringstream out;
    out << "[OK] Здание '" << buildingType << "' (#" << buildingId << ") построено на ("
        << x << ", " << y << "). Золото базы: " << base_.getGold() << ".";
    return out.str();
}

std::string GameMediator::researchUpgrade(const std::string& upgradeName) {
    int cost = base_.getResearchCost(upgradeName);
    if (cost < 0) {
        return "[ERROR] Неизвестное исследование: '" + upgradeName + "'.";
    }
    if (base_.isResearched(upgradeName)) {
        return "[ERROR] Исследование '" + upgradeName + "' уже выполнено.";
    }
    if (base_.getGold() < cost) {
        return "[ERROR] Недостаточно золота для исследования (нужно " + std::to_string(cost) +
               ", есть " + std::to_string(base_.getGold()) + ").";
    }
    if (!base_.researchUpgrade(upgradeName)) {
        return "[ERROR] Не удалось провести исследование.";
    }

    int count = 0;
    for (auto it = field_.begin(); it != field_.end(); ++it) {
        Unit* u = *it;
        if (u && u->isAlive()) {
            if (upgradeName == "armor_upgrade" || upgradeName == "reinforced_armor") {
                u->upgradeArmor(3);
            } else {
                u->upgradeAttack(5);
            }
            ++count;
        }
    }

    std::ostringstream out;
    out << "[OK] Исследование '" << upgradeName << "' завершено (усилено юнитов: " << count
        << "). Золото базы: " << base_.getGold() << ".";
    return out.str();
}
std::string GameMediator::collectResource(int unitId, const std::string& source) {
    Unit* unit = field_.getUnitById(unitId);
    if (!unit || !unit->isAlive()) {
        return "[ERROR] Юнит #" + std::to_string(unitId) + " не найден или мертв.";
    }

    NeutralObject* targetObj = nullptr;
    size_t comma = source.find(',');
    if (comma != std::string::npos) {
        try {
            int x = std::stoi(source.substr(0, comma));
            int y = std::stoi(source.substr(comma + 1));
            targetObj = findNeutralAt(x, y);
        } catch (...) {}
    } else {
        try {
            int idx = std::stoi(source) - 1;
            if (idx >= 0 && static_cast<size_t>(idx) < neutralObjects_.size()) {
                targetObj = neutralObjects_[idx].get();
            }
        } catch (...) {}
    }

    if (!targetObj) {
        return "[ERROR] Источник ресурса '" + source + "' не найден.";
    }

    int dist = std::abs(unit->getX() - targetObj->getPosition().x) + std::abs(unit->getY() - targetObj->getPosition().y);
    if (dist > 1) {
        return "[ERROR] Юнит #" + std::to_string(unitId) + " слишком далеко от источника (дистанция " + std::to_string(dist) + ").";
    }

    return applyNeutralInteraction(*unit, *targetObj);
}

std::string GameMediator::healTarget(int healerId, int targetId) {
    Unit* healer = field_.getUnitById(healerId);
    if (!healer || !healer->isAlive()) {
        return "[ERROR] Лекарь #" + std::to_string(healerId) + " не найден или мертв.";
    }
    Unit* target = field_.getUnitById(targetId);
    if (!target || !target->isAlive()) {
        return "[ERROR] Цель лечения #" + std::to_string(targetId) + " не найдена или мертва.";
    }

    int hpBefore = target->getHealthValue();
    target->heal(25);
    int hpAfter = target->getHealthValue();

    std::ostringstream out;
    out << "[OK] Юнит #" << healerId << " вылечил юнита #" << targetId
        << " (HP: " << hpBefore << " -> " << hpAfter << "/" << target->getMaxHealthValue() << ").";
    return out.str();
}

std::string GameMediator::distributeResources(const std::string& resourceType, const std::string& target, int amount) {
    if (!base_.distributeResource(resourceType, target, amount)) {
        return "[ERROR] Не удалось распределить " + std::to_string(amount) + " " +
               resourceType + " в '" + target + "'.";
    }
    std::ostringstream out;
    out << "[OK] Распределено " << amount << " " << resourceType << " в '" << target
        << "' (остаток: gold=" << base_.getGold() << ", wood=" << base_.getWood() << ").";
    return out.str();
}

std::string GameMediator::getStats(const std::string& filter) const {
    std::ostringstream out;
    bool showAll = filter.empty();

    if (showAll || filter == "resources") {
        out << "[Ресурсы и База] Позиция=(" << base_.getPosition().x << "," << base_.getPosition().y << "), "
            << "HP=" << base_.getHealth() << ", Gold=" << base_.getGold() << ", Wood=" << base_.getWood()
            << ", Лимит юнитов=" << base_.getActiveUnitCount() << "/" << base_.getMaxUnits() << "\n";
        out << "[Исследования (" << base_.getResearches().size() << ")]: ";
        if (base_.getResearches().empty()) {
            out << "(нет)\n";
        } else {
            bool first = true;
            for (const auto& res : base_.getResearches()) {
                if (!first) out << ", ";
                out << res;
                first = false;
            }
            out << "\n";
        }
    }

    if (showAll || filter == "buildings") {
        out << "[Здания (" << base_.getBuildings().size() << ")]\n";
        for (const auto& b : base_.getBuildings()) {
            out << "  #" << b.id << " " << b.type << " pos=(" << b.pos.x << "," << b.pos.y << ")"
                << " [wood=" << b.allocatedWood << ", gold=" << b.allocatedGold << "]\n";
        }
        if (base_.getBuildings().empty()) {
            out << "  (нет построек)\n";
        }
    }

    if (showAll || filter == "units") {
        out << "[Юниты на поле (" << field_.getUnitCount() << ")]\n";
        for (auto it = field_.begin(); it != field_.end(); ++it) {
            Unit* u = *it;
            if (u) {
                out << "  #" << u->getId() << " " << u->getName()
                    << " pos=(" << u->getX() << "," << u->getY() << ")"
                    << " HP=" << u->getHealthValue() << "/" << u->getMaxHealthValue()
                    << " ATK=" << u->getAttackValue()
                    << " ARM=" << u->getArmorValue() << "\n";
            }
        }
        if (field_.getUnitCount() == 0) {
            out << "  (нет юнитов)\n";
        }
    }

    return out.str();
}

