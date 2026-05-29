#ifndef RESULTSTRUCT_H_INCLUDED
#define RESULTSTRUCT_H_INCLUDED

    /**
     * @file ResultStruct.h
     * @brief Data structure for storing computed weather statistics.
     *
     * This header defines a simple transfer object used to pass
     * calculated results between the processing layer and the
     * presentation (I/O) layer.
     *
     * It stores both identifying information (month/year) and
     * computed statistical values used for reporting.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 12/04/2026
     */

    /**
     * @struct ResultStruct
     * @brief Container for monthly weather analysis results.
     *
     * This structure is used to store processed outputs such as:
     * - Mean values (wind speed, temperature)
     * - Sample standard deviations
     * - Total solar radiation
     *
     * It is primarily used by menu functions to format and display results.
     */
struct ResultStruct
{
        /// Month being analysed (1–12)
    int month;

        /// Year being analysed
    int year;

        /// Mean wind speed (km/h)
    double wind_avg;

        /// Sample standard deviation of wind speed
    double wind_sd;

        /// Mean ambient temperature (°C)
    double temp_avg;

        /// Sample standard deviation of temperature
    double temp_sd;

        /// Total solar radiation (kWh/m²)
    double solar_total;

        /// True if dataset contains valid records for this period
    bool hasData;
};

#endif // RESULTSTRUCT_H_INCLUDED
