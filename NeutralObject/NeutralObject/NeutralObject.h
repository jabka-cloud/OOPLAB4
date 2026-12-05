#pragma once
#include <map>
#include <memory>
#include <string>
#include "Unit.h"
#include "IInteractionStrategy.h"

class NeutralObject {
protected:
    Position position;
    std::map<UnitType, std::shared_ptr<IInteractionStrategy>> strategies;
    bool isUsed = false;

    bool applyStrategy(Unit& unit);

public:
    explicit NeutralObject(Position pos = {0, 0}) : position(pos) {}
    virtual ~NeutralObject() = default;

    void setStrategy(UnitType type, std::shared_ptr<IInteractionStrategy> strategy);
    virtual bool interact(Unit& unit) = 0;
    virtual std::string getName() const = 0;

    bool getIsUsed() const { return isUsed; }
    const Position& getPosition() const { return position; }
    void setPosition(Position pos) { position = pos; }
};

std::ostream& operator<<(std::ostream& os, const NeutralObject& obj);
