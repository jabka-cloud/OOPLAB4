#include "Mountains.h"

bool Mountains::isPassable(UnitType type) const {
    (void)type;
    return false;
}

double Mountains::getSpeedModifier(UnitType type) const {
    (void)type;
    return 1.0; // нейтральный множитель скорости (непроходимость проверяется отдельно в isPassable)
}

double Mountains::getDefenseBonus(UnitType type) const {
    (void)type;
    return 0.0;
}
