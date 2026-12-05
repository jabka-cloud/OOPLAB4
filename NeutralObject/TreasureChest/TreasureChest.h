#pragma once
#include "NeutralObject.h"
#include "Base.h"

class TreasureChest : public NeutralObject {
public:
    TreasureChest(Base* base, int goldAmount = 100);
    bool interact(Unit& unit) override;
    std::string getName() const override { return "TreasureChest"; }
};
