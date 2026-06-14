#ifndef IO_H_INCLUDED
#define IO_H_INCLUDED

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

#include "Map.h"
#include "Bst.h"
#include "vector.h"
#include "WindRecType.h"
#include "ResultStruct.h"

using namespace std;

/**
 * @file io.h
 * @brief Input and output interface layer for weather data analysis system.
 *
 * This module handles:
 * - File input (loading dataset into memory)
 * - User interaction (menu-driven input/output)
 * - Formatted display of computed statistical results
 * - CSV export of processed results
 *
 * It acts as the presentation layer, separating I/O operations
 * from computation and data processing logic.
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 12/04/2026
 */

/**
 * @brief Loads file name(s) from configuration or user input.
 *
 * Reads dataset file names to be processed.
 *
 * @return Vector containing file names.
 */
Vector<string> load_file_name();

/**
 * @brief Loads weather dataset from a CSV file into memory.
 *
 * Reads each line of the file, parses values, and stores them
 * into a structured in-memory database.
 *
 * @param file Input filename.
 * @param wind_rec Weather database structure (year → month → BST).
 * @return True if file was loaded successfully, false otherwise.
 */
bool load_data(string file, Map<int, Map<int, Bst<WindRecType>>>& wind_rec);

//------------------------------------------------------------
// OUTPUT FUNCTIONS
//------------------------------------------------------------

/**
 * @brief Displays results for Menu Option 1 (wind statistics).
 *
 * Outputs average wind speed and sample standard deviation
 * for a selected month and year.
 *
 * @param Result Structure containing computed wind statistics.
 */
void print_menu_1(ResultStruct& Result);

/**
 * @brief Displays results for Menu Option 2 (temperature statistics).
 *
 * Outputs average temperature and sample standard deviation
 * for each month of a selected year.
 *
 * @param Result Structure containing computed temperature statistics.
 * @param year_exist Indicates whether the year exists in dataset.
 */
void print_menu_2(ResultStruct& Result, bool year_exist);

/**
 * @brief Displays results for Menu Option 3 (solar radiation analysis).
 *
 * Outputs correlation/statistical results for wind, temperature,
 * and solar radiation.
 *
 * @param Result Structure containing computed solar values.
 */
void print_menu_3(const ResultStruct& Result);

/**
 * @brief Displays and exports results for Menu Option 4.
 *
 * Outputs combined monthly statistics and writes them to a CSV file.
 *
 * @param Result Vector containing monthly result summaries.
 * @param year Selected year for output.
 */
void print_menu_4(const Vector<ResultStruct>& Result, const int& year);

/**
 * @brief Displays exit message for the program.
 */
void print_menu_5();


/**
 * @brief Converts a numeric month into its corresponding name.
 *
 * @param month Month number (1–12).
 * @return Name of the month as a string.
 */
string getMonthName(int month);

#endif // IO_H_INCLUDED
