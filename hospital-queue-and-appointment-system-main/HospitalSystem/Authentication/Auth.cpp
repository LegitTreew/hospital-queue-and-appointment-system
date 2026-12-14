
#include "Auth.h"

#include <iostream>
#include <limits>

using namespace std;

// CONSTRUCTOR
Auth::Auth(PatientManagement &patients)
    : patientSystem(patients) {

    // Predefined admin credentials
    adminUsername = "admin";
    adminPassword = "admin123";
}

// ADMIN LOGIN
bool Auth::adminLogin() {
    string username, password;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    cout << "\n========== ADMIN LOGIN ==========\n";

    while (attempts < MAX_ATTEMPTS) {
        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        if (username == adminUsername &&
            password == adminPassword) {

            cout << "\nAdmin login successful!\n";
            cout << "Welcome, Administrator!\n";

            return true;
        }

        attempts++;

        cout << "\nIncorrect username or password.\n";
        cout << "Attempts remaining: "
             << MAX_ATTEMPTS - attempts << "\n";
    }

    cout << "\nToo many failed attempts. Returning to main menu.\n";

    return false;
}

// PATIENT LOGIN
int Auth::patientLogin() {
    cout << "\n========== PATIENT LOGIN ==========\n";

    return patientSystem.loginPatient();
}

// PATIENT REGISTRATION
void Auth::patientRegistration() {
    cout << "\n========== PATIENT REGISTRATION ==========\n";

    patientSystem.registerPatient();
}
