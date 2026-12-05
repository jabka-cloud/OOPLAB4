#pragma once
#include "NeutralObject.h"

class Altar : public NeutralObject {
public:
    Altar();
    bool interact(Unit& unit) override;
    std::string getName() const override { return "Altar"; }
};
