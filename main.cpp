#include <iostream>
#include <iomanip>
#include <string>

#include "medicine.h"
#include "patient.h"
#include "dose_calculator.h"
#include "dose_exception.h"

using namespace std;

// =============================================
// FUNCTION: DISPLAY PRESCRIPTION
// =============================================

void displayPrescription(
    const Patient &patient,
    const Medicine &medicine,
    double dose,
    int duration,
    double quantity,
    int prescriptionNumber)
{
    cout << "\n";
    cout << "==================================================\n";
    cout << "              CITY HEALTH CLINIC\n";
    cout << "             PRESCRIPTION SHEET\n";
    cout << "==================================================\n";

    cout << "\nPrescription ID : RX"
         << setw(3) << setfill('0')
         << prescriptionNumber << setfill(' ');

    cout << "\n\n--------------- PATIENT DETAILS ------------------\n";

    cout << "Patient Name    : " << patient.getName() << endl;
    cout << "Patient ID      : " << patient.getPatientID() << endl;
    cout << "Age             : " << patient.getAge() << " years" << endl;
    cout << "Weight          : " << patient.getWeight() << " kg" << endl;

    cout << "\n--------------- MEDICINE DETAILS -----------------\n";

    cout << "Medicine Name   : " << medicine.name << endl;
    cout << "Strength        : " << medicine.strength << " mg" << endl;
    cout << "Form            : " << medicine.form << endl;

    cout << "\n--------------- DOSAGE DETAILS -------------------\n";

    cout << fixed << setprecision(2);

    cout << "Daily Dose      : " << dose << " mg" << endl;
    cout << "Duration        : " << duration << " days" << endl;
    cout << "Total Quantity  : " << quantity << " units" << endl;

    cout << "\n==================================================\n";
    cout << "           PRESCRIPTION GENERATED\n";
    cout << "==================================================\n";
}

// =============================================
// FUNCTION: RUN TEST CASE
// =============================================

void runTestCase(
    int testNumber,
    string testName,
    Patient &patient,
    Medicine &medicine,
    DoseCalculator &calculator)
{
    cout << "\n\n";
    cout << "##################################################\n";
    cout << "                 TEST CASE " << testNumber << endl;
    cout << "##################################################\n";

    cout << "Test Name: " << testName << endl;

    try
    {
        double dose = 0;

        // Test 1: Weight-based calculation
        if (testNumber == 1)
        {
            dose = calculator.calculateDose(
                patient.getWeight(),
                medicine);
        }

        // Test 2: Weight + Age calculation
        else if (testNumber == 2)
        {
            dose = calculator.calculateDose(
                patient.getWeight(),
                patient.getAge(),
                medicine);
        }

        // Test 3: Deliberately exceeding maximum dose
        else if (testNumber == 3)
        {
            dose = calculator.calculateDose(
                500,
                medicine);
        }

        cout << "\nCalculated Dose: "
             << fixed << setprecision(2)
             << dose << " mg" << endl;

        int duration = 5;

        double quantity = calculator.calculateQuantity(
            dose,
            medicine.strength,
            duration);

        cout << "Duration: " << duration << " days" << endl;

        cout << "Calculated Quantity: "
             << quantity << " units" << endl;

        displayPrescription(
            patient,
            medicine,
            dose,
            duration,
            quantity,
            testNumber);
    }

    catch (DoseException &e)
    {
        cout << "\n!!! DOSAGE REJECTED !!!" << endl;
        cout << "Reason: " << e.what() << endl;

        cout << "\nPrescription was not generated." << endl;
    }
}

// =============================================
// MAIN FUNCTION
// =============================================

int main()
{
    cout << "==================================================\n";
    cout << "       OUTPATIENT PRESCRIPTION CALCULATOR\n";
    cout << "==================================================\n";

    Medicine medicine1(
        "Paracetamol",
        500,
        "Tablet",
        3000);

    Patient patient1(
        "Rahul Sharma",
        "P101",
        25,
        65);

    DoseCalculator calculator;

    cout << "\nPROJECT DEMONSTRATION MODE\n";
    cout << "Running three sample test cases...\n";

    // Test Case 1
    runTestCase(
        1,
        "Weight-Based Dosage",
        patient1,
        medicine1,
        calculator);

    // Test Case 2
    runTestCase(
        2,
        "Weight + Age-Based Dosage",
        patient1,
        medicine1,
        calculator);

    // Test Case 3
    runTestCase(
        3,
        "Maximum Dose Validation",
        patient1,
        medicine1,
        calculator);

    cout << "\n\n==================================================\n";
    cout << "          ALL TEST CASES COMPLETED\n";
    cout << "==================================================\n";

    cout << "\nThank you for using the system!\n";

    return 0;
}