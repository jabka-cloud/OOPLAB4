#include "DamageStrategy.h"
#include <iostream>

DamageStrategy::DamageStrategy(int damage) : damageAmount(damage) {}

void DamageStrategy::execute(Unit& unit) const {
    if (!unit.isAlive()) return;

    std::cout << "[Strategy] Ловушка сработала! Юнит #" << unit.getId()
              << " (" << unit.getType() << ") получает " << damageAmount << " урона.\n";

    unit.takeDamage(damageAmount);
}
