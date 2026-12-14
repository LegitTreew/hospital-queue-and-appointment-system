
#ifndef QUEUEMANAGEMENT_H
#define QUEUEMANAGEMENT_H

#include <vector>
#include <string>
#include "Queue.h"

using namespace std;

class QueueManagement {
private:
    vector<Queue> queues;

    int nextID;

    const string FILE_NAME;

    void saveQueues() const;
    void loadQueues();

public:
    QueueManagement();

    // Queue number generation
    void generateAppointmentQueue(int patientID, int doctorID,
                                  int appointmentID, string date);

    void generateWalkInQueue(int patientID, int doctorID,
                             string date);

    // Queue monitoring
    void viewPatientQueue(int patientID) const;
    void viewCurrentQueue(int doctorID, string date) const;
    void viewAllQueues() const;

    // Queue management
    void callNextPatient(int doctorID, string date);
    void updateQueueStatus();
    void cancelQueue();
    void updateAppointmentQueue(int appointmentID, string newDate, string newStatus);

    // Used by the report module
    int getQueueCount() const;
    Queue getQueueByIndex(int index) const;

};

#endif
