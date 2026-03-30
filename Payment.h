#pragma once
#include "BasePayment.h"
#include "Date.h"
#include <string>
#include <iostream>

using namespace std;

class Payment : public BasePayment {
private:
    Date hireDate;

    double bonusPercent = 10;
    double taxPercent = 13;

    int workedDays = 0;
    int totalDays = 0;

    double accrued = 0;
    double withheld = 0;

public:
    Payment();
    Payment(string name, double rate, Date date);
    Payment(const Payment& other);

    void Init(string name, double rate, Date date);
    void Read();
    void Display() const;
    string toString() const;

    double calcAccrued();
    double calcWithheld();
    double calcNet();
    int calcExperience();

    Payment& operator=(const Payment& other);

    Payment& operator++();
    Payment operator++(int);

    Payment& operator--();
    Payment operator--(int);

    operator string() const;

    friend ostream& operator<<(ostream& out, const Payment& p);
    friend istream& operator>>(istream& in, Payment& p);
};