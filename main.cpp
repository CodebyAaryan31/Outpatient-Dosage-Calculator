#include <iostream>
#include <iomanip>
#include <string>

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

    DoseCalculator calculator;

    // =====================================
    // PATIENT INPUT
    // =====================================

    string patientName;
    string patientID;
    int age;
    double weight;

    cout << "\nENTER PATIENT DETAILS" << endl;
    cout << "------------------------" << endl;

    cout << "Enter patient name: ";
    getline(cin, patientName);

    if (patientName.empty())
    {
        cout << "Patient name cannot be empty!" << endl;
        return 0;
    }

    cout << "Enter patient ID: ";
    cin >> patientID;

    cout << "Enter age: ";
    cin >> age;

    if (cin.fail())
    {
        cout << "Invalid input! Age must be a number." << endl;
        return 0;
    }

    if (age <= 0 || age > 120)
    {
        cout << "Invalid age entered!" << endl;
        return 0;
    }

    cout << "Enter weight (kg): ";
    cin >> weight;

    if (cin.fail())
    {
        cout << "Invalid input! Weight must be a number." << endl;
        return 0;
    }

    if (weight <= 0)
    {
        cout << "Invalid weight entered!" << endl;
        return 0;
    }

    Patient patient1(patientName, patientID, age, weight);

    // =====================================
    // MEDICINE INFORMATION
    // =====================================

    cout << "\nMEDICINE DETAILS" << endl;
    cout << "------------------------" << endl;

    cout << "Medicine Name: " << medicine1.name << endl;
    cout << "Strength: " << medicine1.strength << " mg" << endl;
    cout << "Form: " << medicine1.form << endl;

    cout << "Maximum Daily Dose: "
         << medicine1.maximumDailyDose << " mg" << endl;

    // =====================================
    // DOSAGE MENU
    // =====================================

    cout << "\nSELECT DOSAGE CALCULATION METHOD" << endl;
    cout << "--------------------------------" << endl;

    cout << "1. Weight-based calculation" << endl;
    cout << "2. Weight + Age-based calculation" << endl;
    cout << "3. Weight + Age + Kidney-factor calculation" << endl;

    int choice;

    cout << "\nEnter your choice: ";
    cin >> choice;

    if (cin.fail())
    {
        cout << "Invalid input! Please enter a number." << endl;
        return 0;
    }

    if (choice < 1 || choice > 3)
    {
        cout << "Invalid choice! Select between 1 and 3." << endl;
        return 0;
    }

    // =====================================
    // DOSAGE VARIABLES
    // =====================================

    double dose = 0;
    double kidneyFactor = 1.0;

    int duration;
    double totalQuantity = 0;

    bool prescriptionGenerated = false;

    // =====================================
    // DOSAGE CALCULATION
    // =====================================

    try
    {
        if (choice == 1)
        {
            dose = calculator.calculateDose(
                patient1.getWeight(),
                medicine1);
        }

        else if (choice == 2)
        {
            dose = calculator.calculateDose(
                patient1.getWeight(),
                patient1.getAge(),
                medicine1);
        }

        else if (choice == 3)
        {
            cout << "Enter kidney function factor (0 to 1): ";
            cin >> kidneyFactor;

            if (cin.fail())
            {
                cout << "Invalid kidney factor input!" << endl;
                return 0;
            }

            if (kidneyFactor <= 0 || kidneyFactor > 1)
            {
                cout << "Invalid kidney factor!" << endl;
                return 0;
            }

            dose = calculator.calculateDose(
                patient1.getWeight(),
                patient1.getAge(),
                kidneyFactor,
                medicine1);
        }

        cout << "\nCalculated Daily Dose: "
             << fixed << setprecision(2)
             << dose << " mg" << endl;

        // =====================================
        // PRESCRIPTION DURATION
        // =====================================

        cout << "\nEnter prescription duration (days): ";
        cin >> duration;

        if (cin.fail())
        {
            cout << "Invalid duration input!" << endl;
            return 0;
        }

        if (duration <= 0)
        {
            cout << "Duration must be greater than zero!" << endl;
            return 0;
        }

        // =====================================
        // QUANTITY CALCULATION
        // =====================================

        totalQuantity = calculator.calculateQuantity(
            dose,
            medicine1.strength,
            duration);
        prescriptionGenerated = true;
    }

    catch (DoseException &e)
    {
        cout << "\nDOSAGE REJECTED!" << endl;
        cout << "Reason: " << e.what() << endl;
    }

    // =====================================
    // PRESCRIPTION SHEET
    // =====================================

    if (prescriptionGenerated)
    {
        cout << "\n";
        cout << "==================================================\n";
        cout << "              CITY HEALTH CLINIC\n";
        cout << "             PRESCRIPTION SHEET\n";
        cout << "==================================================\n";

        cout << "\nPrescription ID : RX001";

        cout << "\n\n--------------- PATIENT DETAILS ------------------\n";

        cout << "Patient Name    : " << patient1.getName() << endl;
        cout << "Patient ID      : " << patient1.getPatientID() << endl;
        cout << "Age             : " << patient1.getAge() << " years" << endl;
        cout << "Weight          : " << patient1.getWeight() << " kg" << endl;

        cout << "\n--------------- MEDICINE DETAILS -----------------\n";

        cout << "Medicine Name   : " << medicine1.name << endl;
        cout << "Strength        : " << medicine1.strength << " mg" << endl;
        cout << "Form            : " << medicine1.form << endl;

        cout << "\n--------------- DOSAGE DETAILS -------------------\n";

        cout << "Daily Dose      : " << dose << " mg" << endl;
        cout << "Duration        : " << duration << " days" << endl;
        cout << "Total Quantity  : "<< fixed << setprecision(2)<< totalQuantity << " units" << endl;

        cout << "\n==================================================\n";
        cout << "           PRESCRIPTION GENERATED\n";
        cout << "==================================================\n";
    }

    else
    {
        cout << "\n==================================================\n";
        cout << "     PRESCRIPTION COULD NOT BE GENERATED\n";
        cout << "==================================================\n";
    }

    cout << "\nThank you for using the Prescription Calculator!" << endl;

    return 0;
}