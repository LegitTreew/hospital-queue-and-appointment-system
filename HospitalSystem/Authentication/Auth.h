
#ifndef AUTH_H
#define AUTH_H

#include <string>
#include "../Patient/PatientManagement.h"

using namespace std;

class Auth {
private:
    string adminUsername;
    string adminPassword;

    PatientManagement &patientSystem;

public:
    Auth(PatientManagement &patients);

    bool adminLogin();
    int patientLogin();
    void patientRegistration();
};

#endif
