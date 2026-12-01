#include "dose_calculator.h"

// Function 1: Weight-based calculation
double DoseCalculator::calculateDose(double weight)
{
    double doseRate = 10.0;

    double dose = weight * doseRate;

    return dose;
}


// Function 2: Weight and age-based calculation
double DoseCalculator::calculateDose(double weight, int age)
{
    double doseRate = 10.0;
    double ageFactor;

    if (age < 12)
    {
        ageFactor = 0.8;
    }
    else if (age < 65)
    {
        ageFactor = 1.0;
    }
    else
    {
        ageFactor = 0.9;
    }

    double dose = weight * doseRate * ageFactor;

    return dose;
}


// Function 3: Weight, age and kidney factor
double DoseCalculator::calculateDose(
    double weight, int age, double kidneyFactor)
{
    double doseRate = 10.0;
    double ageFactor;

    if (age < 12)
    {
        ageFactor = 0.8;
    }
    else if (age < 65)
    {
        ageFactor = 1.0;
    }
    else
    {
        ageFactor = 0.9;
    }

    double dose = weight * doseRate * ageFactor * kidneyFactor;

    return dose;
}