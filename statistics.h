#ifndef STATISTICS_H_INCLUDED
#define STATISTICS_H_INCLUDED

#include <cmath>
#include "vector.h"

using namespace std;

/**
 * @file statistics.h
 * @brief Provides generic statistical functions for numeric datasets.
 *
 * This module contains reusable functions to compute basic statistics
 * such as mean, total, and sample standard deviation. The functions
 * operate on Vector<double> and are independent of application-specific
 * data types, allowing reuse across different datasets (e.g., wind speed,
 * temperature, solar radiation).
 *
 * These functions are used by higher-level processing modules to perform
 * analysis on extracted numeric values.
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 2026
 */

/**
 * @brief Calculates the mean (average) of a dataset.
 *
 * Computes the arithmetic mean of all values stored in the vector.
 *
 * @param data Vector containing numeric values
 * @return Mean value of the dataset
 *
 * @pre data must contain at least one element
 * @post Returns the computed average of the values
 */
double calculateMean(const Vector<double>& data);

/**
 * @brief Calculates the total sum of a dataset.
 *
 * Adds all values in the vector and returns the total.
 * Typically used for cumulative measurements such as solar radiation.
 *
 * @param data Vector containing numeric values
 * @return Sum of all values in the dataset
 *
 * @pre data may be empty (returns 0 if empty)
 * @post Returns the total sum of values
 */
double calculateTotal(const Vector<double>& data);

/**
 * @brief Calculates the sample standard deviation of a dataset.
 *
 * Computes the standard deviation using the sample formula:
 * sqrt( sum((x - mean)^2) / (n - 1) )
 *
 * This measures the spread or variability of the dataset.
 *
 * @param data Vector containing numeric values
 * @param mean Precomputed mean of the dataset
 * @return Sample standard deviation
 *
 * @pre data must contain at least two elements
 * @post Returns the standard deviation of the values
 */
double calculateStdDev(const Vector<double>& data, double mean);
double mad(const Vector<double>& v);
double sPCC(const Vector<double>& x, const Vector<double>& y);

#endif // STATISTICS_H_INCLUDED
