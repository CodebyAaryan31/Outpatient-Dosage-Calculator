#include "dose_calculator.h"


// Function 1: Weight-based calculation
double DoseCalculator::calculateDose(
    double weight, const Medicine &medicine)
{
    double doseRate = 10.0;

    double dose = weight * doseRate;

    if (dose > medicine.maximumDailyDose)
    {
        throw DoseException("Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}


// Function 2: Weight and age-based calculation
double DoseCalculator::calculateDose(
    double weight, int age, const Medicine &medicine)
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

    if (dose > medicine.maximumDailyDose)
    {
        throw DoseException("Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}


// Function 3: Weight, age and kidney factor
double DoseCalculator::calculateDose(
    double weight, int age, double kidneyFactor,
    const Medicine &medicine)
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

    if (dose > medicine.maximumDailyDose)
    {
        throw DoseException("Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}
// Calculate total medicine quantity
int DoseCalculator::calculateQuantity(
    double dailyDose, double strength, int days)
{
    if (dailyDose <= 0 || strength <= 0 || days <= 0)
    {
        throw DoseException("Invalid prescription quantity inputs!");
    }

    double unitsPerDay = dailyDose / strength;

    if (unitsPerDay != static_cast<int>(unitsPerDay))
    {
        throw DoseException(
            "Calculated quantity is not a whole number of units!");
    }

    int totalQuantity = static_cast<int>(unitsPerDay) * days;

    return totalQuantity;
}
