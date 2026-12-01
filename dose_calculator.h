#ifndef DOSE_CALCULATOR_H
#define DOSE_CALCULATOR_H

#include "medicine.h"
#include "patient.h"
#include "dose_exception.h"

class DoseCalculator
{
public:
    double calculateDose(double weight, const Medicine &medicine);

    double calculateDose(
        double weight,
        int age,
        const Medicine &medicine);

    double calculateDose(
        double weight,
        int age,
        double kidneyFactor,
        const Medicine &medicine);

    double calculateQuantity(
        double dailyDose,
        double strength,
        int days);
};

#endif