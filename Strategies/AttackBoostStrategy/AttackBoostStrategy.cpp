#include "AttackBoostStrategy.h"
#include "Infantry.h"
#include <iostream>

AttackBoostStrategy::AttackBoostStrategy(int bonus) : bonusAmount(bonus) {}

void AttackBoostStrategy::execute(Unit& unit) const {
    auto* infantry = dynamic_cast<Infantry*>(&unit);
    if (infantry) {
        std::cout << "[Strategy] Применено усиление атаки (+" << bonusAmount << ") к пехотинцу #"
                  << infantry->getId() << "\n";
        infantry->upgradeAttack(bonusAmount);
    } else {
        std::cout << "[Strategy] AttackBoostStrategy действует только на пехоту!\n";
    }
}
