#pragma once
#include "NeutralObject.h"

class EnergySource : public NeutralObject {
public:
    explicit EnergySource(int bonus = 30);
    bool interact(Unit& unit) override;
    std::string getName() const override { return "EnergySource"; }
};
