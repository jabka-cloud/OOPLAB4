#include "ArmorBoostStrategy.h"
#include "Cavalry.h"
#include <iostream>

ArmorBoostStrategy::ArmorBoostStrategy(int bonus) : armorBonus(bonus) {}

void ArmorBoostStrategy::execute(Unit& unit) const {
    auto* cavalry = dynamic_cast<Cavalry*>(&unit);
    if (cavalry) {
        std::cout << "[Strategy] Применено усиление брони (+" << armorBonus << ") к кавалерии #"
                  << cavalry->getId() << "\n";
        cavalry->upgradeArmor(armorBonus);
    } else {
        std::cout << "[Strategy] ArmorBoostStrategy действует только на кавалерию!\n";
    }
}
