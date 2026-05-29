#ifndef TIME_H
#define TIME_H

    /**
     * @file Time.h
     * @brief Represents time in hours and minutes.
     *
     * This class stores and manages time values used in weather
     * records. It provides basic setters and getters for hour
     * and minute components.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 4/04/2026
     */

    /**
     * @class Time
     * @brief Stores a time value in 24-hour format.
     *
     * Used to represent the time at which a weather reading was taken.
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
         * Initializes time to default values (typically 00:00).
         */
    Time();

        /**
         * @brief Parameterized constructor
         * @param h Hour value
         * @param m Minute value
         */
    Time(int h, int m);

        /**
         * @brief Sets hour value
         * @param h Hour (0–23)
         */
    void setHour(int h);

        /**
         * @brief Sets minute value
         * @param m Minute (0–59)
         */
    void setMinute(int m);

        /**
         * @brief Gets hour value
         * @return Hour (0–23)
         */
    int getHour() const;

        /**
         * @brief Gets minute value
         * @return Minute (0–59)
         */
    int getMinute() const;
};

#endif
