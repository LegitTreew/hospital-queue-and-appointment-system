
#ifndef APPOINTMENTMANAGEMENT_H
#define APPOINTMENTMANAGEMENT_H

#include <vector>
#include <string>
#include "Appointment.h"
#include "../Doctor/DoctorManagement.h"
#include "../Queue/QueueManagement.h"

using namespace std;

class AppointmentManagement {
private:
    vector<Appointment> appointments;
    int nextID;

    QueueManagement &queueSystem;
    DoctorManagement &doctorSystem;

    const string FILE_NAME = "database/appointments.csv";

    void saveAppointments() const;
    void loadAppointments();

public:
    AppointmentManagement(DoctorManagement &doctors,
                      QueueManagement &queues);

    void bookAppointment(int patientID);
    void viewAppointments(int patientID) const;
    void viewAllAppointments() const;
    void searchAppointment();
    void rescheduleAppointment(int patientID);
    void cancelAppointment(int patientID);
    void updateAppointmentStatus();
    void viewAppointmentHistory(int patientID) const;

    // Used by the report module
    int getAppointmentCount() const;
    Appointment getAppointmentByIndex(int index) const;
};

#endif
