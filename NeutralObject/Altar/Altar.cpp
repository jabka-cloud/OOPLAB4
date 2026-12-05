#include "Altar.h"
#include "AttackBoostStrategy.h"
#include "RangeBoostStrategy.h"

Altar::Altar() {
    auto atkStrat = std::make_shared<AttackBoostStrategy>(10);
    auto rngStrat = std::make_shared<RangeBoostStrategy>(2);

    strategies[UnitType::Swordsman]   = atkStrat;
    strategies[UnitType::Spearman]    = atkStrat;
    strategies[UnitType::LightArcher] = rngStrat;
    strategies[UnitType::HeavyArcher] = rngStrat;
}

bool Altar::interact(Unit& unit) {
    return applyStrategy(unit);
}
