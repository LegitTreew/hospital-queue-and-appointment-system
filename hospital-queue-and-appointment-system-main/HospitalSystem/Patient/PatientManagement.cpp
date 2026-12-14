
#include "PatientManagement.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;


// CHECK PHONE NUMBER FORMAT

bool isValidPhone(const string &phone) {

    if (phone.length() < 8 || phone.length() > 15) {
        return false;
    }

    for (int i = 0; i < (int)phone.length(); i++) {

        if (phone[i] < '0' || phone[i] > '9') {
            return false;
        }
    }

    return true;
}


// CONSTRUCTOR

PatientManagement::PatientManagement()
    : FILE_NAME("database/patients.csv") {

    nextID = 1;

    loadPatients();
}


// SAVE PATIENTS TO CSV

void PatientManagement::savePatients() {

    ofstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Error: Could not save patient database!\n";
        return;
    }

    for (int i = 0; i < (int)patients.size(); i++) {

        file << patients[i].getID() << ","
             << patients[i].getName() << ","
             << patients[i].getAge() << ","
             << patients[i].getGender() << ","
             << patients[i].getPhone() << ","
             << patients[i].getPassword() << ","
             << patients[i].getAddress() << "\n";
    }

    file.close();
}


// LOAD PATIENTS FROM CSV

void PatientManagement::loadPatients() {

    ifstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Patient database not found. Starting new database.\n";
        return;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        string idText;
        string name;
        string ageText;
        string gender;
        string phone;
        string password;
        string address;
        string remaining;

        if (!getline(ss, idText, ',') ||
            !getline(ss, name, ',') ||
            !getline(ss, ageText, ',') ||
            !getline(ss, gender, ',') ||
            !getline(ss, phone, ',')) {

            continue;
        }

        // New records store password before address. Older records had no password.
        if (getline(ss, remaining)) {
            size_t comma = remaining.find(',');
            if (comma != string::npos) {
                password = remaining.substr(0, comma);
                address = remaining.substr(comma + 1);
            } else {
                address = remaining;
            }
        }
        if (address.empty()) {
            address = "Not provided";
        }

        int id = atoi(idText.c_str());
        int age = atoi(ageText.c_str());

        if (id <= 0 || age <= 0 || age > 120) {
            continue;
        }

        patients.push_back(
            Patient(id, name, age, gender, phone, address, password)
        );

        if (id >= nextID) {
            nextID = id + 1;
        }
    }

    file.close();

    cout << "Patient database loaded successfully!\n";
}


// REGISTER PATIENT

void PatientManagement::registerPatient() {

    string name;
    string gender;
    string phone;
    string address;
    string password;
    string genderInput;

    int age;

    cout << "\n--- Register New Patient ---\n";

    cout << "Enter name: ";
    getline(cin >> ws, name);

    cout << "Enter age: ";

    if (!(cin >> age)) {

        cout << "Invalid age!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return;
    }

    if (age <= 0 || age > 120) {
        cout << "Invalid age!\n";
        return;
    }

    cout << "Enter gender (M/F): ";
    getline(cin >> ws, genderInput);

    if (genderInput == "M" || genderInput == "m") {
        gender = "Male";
    }
    else if (genderInput == "F" || genderInput == "f") {
        gender = "Female";
    }
    else {
        cout << "Invalid gender. Registration cancelled.\n";
        return;
    }

    cout << "Enter phone number (8-15 digits): ";
    getline(cin >> ws, phone);

    if (!isValidPhone(phone)) {
        cout << "Invalid phone number!\n";
        return;
    }

    // CHECK FOR DUPLICATE PHONE NUMBERS

    for (int i = 0; i < (int)patients.size(); i++) {

        if (patients[i].getPhone() == phone) {
            cout << "This phone number is already registered.\n";
            return;
        }
    }

    cout << "Create password: ";
    getline(cin >> ws, password);

    if (password.length() < 4) {
        cout << "Password must be at least 4 characters. Registration cancelled.\n";
        return;
    }

    cout << "Enter address: ";
    getline(cin >> ws, address);

    patients.push_back(
        Patient(nextID, name, age, gender, phone, address, password)
    );

    cout << "\nRegistration Successful!\n";
    cout << "Patient ID: P" << nextID << "\n";

    nextID++;

    savePatients();
}


// VIEW ALL PATIENTS

void PatientManagement::viewPatients() const {

    cout << "\n--- Patient List ---\n";

    if (patients.empty()) {
        cout << "No patients registered yet.\n";
        return;
    }

    for (int i = 0; i < (int)patients.size(); i++) {
        patients[i].displayInfo();
    }
}


// SEARCH PATIENT

