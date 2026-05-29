#include "statistics.h"

// Calculates mean (average) of dataset
double calculateMean(const Vector<double>& data) {

    double total = calculateTotal(data);

    // Avoid division by zero risk assumed handled in caller
    return (total / data.get_size());
}

// Calculates total sum of dataset
double calculateTotal(const Vector<double>& data) {

    double total = 0.0;

    // Sum all elements in vector
    for (int i = 0; i < data.get_size(); i++) {
        total += data[i];
    }

    return total;
}

// Calculates sample standard deviation
double calculateStdDev(const Vector<double>& data, double mean) {

    double sum = 0.0;

    // Sum squared differences from mean
    for (int i = 0; i < data.get_size(); i++) {
        sum += pow((data[i] - mean), 2);
    }

    // Sample standard deviation formula (n - 1)
    return sqrt(sum / (data.get_size() - 1));
}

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

// Mean Absolute Deviation (MAD) - Improved & Consistent
double mad(const Vector<double>& v)
{
    int n = v.get_size();

    if (n == 0)
        return 0.0;

    double mean = calculateMean(v);

    // Calculate sum of absolute deviations
    double absSum = 0.0;
    for (int i = 0; i < n; i++)
    {
        absSum += abs(v[i] - mean);
    }

    return absSum / n;
}
