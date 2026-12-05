#pragma once
#include "IInteractionStrategy.h"

class DamageStrategy : public IInteractionStrategy {
private:
    int damageAmount;

public:
    explicit DamageStrategy(int damage = 25);
    ~DamageStrategy() override = default;

    void execute(Unit& unit) const override;
};
