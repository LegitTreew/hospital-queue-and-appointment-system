
#include "Patient.h"

Patient::Patient(int id, string n, int a, string g,
                 string p, string addr, string pass) {
    patientID = id;
    name = n;
    age = a;
    gender = g;
    phone = p;
    address = addr;
    password = pass;
}

int Patient::getID() const {
    return patientID;
}

string Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

string Patient::getGender() const {
    return gender;
}

string Patient::getPhone() const {
    return phone;
}

string Patient::getAddress() const {
    return address;
}

string Patient::getPassword() const {
    return password;
}

void Patient::updateInfo(string n, int a, string g,
                         string p, string addr) {
    name = n;
    age = a;
    gender = g;
    phone = p;
    address = addr;
}

void Patient::displayInfo() const {
    cout << "\nPatient ID : " << patientID;
    cout << "\nName       : " << name;
    cout << "\nAge        : " << age;
    cout << "\nGender     : " << gender;
    cout << "\nPhone      : " << phone;
    cout << "\nAddress    : " << address;
    cout << "\n-----------------------------\n";
}

