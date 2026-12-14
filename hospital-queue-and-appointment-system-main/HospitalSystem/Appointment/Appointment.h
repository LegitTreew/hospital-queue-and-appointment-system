
#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>

using namespace std;

class Appointment {
private:
    int appointmentID;
    int patientID;
    int doctorID;

    string appointmentDate;
    string appointmentTime;
    string status;

public:
    // Constructor
    Appointment(int id, int patient, int doctor,
                string date, string time, string status);

    // Getters
    int getAppointmentID() const;
    int getPatientID() const;
    int getDoctorID() const;

    string getAppointmentDate() const;
    string getAppointmentTime() const;
    string getStatus() const;

    // Update appointment
    void rescheduleAppointment(string newDate, string newTime);

    // Update appointment status
    void setStatus(string newStatus);

    // Display appointment information
    void displayAppointment() const;
};

#endif
