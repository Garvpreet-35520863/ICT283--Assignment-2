#ifndef FUNCTION_H_INCLUDED
#define FUNCTION_H_INCLUDED

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

#include "vector.h"
#include "WindRecType.h"
#include "ResultStruct.h"
#include "io.h"
#include "statistics.h"
#include"Map.h"

using namespace std;

    /**
     * @file function.h
     * @brief Core processing and analysis functions for weather dataset.
     *
     * This module provides:
     * - CSV parsing utilities
     * - Date/time extraction
     * - Data conversion helpers
     * - Menu-driven analysis functions
     * - Statistical computations via delegation to statistics module
     *
     * The design follows modular programming principles,
     * separating I/O, logic, and statistics.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 11/04/2026
     */

    // CSV SPLITTING AND DATE READ

    /**
     * @brief Splits a CSV line into individual fields.
     *
     * @param line Input CSV string
     * @param fields Output vector containing parsed values
     */
void splitCSV(const string& line, Vector<string>& fields);

    /**
     * @brief Parses a date string in DD/MM/YYYY format.
     *
     * @param line Input date string
     * @param d Output day
     * @param m Output month
     * @param y Output year
     */
void read_date(string& line, int& d, int& m, int& y);

    /**
     * @brief Parses a time string in HH:MM format.
     *
     * @param line Input time string
     * @param h Output hour
     * @param m Output minute
     */
void read_time(string& line, int& h, int& m);

// DATA EXTRACTION HELPERS

    /**
     * @brief Extracts column indices from CSV header row.
     *
     * @param headers Vector of column names
     * @param wastIndex Index of date/time column
     * @param windIndex Index of wind speed column
     * @param tempIndex Index of temperature column
     * @param solarIndex Index of solar radiation column
     */
void get_column_indices(const Vector<string>& headers,
                        int& wastIndex, int& windIndex,
                        int& tempIndex, int& solarIndex);

    /**
     * @brief Splits combined date-time string into Date and Time objects.
     *
     * @param wast Input combined string (date + time)
     * @param d Output Date object
     * @param t Output Time object
     */
void SplitDateTime(const string& wast, Date& d, Time& t);

    /**
     * @brief Converts wind speed string to numeric value.
     *
     * @param val Input string
     * @return Wind speed as double
     */
double ReadWind(const string& val);

    /**
     * @brief Converts temperature string to numeric value.
     *
     * @param val Input string
     * @return Temperature as double
     */
double ReadTemp(const string& val);

    /**
     * @brief Converts solar radiation string to numeric value.
     *
     * @param val Input string
     * @return Solar radiation as double
     */
double ReadSolar(const string& val);

// MENU SYSTEM

    /**
     * @brief Displays menu and processes user interaction.
     *
     * @param Records Vector containing all weather data
     * @param choice User menu selection
     * @param exit Controls program termination
     */
void menu(Map<int, Map<int, Bst<WindRecType>>>& Records, int choice, bool& exit);

// VALIDATION

    /**
     * @brief Gets validated month input from user.
     *
     * @return Integer month (1–12)
     */
int get_month();

    /**
     * @brief Gets validated year input from user.
     *
     * @return Valid year value
     */
int get_year();

// MENU OPTIONS

    /**
     * @brief Menu Option 1: Wind speed statistics (monthly/yearly).
     *
     * Computes average wind speed and sample standard deviation
     * for a specific month and year.
     *
     * @param data Full dataset
     */
void user_choice_1(Vector<WindRecType>& data);

    /**
     * @brief Menu Option 2: Temperature statistics per month.
     *
     * Computes monthly average temperature and standard deviation.
     *
     * @param data Full dataset
     */
void user_choice_2(Vector<WindRecType>& data);

    /**
     * @brief Menu Option 3: Solar radiation totals per month.
     *
     * Computes total solar radiation for each month of a year.
     *
     * @param data Full dataset
     */
void user_choice_3(Vector<WindRecType>& data);

    /**
     * @brief Menu Option 4: Combined monthly weather report.
     *
     * Produces wind speed, temperature, and solar radiation summary.
     *
     * @param data Full dataset
     */
void user_choice_4(Vector<WindRecType>& data);

void intotree(int start, int end, Vector<Date>& data, Bst<Date>& tree);

#endif // FUNCTION_H_INCLUDED
