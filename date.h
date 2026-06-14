#ifndef DATE_H
#define DATE_H

#include <iostream>
using namespace std;

    /**
     * @file date.h
     * @brief Custom Date class to store day, month and year.
     * @param T Data type stored in the node
     * @class Date
     * @brief Represents a calendar date (day, month, year).
     *
     * This class is used to store and manage date information for
     * weather records and supports basic comparison operations.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/04/2026
     */
class Date
{
public:

    /**
     * @brief Default constructor.
     *
     * Initializes the date to a default invalid/zero state.
     */
    Date();

    /**
     * @brief Parameterized constructor.
     * @param d Day of month.
     * @param m Month of year.
     * @param y Year value.
     */
    Date(int d, int m, int y);

    /**
     * @brief Sets the day value.
     * @param d Day of month.
     */
    void setDay(int d);

    /**
     * @brief Sets the month value.
     * @param m Month of year.
     */
    void setMonth(int m);

    /**
     * @brief Sets the year value.
     * @param y Year value.
     */
    void setYear(int y);

    /**
     * @brief Gets the day value.
     * @return Day of month.
     */
    int getDay() const;

    /**
     * @brief Gets the month value.
     * @return Month of year.
     */
    int getMonth() const;

    /**
     * @brief Gets the year value.
     * @return Year value.
     */
    int getYear() const;

    /**
     * @brief Destructor.
     */
    ~Date();

    /**
     * @brief Equality comparison operator.
     * @param other Date to compare with.
     * @return true if dates are equal.
     */
    bool operator==(const Date& other) const;

    /**
     * @brief Less-than comparison operator.
     * @param other Date to compare with.
     * @return true if this date is earlier than other.
     */
    bool operator<(const Date& other) const;

    /**
     * @brief Greater-than comparison operator.
     * @param other Date to compare with.
     * @return true if this date is later than other.
     */
    bool operator>(const Date& other) const;

private:

    /// Day of month
    int day;

    /// Month of year
    int month;

    /// Year value
    int year;
};

#endif
