#include "date.h"
#include <cstdlib>   // std::abs
#include <limits>

Date::Date() : month(1), day(1), year(2000) {}

Date::Date(int m, int d, int y) : month(1), day(1), year(2000) {
    setDate(m, d, y);
}

bool Date::isLeapYear(int y) {
    if (y % 400 == 0) return true;
    if (y % 100 == 0) return false;
    return (y % 4 == 0);
}

int Date::daysInMonth(int m, int y) {
    static const int days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m < 1 || m > 12) return 0;
    if (m == 2) return days[1] + (isLeapYear(y) ? 1 : 0);
    return days[m - 1];
}

bool Date::isValid(int m, int d, int y) const {
    if (y < 1) return false;
    if (m < 1 || m > 12) return false;
    int dim = daysInMonth(m, y);
    if (d < 1 || d > dim) return false;
    return true;
}

bool Date::setDate(int m, int d, int y) {
    if (!isValid(m, d, y)) return false;
    month = m; day = d; year = y;
    return true;
}

std::string Date::monthName(int m) {
    static const char* names[12] = {
        "January","February","March","April","May","June",
        "July","August","September","October","November","December"
    };
    if (m < 1 || m > 12) return "Unknown";
    return names[m - 1];
}

void Date::incrementOneDay() {
    day++;
    int dim = daysInMonth(month, year);
    if (day > dim) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
}

void Date::decrementOneDay() {
    day--;
    if (day < 1) {
        month--;
        if (month < 1) {
            month = 12;
            year--;
            if (year < 1) year = 1; // safeguard; your course may not care about year 0
        }
        day = daysInMonth(month, year);
    }
}

Date& Date::operator++() {          // prefix
    incrementOneDay();
    return *this;
}

Date Date::operator++(int) {        // postfix
    Date old = *this;
    incrementOneDay();
    return old;
}

Date& Date::operator--() {          // prefix
    decrementOneDay();
    return *this;
}

Date Date::operator--(int) {        // postfix
    Date old = *this;
    decrementOneDay();
    return old;
}

// Convert a date to a serial day count (days since 0001-01-01)
long long Date::toSerialDays(int m, int d, int y) {
    // Count days in years before y
    long long yy = y - 1;
    long long days = 365LL * yy
        + (yy / 4) - (yy / 100) + (yy / 400);

    // Count days in months before m in year y
    static const int cum[12] = {0,31,59,90,120,151,181,212,243,273,304,334};
    days += cum[m - 1];
    if (m > 2 && isLeapYear(y)) days += 1;

    // Add days in current month
    days += d;

    return days;
}

int Date::operator-(const Date& rhs) const {
    long long a = toSerialDays(month, day, year);
    long long b = toSerialDays(rhs.month, rhs.day, rhs.year);
    long long diff = a - b;
    if (diff < 0) diff = -diff;     // “days between” should be non-negative
    return static_cast<int>(diff);
}

std::ostream& operator<<(std::ostream& os, const Date& dt) {
    // Required output form: "April 18, 2018"
    os << Date::monthName(dt.month) << " " << dt.day << ", " << dt.year;
    return os;
}

std::istream& operator>>(std::istream& is, Date& dt) {
    // Requirement: prompt the user and store in a Date object
    // Accept: m/d/y (with '/' separators)
    int m, d, y;
    char s1, s2;

    std::cout << "Enter a date (MM/DD/YYYY): ";
    if (!(is >> m >> s1 >> d >> s2 >> y) || s1 != '/' || s2 != '/') {
        is.setstate(std::ios::failbit);
        return is;
    }

    if (!dt.setDate(m, d, y)) {
        // Keep stream “good” but inform user; you can also set failbit if your prof prefers
        std::cout << "Invalid date. Date not changed.\n";
    }

    return is;
}

// Optional helpers for your “3 print formats”
void Date::printFormat1(std::ostream& os) const { // MM/DD/YYYY
    os << month << "/" << day << "/" << year;
}

void Date::printFormat2(std::ostream& os) const { // Month D, YYYY
    os << *this; // same as operator<<
}

void Date::printFormat3(std::ostream& os) const { // D Month YYYY
    os << day << " " << monthName(month) << " " << year;
}
