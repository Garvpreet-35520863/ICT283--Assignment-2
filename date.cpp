#include "Date.h"

// Default constructor
// Initializes date to 1/1/2000
Date::Date()
{
    day = 1;
    month = 1;
    year = 2000;
}

// Parameterized constructor
// Sets date with basic validation
Date::Date(int d, int m, int y)
{
    // Year check (must be positive)
    if (y > 0)
        year = y;
    else
        year = 2000; // default year

    // Month check (valid range 1�12)
    if (m >= 1 && m <= 12)
        month = m;
    else
        month = 1; // default month

    // Day check (basic range 1�31, not month-specific)
    if (d >= 1 && d <= 31)
        day = d;
    else
        day = 1; // default day
}

// Setter for day
void Date::setDay(int d) { day = d; }

// Setter for month
void Date::setMonth(int m) { month = m; }

// Setter for year
void Date::setYear(int y) { year = y; }

// Getter for day
int Date::getDay() const { return day; }

// Getter for month
int Date::getMonth() const { return month; }

// Getter for year
int Date::getYear() const { return year; }

bool Date::operator==(const Date& other) const {
    return day == other.day &&
           month == other.month &&
           year == other.year;
}

bool Date::operator<(const Date& other) const {

    if (year != other.year)
        return year < other.year;

    if (month != other.month)
        return month < other.month;

    return day < other.day;
}

bool Date::operator>(const Date& other) const {

    if (year != other.year)
        return year > other.year;

    if (month != other.month)
        return month > other.month;

    return day > other.day;
}

// Destructor
Date::~Date() {}
