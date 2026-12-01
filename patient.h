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

    Patient(string patientName, string id, int patientAge, double patientWeight)
    {
        name = patientName;
        patientID = id;
        age = patientAge;
        weight = patientWeight;
    }

    string getName()
    {
        return name;
    }

    string getPatientID()
    {
        return patientID;
    }

    int getAge()
    {
        return age;
    }

    double getWeight()
    {
        return weight;
    }
};

#endif