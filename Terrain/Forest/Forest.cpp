#include "Forest.h"

bool Forest::isPassable(UnitType type) const {
    switch (type) {
        case UnitType::Swordsman:
        case UnitType::Spearman:
            return false;
        default:
            return true;
    }
}

double Forest::getSpeedModifier(UnitType type) const {
    switch (type) {
        case UnitType::LightArcher:
        case UnitType::HeavyArcher:
            return 1.0;

        default:
            return 0.5;
    }
}

double Forest::getDefenseBonus(UnitType type) const {
    (void)type;
    return 0.5;
}
