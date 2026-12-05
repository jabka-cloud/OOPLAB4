#pragma once
#include "Unit.h"

class Archer : public Unit {
protected:
    int range = 5;
public:
    Archer(const std::string& unitName, int h, int arm, int att, int r)
        : Unit(unitName, h, arm, att), range(r) {
    }
    void increaseRange(int bonus) { if (bonus > 0) range += bonus; }
    int getRange() const { return range; }
    std::string getType() const override { return "Archer"; }
};
