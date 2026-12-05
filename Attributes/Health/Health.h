#pragma once
class Health {
private:
    int value;
    int maxValue;
public:
    explicit Health(int startValue);
    Health(int startValuem, int maxVal);
    void decrease(int amount);
    void increase(int amount);
    bool isZero() const;
    int getValue() const;
    int getMaxValue() const;
};
