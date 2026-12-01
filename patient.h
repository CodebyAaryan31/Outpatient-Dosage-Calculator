#ifndef PATIENT_H
#define PATIENT_H

#include <string>

using namespace std;

class Patient
{
private:
    string name;
    string patientID;
    int age;
    double weight;

public:

    // Constructor
    Patient(string patientName, string id, int patientAge, double patientWeight)
    {
        name = patientName;
        patientID = id;
        age = patientAge;
        weight = patientWeight;
    }

    // Getter functions
    string getName() const
    {
        return name;
    }

    string getPatientID() const
    {
        return patientID;
    }

    int getAge() const
    {
        return age;
    }

    double getWeight() const
    {
        return weight;
    }
};

#endif