#ifndef RESULTSTRUCT_H_INCLUDED
#define RESULTSTRUCT_H_INCLUDED

/**
 * @file ResultStruct.h
 * @brief Data structure for storing computed weather statistics.
 *
 * This structure acts as a transfer object between the processing layer
 * and the presentation (I/O) layer. It stores both identifying fields
 * (month/year) and computed statistical results used for reporting.
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 12/04/2026
 */

/**
 * @struct ResultStruct
 * @brief Container for monthly weather analysis results.
 *
 * Stores computed outputs such as:
 * - Mean wind speed and temperature
 * - Standard deviation values
 * - Mean absolute deviation values
 * - Total solar radiation
 * - Correlation coefficients between variables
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

    /// Correlation between wind speed and temperature
    float S_T;

    /// Correlation between wind speed and solar radiation
    float S_R;

    /// Correlation between temperature and solar radiation
    float T_R;

    /// True if dataset contains valid records for this period
    bool hasData;

    /// Mean absolute deviation of wind speed
    double wind_mad;

    /// Mean absolute deviation of temperature
    double temp_mad;
};

#endif // RESULTSTRUCT_H_INCLUDED