void PatientManagement::searchPatient() const {

    int id;

    cout << "\nEnter Patient ID: ";

    if (!(cin >> id)) {

        cout << "Invalid ID!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return;
    }

    for (int i = 0; i < (int)patients.size(); i++) {

        if (patients[i].getID() == id) {

            cout << "\nPatient found!\n";

            patients[i].displayInfo();

            return;
        }
    }

    cout << "Patient not found.\n";
}


// UPDATE PATIENT

void PatientManagement::updatePatient() {

    int id;

    cout << "\nEnter Patient ID to update: ";

    if (!(cin >> id)) {

        cout << "Invalid ID!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return;
    }

    for (int i = 0; i < (int)patients.size(); i++) {

        if (patients[i].getID() == id) {

            string name;
            string gender;
            string phone;
            string address;
            string genderInput;

            int age;

            cout << "Enter new name: ";
            getline(cin >> ws, name);

            cout << "Enter new age: ";

            if (!(cin >> age)) {

                cout << "Invalid age!\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                return;
            }

            if (age <= 0 || age > 120) {
                cout << "Invalid age! Update cancelled.\n";
                return;
            }

            cout << "Enter new gender (M/F): ";
            getline(cin >> ws, genderInput);

            if (genderInput == "M" || genderInput == "m") {
                gender = "Male";
            }
            else if (genderInput == "F" || genderInput == "f") {
                gender = "Female";
            }
            else {
                cout << "Invalid gender!\n";
                return;
            }

            cout << "Enter new phone: ";
            getline(cin >> ws, phone);

            if (!isValidPhone(phone)) {
                cout << "Invalid phone number!\n";
                return;
            }

            // CHECK WHETHER ANOTHER PATIENT USES THIS PHONE

            for (int j = 0; j < (int)patients.size(); j++) {

                if (j != i && patients[j].getPhone() == phone) {

                    cout << "Phone number already belongs to another patient.\n";

                    return;
                }
            }

            cout << "Enter new address: ";
            getline(cin >> ws, address);

            patients[i].updateInfo(
                name, age, gender, phone, address
            );

            savePatients();

            cout << "\nPatient information updated!\n";

            return;
        }
    }

    cout << "Patient not found.\n";
}


// DELETE PATIENT

void PatientManagement::deletePatient() {

    int id;

    cout << "\nEnter Patient ID to delete: ";

    if (!(cin >> id)) {

        cout << "Invalid ID!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return;
    }

    for (int i = 0; i < (int)patients.size(); i++) {

        if (patients[i].getID() == id) {

            patients.erase(patients.begin() + i);

            savePatients();

            cout << "\nPatient deleted successfully!\n";

            return;
        }
    }

    cout << "Patient not found.\n";
}


// VIEW PATIENT PROFILE

void PatientManagement::viewPatientProfile(int patientID) const {

    cout << "\n================================\n";
    cout << "        MY PATIENT PROFILE\n";
    cout << "================================\n";

    // FIND THE LOGGED-IN PATIENT

    for (int i = 0; i < (int)patients.size(); i++) {

        if (patients[i].getID() == patientID) {

            cout << "\nPatient ID : P" << patients[i].getID();
            cout << "\nName       : " << patients[i].getName();
            cout << "\nAge        : " << patients[i].getAge();
            cout << "\nGender     : " << patients[i].getGender();
            cout << "\nPhone      : " << patients[i].getPhone();
            cout << "\nAddress    : " << patients[i].getAddress();

            cout << "\n\n================================\n";

            return;
        }
    }

    cout << "\nPatient profile not found.\n";
}


// PATIENT LOGIN

int PatientManagement::loginPatient() const {

    cout << "\n========== PATIENT LOGIN ==========\n";

    if (patients.empty()) {
        cout << "No patients registered yet. Please register first.\n";
        return -1;
    }

    const int MAX_LOGIN_TRIES = 3;
    int tries = 0;

    while (tries < MAX_LOGIN_TRIES) {
        int id;
        string password;

        cout << "\nPatient ID number (example: 1 for P1): ";
        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            tries++;
            cout << "Attempts left: " << MAX_LOGIN_TRIES - tries << "\n";
            continue;
        }

        cout << "Password: ";
        getline(cin >> ws, password);

        for (int i = 0; i < (int)patients.size(); i++) {
            if (patients[i].getID() == id &&
                patients[i].getPassword() == password &&
                !password.empty()) {
                cout << "\nLogin successful!\n";
                cout << "Welcome, " << patients[i].getName() << "!\n";
                return patients[i].getID();
            }
        }

        tries++;
        cout << "Wrong Patient ID or password.\n";
        cout << "Attempts left: " << MAX_LOGIN_TRIES - tries << "\n";
    }

    cout << "\nToo many failed attempts. Returning to menu.\n";
    return -1;
}
