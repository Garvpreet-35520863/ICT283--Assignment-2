#ifndef DATE_H
#define DATE_H

#include <iostream>
using namespace std;

    /**
     * @file date.h
     * @brief Represents a calendar date (day, month, year).
     *
     * This class is used to store and manage date information for
     * weather records. It provides basic getters and setters for
     * day, month, and year values.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 1/04/2026
     */

     /**
     * @class Date
     * @brief Stores date in d,m and y format.
     *
     * Used to represent the date at which a weather reading was taken.
     */
class Date
{
public:

        /**
         * @brief Default constructor
         *
         * Initializes date values to default (typically 0 or invalid state).
         */
    Date();

        /**
         * @brief Parameterized constructor
         * @param d Day of month
         * @param m Month of year
         * @param y Year value
         */
    Date(int d, int m, int y);

        /**
         * @brief Sets the day value
         * @param d Day of month
         */
    void setDay(int d);

        /**
         * @brief Sets the month value
         * @param m Month of year
         */
    void setMonth(int m);

        /**
         * @brief Sets the year value
         * @param y Year value
         */
    void setYear(int y);

        /**
         * @brief Gets the day value
         * @return Day of month
         */
    int getDay() const;

        /**
         * @brief Gets the month value
         * @return Month of year
         */
    int getMonth() const;

        /**
         * @brief Gets the year value
         * @return Year value
         */
    int getYear() const;

        /**
         * @brief Destructor
         */
    ~Date();

    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;


private:
    int day;   ///< Day of month
    int month; ///< Month of year
    int year;  ///< Year value
};

#endif
