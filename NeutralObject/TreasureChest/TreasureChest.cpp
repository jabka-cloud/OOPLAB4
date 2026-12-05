#include "TreasureChest.h"
#include "GoldRewardStrategy.h"
#include <iostream>

TreasureChest::TreasureChest(Base* base, int goldAmount) {
    auto goldStrategy = std::make_shared<GoldRewardStrategy>(base, goldAmount);
    strategies[UnitType::Swordsman]   = goldStrategy;
    strategies[UnitType::Spearman]    = goldStrategy;
    strategies[UnitType::LightArcher] = goldStrategy;
    strategies[UnitType::HeavyArcher] = goldStrategy;
    strategies[UnitType::Cataphract]  = goldStrategy;
    strategies[UnitType::HorseArcher] = goldStrategy;
}

bool TreasureChest::interact(Unit& unit) {
    if (isUsed) {
        std::cout << "[TreasureChest] Сундук уже пуст!\n";
        return false;
    }
    return applyStrategy(unit);
}
