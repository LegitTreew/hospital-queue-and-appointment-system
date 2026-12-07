
#include "Doctor.h"

Doctor::Doctor(int id, string n, string s, string p,
               string day, string start, string end) {
    doctorID = id;
    name = n;
    specialization = s;
    phone = p;
    workingDay = day;
    startTime = start;
    endTime = end;
}

int Doctor::getID() const {
    return doctorID;
}

string Doctor::getName() const {
    return name;
}

string Doctor::getSpecialization() const {
    return specialization;
}

string Doctor::getPhone() const {
    return phone;
}

string Doctor::getWorkingDay() const {
    return workingDay;
}

string Doctor::getStartTime() const {
    return startTime;
}

string Doctor::getEndTime() const {
    return endTime;
}

void Doctor::updateInfo(string n, string s, string p) {
    name = n;
    specialization = s;
    phone = p;
}

void Doctor::updateSchedule(string day, string start, string end) {
    workingDay = day;
    startTime = start;
    endTime = end;
}

void Doctor::displayInfo() const {
    cout << "\nDoctor ID      : " << doctorID;
    cout << "\nName           : " << name;
    cout << "\nSpecialization : " << specialization;
    cout << "\nPhone          : " << phone;
    cout << "\n-----------------------------\n";
}

void Doctor::displaySchedule() const {
    cout << "\nDoctor         : " << name;
    cout << "\nSpecialization : " << specialization;
    cout << "\nWorking Day    : " << workingDay;
    cout << "\nWorking Hours  : " << startTime << " - " << endTime;
    cout << "\n-----------------------------\n";
}
