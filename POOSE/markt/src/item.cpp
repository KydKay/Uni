#include "item.hpp"
#include <cmath>
#include <random>

// Konstruktor OHNE Semikolon, alle Member initialisieren
Item::Item(int id, const std::string& name, double initialValue, double drift, double volatility)
    : id_(id), name_(name), value_(initialValue), drift_(drift), volatility_(volatility) {}

// Getter
int Item::getId() const {
    return id_;
}

std::string Item::getName() const {
    return name_;
}

double Item::getValue() const {
    return value_;
}

void Item::setValue(double newValue) {
    value_ = newValue;
}

double Item::getDrift() const {
    return drift_;
}

double Item::getVolatility() const {
    return volatility_;
}

void Item::updateValue(double dt) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-1.0, 1.0);

    double Y = dis(gen);
    double sqdt = std::sqrt(dt);
    value_ *= (1.0 + drift_ * dt + volatility_ * sqdt * Y);

    if (value_ < 0.01) {
        value_ = 0.01;
    }
}
