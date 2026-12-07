
#ifndef PATIENTMANAGEMENT_H
#define PATIENTMANAGEMENT_H

#include <vector>
#include <string>
#include "Patient.h"

using namespace std;

class PatientManagement {
private:
    vector<Patient> patients;
    int nextID;

    const string FILE_NAME;

    void savePatients();
    void loadPatients();

public:
    PatientManagement();

    void registerPatient();
    void viewPatients() const;
    void searchPatient() const;
    void updatePatient();
    void deletePatient();

    int loginPatient() const;
};

#endif

