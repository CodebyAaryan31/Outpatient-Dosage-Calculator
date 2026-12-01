#include "dose_calculator.h"

// =========================================
// FUNCTION 1: WEIGHT-BASED CALCULATION
// =========================================

double DoseCalculator::calculateDose(
    double weight,
    const Medicine &medicine)
{
    if (weight <= 0)
    {
        throw DoseException("Weight must be greater than zero!");
    }

    double doseRate = 10.0;

    double dose = weight * doseRate;

    if (dose > medicine.maximumDailyDose)
    {
        throw DoseException(
            "Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}

// =========================================
// FUNCTION 2: WEIGHT + AGE CALCULATION
// =========================================

double DoseCalculator::calculateDose(
    double weight,
    int age,
    const Medicine &medicine)
{
    if (weight <= 0 || age <= 0)
    {
        throw DoseException("Invalid patient information!");
    }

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
        throw DoseException(
            "Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}

// =========================================
// FUNCTION 3: WEIGHT + AGE + KIDNEY FACTOR
// =========================================

double DoseCalculator::calculateDose(
    double weight,
    int age,
    double kidneyFactor,
    const Medicine &medicine)
{
    if (weight <= 0 || age <= 0)
    {
        throw DoseException("Invalid patient information!");
    }

    if (kidneyFactor <= 0 || kidneyFactor > 1)
    {
        throw DoseException("Invalid kidney function factor!");
    }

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
        throw DoseException(
            "Calculated dose exceeds maximum daily dose!");
    }

    return dose;
}

// =========================================
// FUNCTION 4: QUANTITY CALCULATION
// =========================================

double DoseCalculator::calculateQuantity(
    double dailyDose,
    double strength,
    int days)
{
    if (dailyDose <= 0 || strength <= 0 || days <= 0)
    {
        throw DoseException(
            "Invalid prescription quantity inputs!");
    }

    double unitsPerDay = dailyDose / strength;

    double totalQuantity = unitsPerDay * days;

    return totalQuantity;
}