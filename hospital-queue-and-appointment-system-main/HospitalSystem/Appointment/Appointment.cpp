
#include "Appointment.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Appointment::Appointment(int id, int patient, int doctor,
                         string date, string time, string status) {
    appointmentID = id;
    patientID = patient;
    doctorID = doctor;
    appointmentDate = date;
    appointmentTime = time;
    this->status = status;
}

// GETTERS
int Appointment::getAppointmentID() const {
    return appointmentID;
}

int Appointment::getPatientID() const {
    return patientID;
}

int Appointment::getDoctorID() const {
    return doctorID;
}

string Appointment::getAppointmentDate() const {
    return appointmentDate;
}

string Appointment::getAppointmentTime() const {
    return appointmentTime;
}

string Appointment::getStatus() const {
    return status;
}

// RESCHEDULE APPOINTMENT
void Appointment::rescheduleAppointment(string newDate, string newTime) {
    appointmentDate = newDate;
    appointmentTime = newTime;
}

// UPDATE STATUS
void Appointment::setStatus(string newStatus) {
    status = newStatus;
}

// DISPLAY APPOINTMENT
void Appointment::displayAppointment() const {
    cout << "\n========== APPOINTMENT INFORMATION ==========\n";

    cout << "Appointment ID: " << appointmentID << "\n";
    cout << "Patient ID: " << patientID << "\n";
    cout << "Doctor ID: " << doctorID << "\n";
    cout << "Date: " << appointmentDate << "\n";
    cout << "Time: " << appointmentTime << "\n";
    cout << "Status: " << status << "\n";
}
