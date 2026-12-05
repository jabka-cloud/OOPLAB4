#pragma once
#include "NeutralObject.h"

class Trap : public NeutralObject {
public:
    explicit Trap(int damage = 25);
    bool interact(Unit& unit) override;
    std::string getName() const override { return "Trap"; }
};
