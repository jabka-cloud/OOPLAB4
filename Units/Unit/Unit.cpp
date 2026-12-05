#include "Unit.h"
#include "UnitTypeInfo.h"

int Unit::nextId = 1;

Unit::Unit(const std::string& unitName, int h, int arm, int att, int startX, int startY)
    : id(nextId++), name(unitName), health(h), armor(arm), attack(att), x(startX), y(startY) {}

Unit::Unit(const Unit& other)
    : id(nextId++), name(other.name), health(other.health), armor(other.armor),
      attack(other.attack), x(other.x), y(other.y) {}

const UnitTypeInfo& Unit::getTypeInfo() const {
    return UnitTypeInfo::getInfo(getUnitType());
}

void Unit::move(int dx, int dy) {
    x += dx;
    y += dy;
}

void Unit::takeDamage(int rawDamage, int terrainDefenseBonus) {
    if (rawDamage <= 0 || !isAlive()) return;
    int effectiveRaw = std::max(0, rawDamage - std::max(0, terrainDefenseBonus));
    int actualDamage = armor.reduceDamage(effectiveRaw);
    health.decrease(actualDamage);
    notify(UnitEvent::Damaged);
    if (health.isZero()) {
        notify(UnitEvent::Died);
    }
}

void Unit::heal(int amount) {
    if (amount > 0 && isAlive()) {
        health.increase(amount);
        notify(UnitEvent::Healed);
    }
}

int Unit::attackTarget(Unit& target) const {
    if (!isAlive() || !target.isAlive()) return 0;
    int before = target.getHealthValue();
    target.takeDamage(attack.getDamageValue());
    return before - target.getHealthValue();
}

void Unit::upgradeAttack(int bonus) {
    if (bonus > 0) {
        attack = Attack(attack.getDamageValue() + bonus);
    }
}

void Unit::upgradeArmor(int bonus) {
    if (bonus > 0) {
        armor = Armor(armor.getValue() + bonus);
    }
}

void Unit::subscribe(IObserver* observer) {
    if (!observer) return;
    if (std::find(observers.begin(), observers.end(), observer) == observers.end()) {
        observers.push_back(observer);
    }
}

void Unit::unsubscribe(IObserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Unit::notify(UnitEvent event) {
    auto currentObservers = observers;
    for (IObserver* obs : currentObservers) {
        if (obs) {
            obs->onUnitEvent(*this, event);
        }
    }
}
std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << unit.getName() << " (ID=" << unit.getId()
       << ", pos=(" << unit.getX() << "," << unit.getY() << ")"
       << ", HP=" << unit.getHealthValue() << "/" << unit.getMaxHealthValue() << ")";
    return os;
}
