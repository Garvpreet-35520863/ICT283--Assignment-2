#ifndef WIND_REC_TYPE_H
#define WIND_REC_TYPE_H

#include "Date.h"
#include "Time.h"

    /**
     * @file WindRecType.h
     * @brief Stores one complete weather record from the dataset.
     *
     * Each record represents a single timestamped sensor reading.
     * This is a pure data structure (Model layer).
     */

     /**
     * @struct WindRecType
     * @brief Container for date, time, speed, temp and solar.
     */
struct WindRecType
{
    Date d;      ///< Date of reading
    Time t;      ///< Time of reading
    double speed; ///< Wind speed (m/s or converted later to km/h)
    double temp;  ///< Ambient air temperature (°C)
    double solar; ///< Solar radiation (W/m^2 or converted later)
};

inline bool operator<(const WindRecType& a, const WindRecType& b) {
    if (a.d < b.d) return true;
    if (a.d > b.d) return false;
    return a.t < b.t;
}
inline bool operator>(const WindRecType& a, const WindRecType& b) {
    if (a.d > b.d) return true;
    if (a.d < b.d) return false;
    return a.t > b.t;
}

#endif
