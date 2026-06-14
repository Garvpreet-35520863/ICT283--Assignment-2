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
    // Year validation (must be positive)
    if (y > 0)
        year = y;
    else
        year = 2000; // default year

    // Month validation (1 to 12)
    if (m >= 1 && m <= 12)
        month = m;
    else
        month = 1; // default month

    // Day validation (basic 1 to 31 check)
    if (d >= 1 && d <= 31)
        day = d;
    else
        day = 1; // default day
}

// Set day value
void Date::setDay(int d)
{
    if (d < 1 || d > 31)
    {
        day = 1;
        return;
    }
    day = d;
}

// Set month value
void Date::setMonth(int m)
{
    if (m < 1 || m > 12)
    {
        month = 1;
        return;
    }
    month = m;
}

// Set year value
void Date::setYear(int y)
{
    if (y < 1)
    {
        year = 1;
        return;
    }
    year = y;
}

// Get day
int Date::getDay() const
{
    return day;
}

// Get month
int Date::getMonth() const
{
    return month;
}

// Get year
int Date::getYear() const
{
    return year;
}

// Equality operator
bool Date::operator==(const Date& other) const
{
    return (day == other.day &&
            month == other.month &&
            year == other.year);
}

// Less-than operator
bool Date::operator<(const Date& other) const
{
    if (year != other.year)
        return year < other.year;

    if (month != other.month)
        return month < other.month;

    return day < other.day;
}

// Greater-than operator
bool Date::operator>(const Date& other) const
{
    if (year != other.year)
        return year > other.year;

    if (month != other.month)
        return month > other.month;

    return day > other.day;
}

// Destructor
Date::~Date()
{
    // Nothing to clean up
}
