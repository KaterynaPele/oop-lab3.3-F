#include "BasePayment.h"

BasePayment::BasePayment() : fullName("Unknown"), rate(0) {}

BasePayment::BasePayment(string name, double r) {
    fullName = name;
    rate = r;
}

BasePayment::BasePayment(const BasePayment& other) {
    fullName = other.fullName;
    rate = other.rate;
}

void BasePayment::setName(string name) {
    fullName = name;
}

void BasePayment::setRate(double r) {
    if (r >= 0) rate = r;
}

string BasePayment::getName() const {
    return fullName;
}

double BasePayment::getRate() const {
    return rate;
}

BasePayment& BasePayment::operator=(const BasePayment& other) {
    if (this != &other) {
        fullName = other.fullName;
        rate = other.rate;
    }
    return *this;
}