#include "Trap.h"
#include "DamageStrategy.h"
#include <iostream>

Trap::Trap(int damage) {
    auto dmgStrategy = std::make_shared<DamageStrategy>(damage);
    strategies[UnitType::Swordsman]   = dmgStrategy;
    strategies[UnitType::Spearman]    = dmgStrategy;
    strategies[UnitType::LightArcher] = dmgStrategy;
    strategies[UnitType::HeavyArcher] = dmgStrategy;
    strategies[UnitType::Cataphract]  = dmgStrategy;
    strategies[UnitType::HorseArcher] = dmgStrategy;
}

bool Trap::interact(Unit& unit) {
    if (isUsed) {
        std::cout << "[Trap] Ловушка уже разряжена.\n";
        return false;
    }
    return applyStrategy(unit);
}
