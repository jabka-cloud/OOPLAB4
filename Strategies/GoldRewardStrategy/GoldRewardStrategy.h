#pragma once
#include "IInteractionStrategy.h"
#include "Base.h"

class GoldRewardStrategy : public IInteractionStrategy {
private:
    int goldAmount;
    Base* targetBase;

public:
    GoldRewardStrategy(Base* base, int amount = 100);
    ~GoldRewardStrategy() override = default;

    void execute(Unit& unit) const override;
};
