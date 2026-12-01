
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <cstdio>
#include <cstdlib>

using namespace std;

// ==========================================
// PATIENT CLASS
// ==========================================

class Patient {
private:
    int patientID;
    string name;
    int age;
    string gender;
    string phone;

public:
    Patient(int id, string n, int a, string g, string p) {
        patientID = id;
        name = n;
        age = a;
        gender = g;
        phone = p;
    }

    int getID() const { return patientID; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getPhone() const { return phone; }

    void updateInfo(string n, int a, string g, string p) {
        name = n;
        age = a;
        gender = g;
        phone = p;
    }

    void displayInfo() const {
        cout << "\nPatient ID : " << patientID;
        cout << "\nName       : " << name;
        cout << "\nAge        : " << age;
        cout << "\nGender     : " << gender;
        cout << "\nPhone      : " << phone;
        cout << "\n-----------------------------\n";
    }
};


// ==========================================
// PATIENT MANAGEMENT CLASS
// ==========================================

class PatientManagement {
private:
    vector<Patient> patients;
    int nextID;

    const string FILE_NAME = "database/patients.csv";

public:
    PatientManagement() {
        nextID = 1;
        loadPatients();
    }

    // SAVE PATIENTS TO CSV
    void savePatients() {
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
                 << patients[i].getPhone() << "\n";
        }

        file.close();
    }

    // LOAD PATIENTS FROM CSV
    void loadPatients() {
        ifstream file(FILE_NAME.c_str());

        if (!file.is_open()) {
            cout << "Patient database not found. Starting new database.\n";
            return;
        }

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string idText, name, ageText, gender, phone;

            if (!getline(ss, idText, ',') ||
                !getline(ss, name, ',') ||
                !getline(ss, ageText, ',') ||
                !getline(ss, gender, ',') ||
                !getline(ss, phone)) {
                continue;
            }

            int id = atoi(idText.c_str());
            int age = atoi(ageText.c_str());

            if (id <= 0 || age <= 0 || age > 120)
                continue;

            patients.push_back(Patient(id, name, age, gender, phone));

            if (id >= nextID)
                nextID = id + 1;
        }

        file.close();

        cout << "Patient database loaded successfully!\n";
    }

    // REGISTER PATIENT
    void registerPatient() {
        string name, gender, phone;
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

        cout << "Enter gender: ";
        getline(cin >> ws, gender);

        cout << "Enter phone: ";
        getline(cin >> ws, phone);

        patients.push_back(Patient(nextID, name, age, gender, phone));

        cout << "\nPatient registered successfully!";
        cout << "\nPatient ID: " << nextID << "\n";

        nextID++;

        savePatients();
    }

    // VIEW PATIENTS
    void viewPatients() const {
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
    void searchPatient() const {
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
    void updatePatient() {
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
                string name, gender, phone;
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

                cout << "Enter new gender: ";
                getline(cin >> ws, gender);

                cout << "Enter new phone: ";
                getline(cin >> ws, phone);

                patients[i].updateInfo(name, age, gender, phone);

                savePatients();

                cout << "\nPatient information updated!\n";
                return;
            }
        }

        cout << "Patient not found.\n";
    }

    // DELETE PATIENT
    void deletePatient() {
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
};


// ==========================================
// MAIN PROGRAM
// ==========================================

int main() {
    PatientManagement hospital;
    int choice;

    do {
        cout << "\n================================\n";
        cout << "      PATIENT MANAGEMENT\n";
        cout << "================================\n";
        cout << "1. Register Patient\n";
        cout << "2. View All Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient Information\n";
        cout << "5. Delete Patient Record\n";
        cout << "0. Exit\n";
        cout << "================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                hospital.registerPatient();
                break;

            case 2:
                hospital.viewPatients();
                break;

            case 3:
                hospital.searchPatient();
                break;

            case 4:
                hospital.updatePatient();
                break;

            case 5:
                hospital.deletePatient();
                break;

            case 0:
                cout << "\nExiting Patient Management...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

