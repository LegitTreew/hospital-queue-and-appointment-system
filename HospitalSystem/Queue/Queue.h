
#ifndef QUEUE_H
#define QUEUE_H

#include <string>

using namespace std;

class Queue {
private:
    int queueID;
    int patientID;
    int doctorID;
    int appointmentID;

    string queueNumber;
    string queueDate;
    string status;

public:
    // Constructor
    Queue(int id, int patient, int doctor, int appointment,
          string number, string date, string status);

    // Getters
    int getQueueID() const;
    int getPatientID() const;
    int getDoctorID() const;
    int getAppointmentID() const;

    string getQueueNumber() const;
    string getQueueDate() const;
    string getStatus() const;

    // Update queue status
    void setStatus(string newStatus);

    // Display queue information
    void displayQueue() const;
};

#endif
