#pragma once
#include <string>

using namespace std;

class BasePayment {
protected:
    string fullName;
    double rate;

public:
    BasePayment();
    BasePayment(string name, double r);
    BasePayment(const BasePayment& other);

    void setName(string name);
    void setRate(double r);

    string getName() const;
    double getRate() const;

    BasePayment& operator=(const BasePayment& other);
};