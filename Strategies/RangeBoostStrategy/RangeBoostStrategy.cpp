#include "RangeBoostStrategy.h"
#include "Archer.h"
#include <iostream>

RangeBoostStrategy::RangeBoostStrategy(int bonus) : rangeBonus(bonus) {}

void RangeBoostStrategy::execute(Unit& unit) const {
    auto* archer = dynamic_cast<Archer*>(&unit);
    if (archer) {
        std::cout << "[Strategy] Применено увеличение дальности (+" << rangeBonus << ") к лучнику #"
                  << archer->getId() << "\n";
        archer->increaseRange(rangeBonus);
    } else {
        std::cout << "[Strategy] RangeBoostStrategy действует только на лучников!\n";
    }
}
