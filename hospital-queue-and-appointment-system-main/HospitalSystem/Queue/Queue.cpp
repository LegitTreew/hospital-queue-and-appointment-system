
#include "Queue.h"
#include <iostream>

using namespace std;

// CONSTRUCTOR
Queue::Queue(int id, int patient, int doctor, int appointment,
             string number, string date, string status) {

    queueID = id;
    patientID = patient;
    doctorID = doctor;
    appointmentID = appointment;

    queueNumber = number;
    queueDate = date;
    this->status = status;
}

// GETTERS
int Queue::getQueueID() const {
    return queueID;
}

int Queue::getPatientID() const {
    return patientID;
}

int Queue::getDoctorID() const {
    return doctorID;
}

int Queue::getAppointmentID() const {
    return appointmentID;
}

string Queue::getQueueNumber() const {
    return queueNumber;
}

string Queue::getQueueDate() const {
    return queueDate;
}

string Queue::getStatus() const {
    return status;
}

// UPDATE STATUS
void Queue::setStatus(string newStatus) {
    status = newStatus;
}

void Queue::reschedule(string newDate) {
    queueDate = newDate;
    status = "Waiting";
}

// DISPLAY QUEUE
void Queue::displayQueue() const {

    cout << "\n========== QUEUE INFORMATION ==========\n";

    cout << "Queue ID       : " << queueID << "\n";
    cout << "Queue Number   : " << queueNumber << "\n";
    cout << "Patient ID     : " << patientID << "\n";
    cout << "Doctor ID      : " << doctorID << "\n";

    if (appointmentID == 0) {
        cout << "Appointment    : Walk-in\n";
    } else {
        cout << "Appointment ID : " << appointmentID << "\n";
    }

    cout << "Date           : " << queueDate << "\n";
    cout << "Status         : " << status << "\n";
}
