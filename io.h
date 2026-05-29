#ifndef IO_H_INCLUDED
#define IO_H_INCLUDED

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include"Map.h"
#include"Bst.h"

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
     * It acts as the presentation layer, separating user I/O
     * from computation and data processing logic.
     *
     * @author Garvpreet Singh
     * @version 1.0
     * @date 12/04/2026
     */

    // FILE INPUT

    /**
     * @brief Prompts the user for a filename.
     *
     * Ensures the user provides a valid file name for dataset loading.
     *
     * @return Vector of Name of the file entered by the user
     */
Vector<string> load_file_name();

    /**
     * @brief Loads weather dataset from a CSV file into memory.
     *
     * Reads each line of the file, parses values, and stores them
     * in a vector of WindRecType records.
     *
     * @param file Input filename
     * @param wind_rec Vector storing all weather records
     * @return True if file opened pr false if error opening file
     */
bool load_data (string file , Map<int, Map<int, Bst<WindRecType>>>& wind_rec);

// OUTPUT FUNCTIONS

    /**
     * @brief Displays results for Menu Option 1 (wind statistics).
     *
     * Outputs average wind speed and sample standard deviation
     * for a selected month and year.
     *
     * @param Result Structure containing computed wind statistics
     */
void print_menu_1(ResultStruct& Result);

    /**
     * @brief Displays results for Menu Option 2 (temperature statistics).
     *
     * Outputs average ambient temperature and sample standard deviation
     * for each month of a selected year.
     *
     * @param Result Structure containing computed temperature statistics
     */
void print_menu_2(ResultStruct& Result);

    /**
     * @brief Displays results for Menu Option 3 (solar radiation totals).
     *
     * Outputs total solar radiation for each month of a selected year.
     *
     * @param Result Structure containing computed solar radiation values
     */
void print_menu_3(ResultStruct& Result);

    /**
     * @brief Displays and exports results for Menu Option 4.
     *
     * Outputs combined monthly statistics (wind, temperature, solar)
     * and writes results to a CSV file.
     *
     * @param Result Structure containing all computed values
     * @param output Output file stream for CSV export
     */
void print_menu_4(ResultStruct& Result, ofstream& output);

// UTILITY FUNCTIONS

    /**
     * @brief Converts a numeric month into its corresponding name.
     *
     * @param month Month number (1–12)
     * @return Name of the month as a string
     */
string getMonthName(int month);

#endif // IO_H_INCLUDED
