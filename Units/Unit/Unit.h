#pragma once
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <iostream>
#include "Health.h"
#include "Armor.h"
#include "Attack.h"
#include "IObserver.h"
#include "UnitType.h"

class UnitTypeInfo;

struct Position {
    int x;
    int y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

class Unit : public IObservable {
private:
    static int nextId;
    int id;
    std::vector<IObserver*> observers;

protected:
    std::string name;
    Health health;
    Armor armor;
    Attack attack;
    int x, y;

    Unit(const Unit& other);

public:
    Unit(const std::string& unitName, int h, int arm, int att, int startX = 0, int startY = 0);
    virtual ~Unit() = default;

    virtual std::unique_ptr<Unit> clone() const = 0;
    virtual std::string getType() const = 0;
    virtual UnitType getUnitType() const = 0;

    const UnitTypeInfo& getTypeInfo() const;

    int getId() const { return id; }

    int getX() const { return x; }
    int getY() const { return y; }
    void setCoordinates(int newX, int newY) { x = newX; y = newY; }

    void move(int dx, int dy);
    void takeDamage(int rawDamage, int terrainDefenseBonus = 0);
    void heal(int amount);
    int attackTarget(Unit& target) const;

    void upgradeAttack(int bonus);
    void upgradeArmor(int bonus);

    void subscribe(IObserver* observer) override;
    void unsubscribe(IObserver* observer) override;
    void notify(UnitEvent event) override;
    std::string getName() const { return name; }
    int getHealthValue() const { return health.getValue(); }
    int getMaxHealthValue() const { return health.getMaxValue(); }
    int getArmorValue() const { return armor.getValue(); }
    int getAttackValue() const { return attack.getDamageValue(); }
    bool isAlive() const { return !health.isZero(); }
};
std::ostream& operator<<(std::ostream& os, const Unit& unit);