#include "Time.h"

// Default constructor
// Initializes time to 00:00
Time::Time()
{
    hour = 0;
    minute = 0;
}

// Parameterized constructor
// Sets time with basic validation
Time::Time(int h, int m)
{
    // Validate hour (0–23)
    if (h >= 0 && h < 24)
        hour = h;
    else
        hour = 0;   // default

    // Validate minute (0–59)
    if (m >= 0 && m < 60)
        minute = m;
    else
        minute = 0; // default
}

// Setter for hour
void Time::setHour(int h) {
     hour = h;
}

// Setter for minute
void Time::setMinute(int m) {
     minute = m;
}

// Getter for hour
int Time::getHour() const {
     return hour;
}

// Getter for minute
int Time::getMinute() const {
     return minute;
}
