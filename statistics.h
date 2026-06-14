#ifndef STATISTICS_H_INCLUDED
#define STATISTICS_H_INCLUDED

#include <cmath>
#include "vector.h"

using namespace std;

/**
 * @file statistics.h
 * @brief Provides generic statistical functions for numeric datasets.
 *
 * This module contains reusable statistical functions such as mean,
 * total, standard deviation, mean absolute deviation, and Pearson
 * correlation coefficient.
 *
 * These functions operate on Vector<double> and are independent of
 * application-specific logic, making them reusable across different
 * datasets (e.g., wind speed, temperature, solar radiation).
 *
 * @author Garvpreet Singh
 * @version 1.0
 * @date 2026
 */

/**
 * @brief Calculates the arithmetic mean of a dataset.
 *
 * Computes the average value of all elements in the vector.
 *
 * @param data Vector of numeric values
 * @return Mean of the dataset
 *
 * @pre data must contain at least one element
 */
double calculateMean(const Vector<double>& data);

/**
 * @brief Calculates the total sum of a dataset.
 *
 * Computes the sum of all values in the vector.
 * Commonly used for cumulative measurements such as solar radiation.
 *
 * @param data Vector of numeric values
 * @return Sum of all elements (0 if empty)
 */
double calculateTotal(const Vector<double>& data);

/**
 * @brief Calculates the sample standard deviation.
 *
 * Uses the formula:
 * sqrt( Σ(x - mean)^2 / (n - 1) )
 *
 * Measures variability in the dataset.
 *
 * @param data Vector of numeric values
 * @param mean Precomputed mean of dataset
 * @return Sample standard deviation
 *
 * @pre data must contain at least two elements
 */
double calculateStdDev(const Vector<double>& data, double mean);

/**
 * @brief Calculates Mean Absolute Deviation (MAD).
 *
 * Measures average absolute distance from the mean.
 *
 * @param v Vector of numeric values
 * @return Mean absolute deviation
 *
 * @pre data must contain at least one element
 */
double mad(const Vector<double>& v);

/**
 * @brief Computes Pearson correlation coefficient (sPCC).
 *
 * Measures linear correlation between two datasets:
 * - +1 → perfect positive correlation
 * - 0  → no correlation
 * - -1 → perfect negative correlation
 *
 * @param x First dataset
 * @param y Second dataset
 * @return Correlation coefficient
 *
 * @pre x and y must have same size and at least two elements
 */
double sPCC(const Vector<double>& x, const Vector<double>& y);

#endif // STATISTICS_H_INCLUDED
