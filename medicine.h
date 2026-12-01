#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>

using namespace std;

struct Medicine
{
    string name;
    double strength;
    string form;
    const double maximumDailyDose;

    Medicine(string medicineName, double medicineStrength,
            string medicineForm, double maxDose)
        : name(medicineName),
          strength(medicineStrength),
          form(medicineForm),
          maximumDailyDose(maxDose)
    {
    }
};

#endif