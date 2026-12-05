#include "Swamp.h"

bool Swamp::isPassable(UnitType type) const {
    (void)type;
    return true;
}

double Swamp::getSpeedModifier(UnitType type) const {
    switch (type) {
        case UnitType::Swordsman:
        case UnitType::Spearman:
            return 0.5;

        default:
            return 1.0;
    }
}

double Swamp::getDefenseBonus(UnitType type) const {
    switch (type) {
        case UnitType::Swordsman:
        case UnitType::Spearman:
            return -0.5;

        default:
            return 0.0;
    }
}
