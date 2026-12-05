#include "Health.h"

Health::Health(int startValue)
    : value(startValue < 0 ? 0 : startValue),
      maxValue(startValue < 0 ? 0 : startValue) {}

Health::Health(int startValue, int maxVal) {
    maxValue = maxVal < 0 ? 0 : maxVal;
    if (startValue < 0) {
        value = 0;
    } else if (startValue > maxValue) {
        value = maxValue;
    } else {
        value = startValue;
    }
}

void Health::decrease(int amount) {
    if (amount > 0) {
        value -= amount;
        if (value < 0) value = 0;
    }
}

void Health::increase(int amount) {
    if (amount > 0) {
        value += amount;
        if (value > maxValue) value = maxValue;
    }
}

bool Health::isZero() const {
    return value == 0;
}

int Health::getValue() const {
    return value;
}

int Health::getMaxValue() const {
    return maxValue;
}
