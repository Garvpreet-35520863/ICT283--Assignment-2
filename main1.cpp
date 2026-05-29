#include <iostream>
#include <cmath>
#include "vector.h"

using namespace std;

double sPCC(const Vector<double>& x, const Vector<double>& y) {
    int n = x.get_size();

    if (n != y.get_size() || n == 0) {
        return 0.0;
    }

    double meanX = 0.0, meanY = 0.0;

    for (int i = 0; i < n; i++) {
        meanX += x[i];
        meanY += y[i];
    }

    meanX /= n;
    meanY /= n;

    double numerator = 0.0;
    double denomX = 0.0;
    double denomY = 0.0;

    for (int i = 0; i < n; i++) {
        double dx = x[i] - meanX;
        double dy = y[i] - meanY;

        numerator += dx * dy;
        denomX += dx * dx;
        denomY += dy * dy;
    }

    double denominator = sqrt(denomX * denomY);

    if (denominator == 0.0) {
        return 0.0;
    }

    return numerator / denominator;
}


double mad(const Vector<double>& v)
{
    if (v.size() == 0)
        return 0.0;   // or throw an exception - your choice

    // Step 1: Calculate the mean
    double sum = 0.0;
    for (int i = 0; i < v.size(); ++i)
    {
        sum += v[i];
    }
    double mean = sum / v.size();

    // Step 2: Calculate sum of absolute deviations
    double absSum = 0.0;
    for (int i = 0; i < v.size(); ++i)
    {
        absSum += std::abs(v[i] - mean);
    }

    // Step 3: Return average of absolute deviations
    return absSum / v.size();
}
