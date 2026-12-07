// Hospital Queue and Appointment System
// Options: 1. Register Patient, 2. Patient Login, 0. Exit
// Author: Nathanael David Sondakh
// Uses: parallel vectors, functions, pass by reference, do-while + switch,
//       validation, linear search

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MAX_AGE = 120;        // stored once so it can change in one place
const int MAX_LOGIN_TRIES = 3;  // how many wrong logins are allowed

// ---------- Menu and input helpers ----------

// Shows the main menu
void showMenu() {
    cout << "\n=== Hospital Queue and Appointment System ===\n";
    cout << "1. Register Patient\n";
    cout << "2. Patient Login\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

// Clears a failed cin and throws away the bad line
void clearBadInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

// Reads one int. Returns false (and cleans cin) if the input was not a number.
bool readInt(int &value) {
    cin >> value;
    if (cin.fail()) {
        clearBadInput();
        return false;
    }
    cin.ignore(1000, '\n');   // drop anything left on the line
    return true;
}

// Reads one word and drops the rest of the line
void readWord(string &word) {
    cin >> word;
    cin.ignore(1000, '\n');
}

// ---------- Validation ----------

// Returns true if age is between 1 and MAX_AGE
bool isValidAge(int age) {
    return age > 0 && age <= MAX_AGE;
}

// Returns true if phone is 8-15 digits
bool isValidPhone(const string &phone) {
    if (phone.size() < 8 || phone.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < phone.size(); i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return false;
        }
    }
    return true;
}

// ---------- Searching ----------

// Returns the index of target in phones, or -1 if absent.
int findPhone(const vector<string> &phones, const string &target) {
    for (size_t i = 0; i < phones.size(); i++) {
        if (phones[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Returns the index of target in ids, or -1 if absent.
int findId(const vector<int> &ids, int target) {
    for (size_t i = 0; i < ids.size(); i++) {
        if (ids[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ---------- FEATURE 1: Patient Registration ----------
// All vectors share one index: ids[i], names[i], ages[i], ... are one patient.
// Always change them together so they stay in sync.
void registerPatient(vector<int> &ids,
                     vector<string> &names,
                     vector<int> &ages,
                     vector<string> &genders,
                     vector<string> &phones,
                     vector<string> &addresses) {

    string name, genderInput, gender, phone, address;
    int age = 0;

    cout << "\n=== Patient Registration ===\n";

    // Name (single word)
    cout << "Name (one word): ";
    readWord(name);

    // Age
    cout << "Age: ";
    if (!readInt(age) || !isValidAge(age)) {
        cout << "Invalid age. Registration cancelled.\n";
        return;
    }

    // Gender
    cout << "Gender (M/F): ";
    readWord(genderInput);
    if (genderInput == "M" || genderInput == "m") {
        gender = "Male";
    } else if (genderInput == "F" || genderInput == "f") {
        gender = "Female";
    } else {
        cout << "Invalid gender. Registration cancelled.\n";
        return;
    }

    // Phone number
    cout << "Phone Number (8-15 digits): ";
    readWord(phone);
    if (!isValidPhone(phone)) {
        cout << "Invalid phone number. Registration cancelled.\n";
        return;
    }

    // Prevent duplicate phone numbers
    if (findPhone(phones, phone) != -1) {
        cout << "This phone number is already registered.\n";
        return;
    }

    // Address (single word)
    cout << "Address (one word, use _ for spaces): ";
    readWord(address);

    // Generate patient ID number (P1, P2, P3, ...)
    int newId = static_cast<int>(ids.size()) + 1;

    // Save to all vectors together
    ids.push_back(newId);
    names.push_back(name);
    ages.push_back(age);
    genders.push_back(gender);
    phones.push_back(phone);
    addresses.push_back(address);

    cout << "\nRegistration Successful!\n";
    cout << "Patient ID: P" << newId << "\n";
    cout << "Name: " << name << "\n";
    cout << "Age: " << age << "\n";
    cout << "Gender: " << gender << "\n";
    cout << "Phone: " << phone << "\n";
    cout << "Address: " << address << "\n";
}

// ---------- FEATURE 2: Patient Login ----------
// The patient proves who they are with their Patient ID number and the
// phone number they registered with. Returns the patient's index
// (so later features can use it), or -1 if the login failed.
int loginPatient(const vector<int> &ids,
                 const vector<string> &names,
                 const vector<int> &ages,
                 const vector<string> &genders,
                 const vector<string> &phones,
                 const vector<string> &addresses) {

    cout << "\n=== Patient Login ===\n";

    // Nobody can log in if no one has registered yet
    if (ids.empty()) {
        cout << "No patients registered yet. Please register first.\n";
        return -1;
    }

    int tries = 0;

    while (tries < MAX_LOGIN_TRIES) {
        int idNumber = 0;
        string phone;

        cout << "Patient ID number (example: 1 for P1): ";
        if (!readInt(idNumber)) {
            cout << "Invalid ID. Please enter a number.\n";
            tries++;
            continue;
        }

        cout << "Phone Number: ";
        readWord(phone);

        int index = findId(ids, idNumber);

        // Both the ID must exist and the phone must match that same patient
        if (index != -1 && phones[index] == phone) {
            cout << "\nLogin Successful!\n";
            cout << "Welcome, " << names[index] << "!\n";
            cout << "Patient ID: P" << ids[index] << "\n";
            cout << "Age: " << ages[index] << "\n";
            cout << "Gender: " << genders[index] << "\n";
            cout << "Address: " << addresses[index] << "\n";
            return index;
        }

        tries++;
        cout << "Wrong Patient ID or phone number. ";
        cout << "Attempts left: " << (MAX_LOGIN_TRIES - tries) << "\n";
    }

    cout << "Too many failed attempts. Returning to main menu.\n";
    return -1;
}

// ---------- MAIN ----------

int main() {

    vector<int> ids;
    vector<string> names;
    vector<int> ages;
    vector<string> genders;
    vector<string> phones;
    vector<string> addresses;

    int loggedInIndex = -1;   // -1 means nobody is logged in
    int choice = -1;

    do {
        showMenu();

        if (!readInt(choice)) {
            cout << "Invalid choice.\n";
            choice = -1;          // keeps the loop running
        } else {
            switch (choice) {
                case 1:
                    registerPatient(ids, names, ages, genders, phones, addresses);
                    break;
                case 2:
                    loggedInIndex = loginPatient(ids, names, ages, genders, phones, addresses);
                    break;
                case 0:
                    cout << "Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        }

    } while (choice != 0);   // note the semicolon

    return 0;
}