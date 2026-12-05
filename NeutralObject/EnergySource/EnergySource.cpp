#include "EnergySource.h"
#include "AttackBoostStrategy.h"
#include "RangeBoostStrategy.h"

EnergySource::EnergySource(int bonus) {
    auto atkStrat = std::make_shared<AttackBoostStrategy>(bonus);
    auto rngStrat = std::make_shared<RangeBoostStrategy>(1);

    strategies[UnitType::Swordsman]   = atkStrat;
    strategies[UnitType::Spearman]    = atkStrat;
    strategies[UnitType::LightArcher] = rngStrat;
    strategies[UnitType::HeavyArcher] = rngStrat;
}

bool EnergySource::interact(Unit& unit) {
    return applyStrategy(unit);
}
