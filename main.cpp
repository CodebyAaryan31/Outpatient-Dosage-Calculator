#include <iostream>

#include "medicine.h"
#include "patient.h"
#include "dose_calculator.h"
#include "dose_exception.h"

using namespace std;

int main()
{
    cout << "========================================" << endl;
    cout << "   OUTPATIENT PRESCRIPTION CALCULATOR" << endl;
    cout << "========================================" << endl;

    Medicine medicine1("Paracetamol", 500, "Tablet", 3000);

    Patient patient1("Rahul Sharma", "P101", 25, 65);

    DoseCalculator calculator;

    cout << "\nPATIENT DETAILS" << endl;
    cout << "------------------------" << endl;

    cout << "Patient Name: " << patient1.getName() << endl;
    cout << "Patient ID: " << patient1.getPatientID() << endl;
    cout << "Age: " << patient1.getAge() << " years" << endl;
    cout << "Weight: " << patient1.getWeight() << " kg" << endl;

    cout << "\nMEDICINE DETAILS" << endl;
    cout << "------------------------" << endl;

    cout << "Medicine Name: " << medicine1.name << endl;
    cout << "Strength: " << medicine1.strength << " mg" << endl;
    cout << "Form: " << medicine1.form << endl;

    cout << "Maximum Daily Dose: "
         << medicine1.maximumDailyDose << " mg" << endl;

    cout << "\nDOSAGE CALCULATIONS" << endl;
    cout << "------------------------" << endl;

    try
    {
        
        double dose1 = calculator.calculateDose(
            20, medicine1);

        cout << "Weight-based dose: "
             << dose1 << " mg" << endl;

        double dose2 = calculator.calculateDose(
            20, 8, medicine1);

        cout << "Weight + age-based dose: "
             << dose2 << " mg" << endl;

        double dose3 = calculator.calculateDose(
            20, 8, 0.7, medicine1);

        cout << "Weight + age + kidney-based dose: "
             << dose3 << " mg" << endl;

        int duration = 5;

        int totalQuantity = calculator.calculateQuantity(dose1, medicine1.strength, duration);

    cout << "\nPRESCRIPTION QUANTITY" << endl;
cout << "------------------------" << endl;

cout << "Daily dose: " << dose1 << " mg" << endl;

cout << "Medicine strength: "
     << medicine1.strength << " mg" << endl;

cout << "Duration: " << duration << " days" << endl;

cout << "Total quantity required: "
     << totalQuantity << " "
     << medicine1.form << "(s)" << endl;

    }
    catch (DoseException &e)
    {
        cout << "\nDOSAGE REJECTED!" << endl;
        cout << "Reason: " << e.what() << endl;
    }

    return 0;
}