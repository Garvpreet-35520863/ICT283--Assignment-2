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
#include "Map.h"
#include "DataStorage.h"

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
 * - Statistical computations using external statistics module
 *
 * The system is designed using modular programming principles,
 * separating I/O, logic, and statistical processing.
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 11/04/2026
 */

/**
 * @brief Main weather database type.
 *
 * Structure:
 * Year -> Month -> BST of weather records
 */
typedef Map<int, Map<int, Bst<WindRecType>>> WeatherDB;

// CSV AND DATE/TIME UTILITIES

/**
 * @brief Splits a CSV line into individual fields.
 * @param line Input CSV string.
 * @param fields Output vector containing parsed values.
 */
void splitCSV(const string& line, Vector<string>& fields);

/**
 * @brief Parses a date string in DD/MM/YYYY format.
 * @param line Input date string.
 * @param d Output day.
 * @param m Output month.
 * @param y Output year.
 */
void read_date(string& line, int& d, int& m, int& y);

/**
 * @brief Parses a time string in HH:MM format.
 * @param line Input time string.
 * @param h Output hour.
 * @param m Output minute.
 */
void read_time(string& line, int& h, int& m);

// DATA EXTRACTION

/**
 * @brief Extracts column indices from CSV header row.
 * @param headers Vector of column names.
 * @param wastIndex Index of date/time column.
 * @param windIndex Index of wind speed column.
 * @param tempIndex Index of temperature column.
 * @param solarIndex Index of solar radiation column.
 */
void get_column_indices(const Vector<string>& headers,
                        int& wastIndex,
                        int& windIndex,
                        int& tempIndex,
                        int& solarIndex);

/**
 * @brief Splits combined date-time string into Date and Time objects.
 * @param wast Input combined string (date + time).
 * @param d Output Date object.
 * @param t Output Time object.
 */
void SplitDateTime(const string& wast, Date& d, Time& t);

/**
 * @brief Converts wind speed string to numeric value (km/h).
 * @param val Input string.
 * @return Wind speed in km/h.
 */
double ReadWind(const string& val);

/**
 * @brief Converts temperature string to numeric value.
 * @param val Input string.
 * @return Temperature value.
 */
double ReadTemp(const string& val);

/**
 * @brief Converts solar radiation string to numeric value.
 * @param val Input string.
 * @return Solar radiation value.
 */
double ReadSolar(const string& val);

// MENU SYSTEM

/**
 * @brief Main menu handler for user interaction.
 * @param Records Weather dataset.
 * @param choice User menu selection.
 * @param exit Controls program termination.
 */
void menu(WeatherDB& Records, int choice, bool& exit);

/**
 * @brief Gets validated month input from user.
 * @return Month value (1–12).
 */
int get_month();

/**
 * @brief Gets validated year input from user.
 * @return Valid year.
 */
int get_year();

// MENU OPERATIONS

/**
 * @brief Menu Option 1: Wind speed statistics.
 * @param data Weather dataset.
 */
void user_choice_1(WeatherDB& data);

/**
 * @brief Menu Option 2: Temperature statistics per month.
 * @param data Weather dataset.
 */
void user_choice_2(WeatherDB& data);

/**
 * @brief Menu Option 3: Solar radiation totals per month.
 * @param data Weather dataset.
 */
void user_choice_3(WeatherDB& data);

/**
 * @brief Menu Option 4: Combined weather report.
 * @param data Weather dataset.
 */
void user_choice_4(WeatherDB& data);

// TREE UTILITIES

/**
 * @brief Builds a balanced BST from sorted vector.
 */
void intotree(int start, int end,
              Vector<WindRecType>& data,
              Bst<WindRecType>& tree);

/**
 * @brief Extracts all records from BST into vector.
 */
Vector<WindRecType> Retrieve_Record(Bst<WindRecType>& tree);

/**
 * @brief Balances all BSTs inside the weather database.
 */
void Balanced_tree(WeatherDB& Data);

#endif // FUNCTION_H_INCLUDED
