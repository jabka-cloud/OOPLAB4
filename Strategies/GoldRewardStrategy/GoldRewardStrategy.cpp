#include "GoldRewardStrategy.h"
#include <iostream>

GoldRewardStrategy::GoldRewardStrategy(Base* base, int amount)
    : goldAmount(amount), targetBase(base) {}

void GoldRewardStrategy::execute(Unit& unit) const {
    if (!unit.isAlive()) return;

    std::cout << "[Strategy] Юнит #" << unit.getId() << " (" << unit.getType()
              << ") нашел сокровище на " << goldAmount << " золота!\n";

    if (targetBase) {
        targetBase->addGold(goldAmount);
        std::cout << "[Base] Казна базы пополнена! Текущее золото: " << targetBase->getGold() << "\n";
    }
}
