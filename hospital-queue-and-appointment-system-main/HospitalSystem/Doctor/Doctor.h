
#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <string>
using namespace std;

class Doctor {
private:
    int doctorID;
    string name;
    string specialization;
    string phone;
    string workingDay;
    string startTime;
    string endTime;

public:
    Doctor(int id, string n, string s, string p,
           string day, string start, string end);

    int getID() const;
    string getName() const;
    string getSpecialization() const;
    string getPhone() const;
    string getWorkingDay() const;
    string getStartTime() const;
    string getEndTime() const;

    void updateInfo(string n, string s, string p);
    void updateSchedule(string day, string start, string end);

    void displayInfo() const;
    void displaySchedule() const;
};

#endif
