
#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
using namespace std;

class Patient {
private:
    int patientID;
    string name;
    int age;
    string gender;
    string phone;
    string address;
    string password;

public:
    Patient(int id, string n, int a, string g,
            string p, string addr, string pass);

    int getID() const;
    string getName() const;
    int getAge() const;
    string getGender() const;
    string getPhone() const;
    string getAddress() const;
    string getPassword() const;

    void updateInfo(string n, int a, string g,
                    string p, string addr);

    void displayInfo() const;
};

#endif
