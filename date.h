#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

class Date {
private:
    int month; // 1-12
    int day;   // 1-31 (validated per month/year)
    int year;  // >= 1

    static bool isLeapYear(int y);
    static int daysInMonth(int m, int y);
    bool isValid(int m, int d, int y) const;

    void incrementOneDay();
    void decrementOneDay();

    // Used for subtraction (days between two dates)
    static long long toSerialDays(int m, int d, int y);

    static std::string monthName(int m);

public:
    Date();                 // default constructor
    Date(int m, int d, int y);

    bool setDate(int m, int d, int y);

    // Example “3 formats” you can use in your test plan
    void printFormat1(std::ostream& os = std::cout) const; // MM/DD/YYYY
    void printFormat2(std::ostream& os = std::cout) const; // Month D, YYYY
    void printFormat3(std::ostream& os = std::cout) const; // D Month YYYY

    // Operator overloads required
    Date& operator++();      // prefix ++
    Date operator++(int);    // postfix ++
    Date& operator--();      // prefix --
    Date operator--(int);    // postfix --
    int operator-(const Date& rhs) const; // days between (non-negative)

    // Stream operators
    friend std::ostream& operator<<(std::ostream& os, const Date& dt);
    friend std::istream& operator>>(std::istream& is, Date& dt);
};

#endif
