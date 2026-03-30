#include "Payment.h"
#include <sstream>
#include <limits>

using namespace std;

Payment::Payment() : BasePayment(), hireDate() {}

Payment::Payment(string name, double rate, Date date)
    : BasePayment(name, rate), hireDate(date) {}

Payment::Payment(const Payment& other) : BasePayment(other) {
    hireDate = other.hireDate;
    bonusPercent = other.bonusPercent;
    taxPercent = other.taxPercent;
    workedDays = other.workedDays;
    totalDays = other.totalDays;
    accrued = other.accrued;
    withheld = other.withheld;
}

void Payment::Init(string name, double rate, Date date) {
    fullName = name;
    this->rate = rate;
    hireDate = date;
}

void Payment::Read() {
    cout << "Name: ";
    getline(cin >> ws, fullName);

    cout << "Rate: ";
    cin >> rate;

    cout << "Hire date (yyyy mm dd): ";
    cin >> hireDate;

    cout << "Worked days: ";
    cin >> workedDays;

    cout << "Total days: ";
    cin >> totalDays;
}

void Payment::Display() const {
    cout << toString();
}

string Payment::toString() const {
    stringstream ss;
    ss << "Name: " << fullName
        << "\nRate: " << rate
        << "\nDate: " << hireDate
        << "\nWorked days: " << workedDays
        << "\nTotal days: " << totalDays;
    return ss.str();
}

double Payment::calcAccrued() {
    double base = rate * workedDays / totalDays;
    double bonus = base * bonusPercent / 100.0;
    accrued = base + bonus;
    return accrued;
}

double Payment::calcWithheld() {
    double pension = accrued * 0.01;
    double tax = (accrued - pension) * taxPercent / 100.0;
    withheld = pension + tax;
    return withheld;
}

double Payment::calcNet() {
    return calcAccrued() - calcWithheld();
}

int Payment::calcExperience() {
    Date now(2025, 1, 1);
    return now.getYear() - hireDate.getYear();
}

Payment& Payment::operator=(const Payment& other) {
    if (this != &other) {
        BasePayment::operator=(other);
        hireDate = other.hireDate;
        bonusPercent = other.bonusPercent;
        taxPercent = other.taxPercent;
        workedDays = other.workedDays;
        totalDays = other.totalDays;
        accrued = other.accrued;
        withheld = other.withheld;
    }
    return *this;
}

Payment& Payment::operator++() {
    rate++;
    return *this;
}

Payment Payment::operator++(int) {
    Payment temp(*this);
    rate++;
    return temp;
}

Payment& Payment::operator--() {
    rate--;
    return *this;
}

Payment Payment::operator--(int) {
    Payment temp(*this);
    rate--;
    return temp;
}

Payment::operator string() const {
    return toString();
}

ostream& operator<<(ostream& out, const Payment& p) {
    out << p.toString();
    return out;
}

istream& operator>>(istream& in, Payment& p) {
    p.Read();
    return in;
}