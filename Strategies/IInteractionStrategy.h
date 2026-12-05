#pragma once
#include "Unit.h"

class IInteractionStrategy {
public:
    virtual void execute(Unit& unit) const = 0;
    virtual ~IInteractionStrategy() = default;
};
