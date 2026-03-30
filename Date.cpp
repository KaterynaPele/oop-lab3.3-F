#define _CRT_SECURE_NO_WARNINGS
#include "Date.h"
#include <sstream>

Date::Date() : year(2000), month(1), day(1) {}

Date::Date(unsigned int y, unsigned int m, unsigned int d) {
    Init(y, m, d);
}

Date::Date(const string& str) {
    int result = sscanf(str.c_str(), "%u.%u.%u", &year, &month, &day);

    if (result != 3) {
        year = 2000;
        month = 1;
        day = 1;
    }
}

Date::Date(const Date& other) {
    year = other.year;
    month = other.month;
    day = other.day;
}

void Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    year = y;
    month = (m >= 1 && m <= 12) ? m : 1;
    day = (d >= 1 && d <= 31) ? d : 1;
}

void Date::Read() {
    cout << "Enter date (yyyy mm dd): ";
    cin >> year >> month >> day;
}

void Date::Display() const {
    cout << toString();
}

string Date::toString() const {
    stringstream ss;
    ss << year << "." << month << "." << day;
    return ss.str();
}

unsigned int Date::getYear() const { return year; }
unsigned int Date::getMonth() const { return month; }
unsigned int Date::getDay() const { return day; }

void Date::setYear(unsigned int y) { year = y; }
void Date::setMonth(unsigned int m) { if (m >= 1 && m <= 12) month = m; }
void Date::setDay(unsigned int d) { if (d >= 1 && d <= 31) day = d; }

bool Date::isLeap() const {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysBetween(const Date& other) const {
    return abs((int)year - (int)other.year) * 365;
}

Date& Date::operator=(const Date& other) {
    if (this != &other) {
        year = other.year;
        month = other.month;
        day = other.day;
    }
    return *this;
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

Date Date::operator+(int days) const {
    return Date(year, month, day + days);
}

Date Date::operator-(int days) const {
    return Date(year, month, day - days);
}

Date::operator string() const {
    return toString();
}

ostream& operator<<(ostream& out, const Date& d) {
    out << d.toString();
    return out;
}

istream& operator>>(istream& in, Date& d) {
    in >> d.year >> d.month >> d.day;
    return in;
}