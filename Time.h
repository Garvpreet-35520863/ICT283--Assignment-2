#ifndef TIME_H
#define TIME_H

/**
 * @file Time.h
 * @brief Represents time in hours and minutes.
 *
 * This class stores and manages time values used in weather records.
 * It provides basic functionality for setting and retrieving time
 * in 24-hour format.
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 4/04/2026
 */

/**
 * @class Time
 * @brief Represents a time value in 24-hour format.
 *
 * Used to store the timestamp of a weather reading.
 */
class Time
{
private:

    /// Hour value (0–23)
    int hour;

    /// Minute value (0–59)
    int minute;

public:

    /**
     * @brief Default constructor
     *
     * Initializes time to 00:00.
     */
    Time();

    /**
     * @brief Parameterized constructor
     * @param h Hour value (0–23)
     * @param m Minute value (0–59)
     */
    Time(int h, int m);

    /**
     * @brief Sets the hour value
     * @param h Hour (0–23)
     */
    void setHour(int h);

    /**
     * @brief Sets the minute value
     * @param m Minute (0–59)
     */
    void setMinute(int m);

    /**
     * @brief Gets the hour value
     * @return Hour (0–23)
     */
    int getHour() const;

    /**
     * @brief Gets the minute value
     * @return Minute (0–59)
     */
    int getMinute() const;

    /**
     * @brief Less-than comparison operator
     *
     * Compares time based on hour first, then minute.
     *
     * @param other Another Time object
     * @return true if this time is earlier than other
     */
    bool operator<(const Time& other) const;

    /**
     * @brief Greater-than comparison operator
     *
     * Compares time based on hour first, then minute.
     *
     * @param other Another Time object
     * @return true if this time is later than other
     */
    bool operator>(const Time& other) const;
};

#endif // TIME_H
