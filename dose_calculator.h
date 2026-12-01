#ifndef DOSE_CALCULATOR_H
#define DOSE_CALCULATOR_H

#include "medicine.h"
#include "patient.h"

class DoseCalculator
{
public:

    double calculateDose(double weight);

    double calculateDose(double weight, int age);

    double calculateDose(double weight, int age, double kidneyFactor);
};

#endif