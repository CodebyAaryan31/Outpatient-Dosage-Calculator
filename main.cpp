#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>

#include "medicine.h"
#include "patient.h"
#include "dose_calculator.h"
#include "dose_exception.h"

using namespace std;

// GLOBAL PRESCRIPTION COUNTER
int prescriptionCounter = 1000;

// HISTORY FILE
const string HISTORY_FILE = "prescription_history.txt";


// LOAD LAST PRESCRIPTION NUMBER
void loadPrescriptionCounter()
{
    ifstream file(HISTORY_FILE);

    if (!file)
    {
        return;
    }

    string line;

    while (getline(file, line))
    {
        string prefix = "PRESCRIPTION ID: RX";

        if (line.find(prefix) == 0)
        {
            string number = line.substr(prefix.length());

            try
            {
                int id = stoi(number);

                if (id > prescriptionCounter)
                {
                    prescriptionCounter = id;
                }
            }
            catch (...)
            {
                // Ignore invalid ID
            }
        }
    }

    file.close();
}


// SAVE PRESCRIPTION
void savePrescription(
    const Patient &patient,
    const Medicine &medicine,
    double dose,
    int duration,
    double quantity,
    int prescriptionNumber)
{
    ofstream file(HISTORY_FILE, ios::app);

    if (!file)
    {
        cout << "Error: Unable to save prescription!\n";
        return;
    }

    file << "========================================\n";

    file << "PRESCRIPTION ID: RX"
         << prescriptionNumber << endl;

    file << "PATIENT NAME: "
         << patient.getName() << endl;

    file << "PATIENT ID: "
         << patient.getPatientID() << endl;

    file << "AGE: "
         << patient.getAge() << endl;

    file << "WEIGHT: "
         << patient.getWeight() << " kg" << endl;

    file << "MEDICINE: "
         << medicine.name << endl;

    file << "STRENGTH: "
         << medicine.strength << " mg" << endl;

    file << "FORM: "
         << medicine.form << endl;

    file << "DAILY DOSE: "
         << dose << " mg" << endl;

    file << "DURATION: "
         << duration << " days" << endl;

    file << "QUANTITY: "
         << quantity << " units" << endl;

    file << "========================================\n\n";

    file.close();

    cout << "\nPrescription saved successfully!\n";
}


// DISPLAY PRESCRIPTION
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
         << prescriptionNumber;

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


// VIEW ALL PRESCRIPTION HISTORY
void viewPrescriptionHistory()
{
    ifstream file(HISTORY_FILE);

    if (!file)
    {
        cout << "\nNo prescription history found yet.\n";
        return;
    }

    cout << "\n";
    cout << "==================================================\n";
    cout << "             PRESCRIPTION HISTORY\n";
    cout << "==================================================\n";

    string line;
    bool hasRecords = false;

    while (getline(file, line))
    {
        cout << line << endl;
        hasRecords = true;
    }

    file.close();

    if (!hasRecords)
    {
        cout << "\nHistory file is empty.\n";
    }

    cout << "\n==================================================\n";
}


// SEARCH PRESCRIPTION BY PATIENT ID
void searchPrescription()
{
    string searchID;

    cout << "\n";
    cout << "==================================================\n";
    cout << "          SEARCH PRESCRIPTION BY PATIENT ID\n";
    cout << "==================================================\n";

    cout << "\nEnter Patient ID: ";
    cin >> searchID;

    if (cin.fail())
    {
        cout << "Invalid input!\n";
        return;
    }

    ifstream file(HISTORY_FILE);

    if (!file)
    {
        cout << "\nNo prescription history available.\n";
        return;
    }

    string line;
    string record = "";

    bool found = false;

    while (getline(file, line))
    {
        // Start of a new prescription record
        if (line.find("PRESCRIPTION ID: RX") == 0)
        {
            // Check the previous record
            if (!record.empty())
            {
                if (record.find("PATIENT ID: " + searchID) != string::npos)
                {
                    cout << "\n";
                    cout << "--------------- MATCH FOUND ----------------\n";
                    cout << record;
                    cout << "-------------------------------------------\n";

                    found = true;
                }
            }

            // Start collecting the new record
            record = line + "\n";
        }
        else
        {
            record += line + "\n";
        }
    }

    // Check the final record in the file
    if (!record.empty())
    {
        if (record.find("PATIENT ID: " + searchID) != string::npos)
        {
            cout << "\n";
            cout << "--------------- MATCH FOUND ----------------\n";
            cout << record;
            cout << "-------------------------------------------\n";

            found = true;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nNo prescription found for Patient ID: "
             << searchID << endl;
    }
}


// INTERACTIVE PRESCRIPTION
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

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Patient Name: ";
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

        // GENERATE UNIQUE PRESCRIPTION ID
        prescriptionCounter++;

        displayPrescription(
            patient1,
            medicine,
            dose,
            duration,
            quantity,
            prescriptionCounter);

        // SAVE RECORD
        savePrescription(
            patient1,
            medicine,
            dose,
            duration,
            quantity,
            prescriptionCounter);
    }
    catch (DoseException &e)
    {
        cout << "\nDOSAGE REJECTED!\n";
        cout << "Reason: " << e.what() << endl;
    }
}


// AUTOMATED TEST CASE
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
        cout << "Quantity: " << quantity << " units\n";

        prescriptionCounter++;

        displayPrescription(
            patient,
            medicine,
            dose,
            duration,
            quantity,
            prescriptionCounter);

        savePrescription(
            patient,
            medicine,
            dose,
            duration,
            quantity,
            prescriptionCounter);
    }
    catch (DoseException &e)
    {
        cout << "\n!!! DOSAGE REJECTED !!!\n";
        cout << "Reason: " << e.what() << endl;
        cout << "\nPrescription was not generated.\n";
    }
}


// DEMONSTRATION MODE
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


// MAIN FUNCTION
int main()
{
    Medicine medicine(
        "Paracetamol",
        500,
        "Tablet",
        3000);

    DoseCalculator calculator;

    // LOAD EXISTING PRESCRIPTION NUMBER
    loadPrescriptionCounter();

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
        cout << "3. View Prescription History\n";
        cout << "4. Search Prescription by Patient ID\n";
        cout << "5. Exit\n";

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
                viewPrescriptionHistory();
                break;

            case 4:
                searchPrescription();
                break;

            case 5:
                cout << "\nExiting program...\n";
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid menu choice!\n";
        }

    } while (choice != 5);

    return 0;
}