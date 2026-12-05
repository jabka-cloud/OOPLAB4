#include "Swordsman.h"

Swordsman::Swordsman() : Infantry("Swordsman", 100, 10, 20) {}

std::unique_ptr<Unit> Swordsman::clone() const {
    return std::make_unique<Swordsman>(*this);
}
