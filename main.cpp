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
// FUNCTION: INTERACTIVE PRESCRIPTION
// =============================================

void interactivePrescription(
    Medicine &medicine,
    DoseCalculator &calculator)
{
    string patientName;
    string patientID;

    int age;
    double weight;

    cout << "\nENTER PATIENT DETAILS\n";
    cout << "------------------------\n";

    cout << "Patient Name: ";
    cin.ignore();
    getline(cin, patientName);

    if (patientName.empty())
    {
        cout << "Patient name cannot be empty!\n";
        return;
    }

    cout << "Patient ID: ";
    cin >> patientID;

    cout << "Age: ";
    cin >> age;

    if (cin.fail() || age <= 0 || age > 120)
    {
        cout << "Invalid age!\n";
        return;
    }

    cout << "Weight (kg): ";
    cin >> weight;

    if (cin.fail() || weight <= 0)
    {
        cout << "Invalid weight!\n";
        return;
    }

    Patient patient1(
        patientName,
        patientID,
        age,
        weight);

    cout << "\nSELECT CALCULATION METHOD\n";
    cout << "----------------------------\n";

    cout << "1. Weight-based calculation\n";
    cout << "2. Weight + Age calculation\n";
    cout << "3. Weight + Age + Kidney factor\n";

    int choice;

    cout << "\nChoice: ";
    cin >> choice;

    if (cin.fail() || choice < 1 || choice > 3)
    {
        cout << "Invalid choice!\n";
        return;
    }

    double dose = 0;
    double kidneyFactor = 1.0;

    try
    {
        if (choice == 1)
        {
            dose = calculator.calculateDose(
                patient1.getWeight(),
                medicine);
        }

        else if (choice == 2)
        {
            dose = calculator.calculateDose(
                patient1.getWeight(),
                patient1.getAge(),
                medicine);
        }

        else if (choice == 3)
        {
            cout << "Kidney factor (0 to 1): ";
            cin >> kidneyFactor;

            if (cin.fail() ||
                kidneyFactor <= 0 ||
                kidneyFactor > 1)
            {
                cout << "Invalid kidney factor!\n";
                return;
            }

            dose = calculator.calculateDose(
                patient1.getWeight(),
                patient1.getAge(),
                kidneyFactor,
                medicine);
        }

        cout << "\nCalculated dose: "
             << fixed << setprecision(2)
             << dose << " mg\n";

        int duration;

        cout << "Treatment duration (days): ";
        cin >> duration;

        if (cin.fail() || duration <= 0)
        {
            cout << "Invalid duration!\n";
            return;
        }

        double quantity = calculator.calculateQuantity(
            dose,
            medicine.strength,
            duration);

        displayPrescription(
            patient1,
            medicine,
            dose,
            duration,
            quantity,
            100);
    }

    catch (DoseException &e)
    {
        cout << "\nDOSAGE REJECTED!\n";
        cout << "Reason: " << e.what() << endl;
    }
}

// =============================================
// FUNCTION: TEST CASE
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

        if (testNumber == 1)
        {
            dose = calculator.calculateDose(
                patient.getWeight(),
                medicine);
        }

        else if (testNumber == 2)
        {
            dose = calculator.calculateDose(
                patient.getWeight(),
                patient.getAge(),
                medicine);
        }

        else if (testNumber == 3)
        {
            dose = calculator.calculateDose(
                500,
                medicine);
        }

        cout << "\nCalculated Dose: "
             << fixed << setprecision(2)
             << dose << " mg\n";

        int duration = 5;

        double quantity = calculator.calculateQuantity(
            dose,
            medicine.strength,
            duration);

        cout << "Duration: " << duration << " days\n";

        cout << "Quantity: "
             << quantity << " units\n";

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
        cout << "\n!!! DOSAGE REJECTED !!!\n";
        cout << "Reason: " << e.what() << endl;

        cout << "\nPrescription was not generated.\n";
    }
}

// =============================================
// FUNCTION: DEMONSTRATION MODE
// =============================================

void demonstrationMode(
    Medicine &medicine,
    DoseCalculator &calculator)
{
    Patient patient1(
        "Rahul Sharma",
        "P101",
        25,
        65);

    cout << "\nDEMONSTRATION MODE\n";
    cout << "Running automated test cases...\n";

    runTestCase(
        1,
        "Weight-Based Dosage",
        patient1,
        medicine,
        calculator);

    runTestCase(
        2,
        "Weight + Age-Based Dosage",
        patient1,
        medicine,
        calculator);

    runTestCase(
        3,
        "Maximum Dose Validation",
        patient1,
        medicine,
        calculator);
}

// =============================================
// MAIN FUNCTION
// =============================================

int main()
{
    Medicine medicine(
        "Paracetamol",
        500,
        "Tablet",
        3000);

    DoseCalculator calculator;

    int choice;

    do
    {
        cout << "\n";
        cout << "==================================================\n";
        cout << "       OUTPATIENT PRESCRIPTION CALCULATOR\n";
        cout << "==================================================\n";

        cout << "\nMAIN MENU\n";
        cout << "----------------------------\n";

        cout << "1. Interactive Prescription\n";
        cout << "2. Demonstration Mode\n";
        cout << "3. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input!\n";
            return 0;
        }

        switch (choice)
        {
            case 1:
                interactivePrescription(
                    medicine,
                    calculator);
                break;

            case 2:
                demonstrationMode(
                    medicine,
                    calculator);
                break;

            case 3:
                cout << "\nExiting program...\n";
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid menu choice!\n";
        }

    } while (choice != 3);

    return 0;
}