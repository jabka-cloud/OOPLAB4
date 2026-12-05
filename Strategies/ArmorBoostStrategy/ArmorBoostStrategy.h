#pragma once
#include "IInteractionStrategy.h"

class ArmorBoostStrategy : public IInteractionStrategy {
private:
    int armorBonus;

public:
    explicit ArmorBoostStrategy(int bonus = 5);
    ~ArmorBoostStrategy() override = default;

    void execute(Unit& unit) const override;
};
