
#include "DoctorManagement.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;

// CONSTRUCTOR
DoctorManagement::DoctorManagement()
    : FILE_NAME("database/doctors.csv") {

    nextID = 1;
    loadDoctors();
}

// SAVE DOCTORS TO CSV
void DoctorManagement::saveDoctors() {
    ofstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Error: Could not save doctor database!\n";
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        file << doctors[i].getID() << ","
             << doctors[i].getName() << ","
             << doctors[i].getSpecialization() << ","
             << doctors[i].getPhone() << ","
             << doctors[i].getWorkingDay() << ","
             << doctors[i].getStartTime() << ","
             << doctors[i].getEndTime() << "\n";
    }

    file.close();
}

// LOAD DOCTORS FROM CSV
void DoctorManagement::loadDoctors() {
    ifstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Doctor database not found. Starting new database.\n";
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string idText, name, specialization, phone;
        string day, start, end;

        if (!getline(ss, idText, ',') ||
            !getline(ss, name, ',') ||
            !getline(ss, specialization, ',') ||
            !getline(ss, phone, ',') ||
            !getline(ss, day, ',') ||
            !getline(ss, start, ',') ||
            !getline(ss, end)) {
            continue;
        }

        int id = atoi(idText.c_str());

        if (id <= 0) {
            continue;
        }

        doctors.push_back(
            Doctor(id, name, specialization, phone, day, start, end)
        );

        if (id >= nextID) {
            nextID = id + 1;
        }
    }

    file.close();

    cout << "Doctor database loaded successfully!\n";
}

// REGISTER DOCTOR
void DoctorManagement::registerDoctor() {
    string name, specialization, phone;
    string day, start, end;

    cout << "\n--- Register New Doctor ---\n";

    cout << "Enter doctor name: ";
    getline(cin >> ws, name);

    cout << "Enter specialization: ";
    getline(cin >> ws, specialization);

    cout << "Enter phone: ";
    getline(cin >> ws, phone);

    cout << "\n--- Doctor Schedule ---\n";

    cout << "Enter working day: ";
    getline(cin >> ws, day);

    cout << "Enter starting time (HH:MM): ";
    getline(cin >> ws, start);

    cout << "Enter ending time (HH:MM): ";
    getline(cin >> ws, end);

    doctors.push_back(
        Doctor(nextID, name, specialization, phone, day, start, end)
    );

    cout << "\nDoctor registered successfully!";
    cout << "\nDoctor ID: " << nextID << "\n";

    nextID++;

    saveDoctors();
}

// VIEW DOCTORS
void DoctorManagement::viewDoctors() const {
    cout << "\n--- Doctor List ---\n";

    if (doctors.empty()) {
        cout << "No doctors registered yet.\n";
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        doctors[i].displayInfo();
    }
}

// SEARCH DOCTOR
void DoctorManagement::searchDoctor() const {
    int id;

    cout << "\nEnter Doctor ID: ";

    if (!(cin >> id)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].getID() == id) {
            cout << "\nDoctor found!\n";
            doctors[i].displayInfo();
            return;
        }
    }

    cout << "Doctor not found.\n";
}

// UPDATE DOCTOR INFORMATION
void DoctorManagement::updateDoctor() {
    int id;

    cout << "\nEnter Doctor ID to update: ";

    if (!(cin >> id)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].getID() == id) {
            string name, specialization, phone;

            cout << "Enter new name: ";
            getline(cin >> ws, name);

            cout << "Enter new specialization: ";
            getline(cin >> ws, specialization);

            cout << "Enter new phone: ";
            getline(cin >> ws, phone);

            doctors[i].updateInfo(name, specialization, phone);

            saveDoctors();

            cout << "\nDoctor information updated!\n";
            return;
        }
    }

    cout << "Doctor not found.\n";
}

// DELETE DOCTOR
void DoctorManagement::deleteDoctor() {
    int id;

    cout << "\nEnter Doctor ID to delete: ";

    if (!(cin >> id)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].getID() == id) {
            doctors.erase(doctors.begin() + i);

            saveDoctors();

            cout << "\nDoctor deleted successfully!\n";
            return;
        }
    }

    cout << "Doctor not found.\n";
}

// SET DOCTOR SCHEDULE
void DoctorManagement::setDoctorSchedule() {
    int id;

    cout << "\nEnter Doctor ID: ";

    if (!(cin >> id)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        if (doctors[i].getID() == id) {
            string day, start, end;

            cout << "Enter new working day: ";
            getline(cin >> ws, day);

            cout << "Enter new starting time (HH:MM): ";
            getline(cin >> ws, start);

            cout << "Enter new ending time (HH:MM): ";
            getline(cin >> ws, end);

            doctors[i].updateSchedule(day, start, end);

            saveDoctors();

            cout << "\nDoctor schedule updated successfully!\n";
            return;
        }
    }

    cout << "Doctor not found.\n";
}

// VIEW DOCTOR SCHEDULES
void DoctorManagement::viewDoctorSchedules() const {
    cout << "\n--- Doctor Schedules ---\n";

    if (doctors.empty()) {
        cout << "No doctor schedules available.\n";
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        doctors[i].displaySchedule();
    }
}    

// VIEW AVAILABLE DOCTORS
void DoctorManagement::viewAvailableDoctors() const {
    cout << "\n========== AVAILABLE DOCTORS ==========\n";

    if (doctors.empty()) {
        cout << "No doctors registered yet.\n";
        return;
    }

    for (int i = 0; i < (int)doctors.size(); i++) {
        doctors[i].displayInfo();
        doctors[i].displaySchedule();

        cout << "---------------------------------------\n";
    }
}

// GET DOCTOR COUNT
int DoctorManagement::getDoctorCount() const {
    return (int)doctors.size();
}

// GET DOCTOR BY INDEX
Doctor DoctorManagement::getDoctorByIndex(int index) const {
    if (index < 0 || index >= (int)doctors.size()) {
        return Doctor(0, "", "", "", "", "", "");
    }

    return doctors[index];
}

