#include <iostream>
#include "medicine.h"

using namespace std;

int main()
{
    cout << "========================================" << endl;
    cout << "   OUTPATIENT PRESCRIPTION CALCULATOR" << endl;
    cout << "========================================" << endl;

    Medicine medicine1("Paracetamol", 500, "Tablet", 3000);

    cout << "\nMedicine Details" << endl;
    cout << "------------------------" << endl;

    cout << "Name: " << medicine1.name << endl;
    cout << "Strength: " << medicine1.strength << " mg" << endl;
    cout << "Form: " << medicine1.form << endl;
    cout << "Maximum Daily Dose: "
         << medicine1.maximumDailyDose << " mg" << endl;

    return 0;
}