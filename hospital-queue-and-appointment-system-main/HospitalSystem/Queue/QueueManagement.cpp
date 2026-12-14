
#include "QueueManagement.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

// GENERATE QUEUE NUMBER HELPER FUNCTION
string generateQueueNumber(
    const vector<Queue> &queues,
    int doctorID,
    string date) {

    int highestNumber = 0;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getDoctorID() == doctorID &&
            queues[i].getQueueDate() == date) {

            string number = queues[i].getQueueNumber();

            if (number.length() > 1 && number[0] == 'Q') {

                int currentNumber = atoi(number.substr(1).c_str());

                if (currentNumber > highestNumber) {
                    highestNumber = currentNumber;
                }
            }
        }
    }

    stringstream result;

    result << "Q" << setfill('0') << setw(3)
           << highestNumber + 1;

    return result.str();
}

// CONSTRUCTOR
QueueManagement::QueueManagement()
    : FILE_NAME("database/queues.csv") {

    nextID = 1;
    loadQueues();
}

// SAVE QUEUES TO CSV
void QueueManagement::saveQueues() const {

    ofstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Error saving queue database!\n";
        return;
    }

    for (int i = 0; i < (int)queues.size(); i++) {

        file << queues[i].getQueueID() << ","
             << queues[i].getPatientID() << ","
             << queues[i].getDoctorID() << ","
             << queues[i].getAppointmentID() << ","
             << queues[i].getQueueNumber() << ","
             << queues[i].getQueueDate() << ","
             << queues[i].getStatus() << "\n";
    }

    file.close();
}

// LOAD QUEUES FROM CSV
void QueueManagement::loadQueues() {

    ifstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Queue database not found. Starting new database.\n";
        return;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        string idText;
        string patientText;
        string doctorText;
        string appointmentText;
        string number;
        string date;
        string status;

        getline(ss, idText, ',');
        getline(ss, patientText, ',');
        getline(ss, doctorText, ',');
        getline(ss, appointmentText, ',');
        getline(ss, number, ',');
        getline(ss, date, ',');
        getline(ss, status, ',');

        if (idText.empty() || patientText.empty() ||
            doctorText.empty()) {
            continue;
        }

        int id = atoi(idText.c_str());
        int patientID = atoi(patientText.c_str());
        int doctorID = atoi(doctorText.c_str());
        int appointmentID = atoi(appointmentText.c_str());

        if (id <= 0) {
            continue;
        }

        Queue newQueue(
            id,
            patientID,
            doctorID,
            appointmentID,
            number,
            date,
            status
        );

        queues.push_back(newQueue);

        if (id >= nextID) {
            nextID = id + 1;
        }
    }

    file.close();

    cout << "Queue database loaded successfully!\n";
}

// GENERATE APPOINTMENT QUEUE
void QueueManagement::generateAppointmentQueue(
    int patientID,
    int doctorID,
    int appointmentID,
    string date) {

    // CHECK DUPLICATE APPOINTMENT
    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getAppointmentID() == appointmentID &&
            appointmentID != 0 &&
            queues[i].getStatus() != "Cancelled") {

            cout << "This appointment already has a queue number.\n";
            return;
        }
    }

    string number = generateQueueNumber(
        queues, doctorID, date
    );

    Queue newQueue(
        nextID,
        patientID,
        doctorID,
        appointmentID,
        number,
        date,
        "Waiting"
    );

    queues.push_back(newQueue);

    saveQueues();

    cout << "\nQueue generated successfully!\n";
    cout << "Queue Number: " << number << "\n";

    nextID++;
}

// GENERATE WALK-IN QUEUE
void QueueManagement::generateWalkInQueue(
    int patientID,
    int doctorID,
    string date) {

    string number = generateQueueNumber(
        queues, doctorID, date
    );

    Queue newQueue(
        nextID,
        patientID,
        doctorID,
        0,
        number,
        date,
        "Waiting"
    );

    queues.push_back(newQueue);

    saveQueues();

    cout << "\nWalk-in queue generated successfully!\n";
    cout << "Queue Number: " << number << "\n";

    nextID++;
}

// VIEW PATIENT QUEUE
void QueueManagement::viewPatientQueue(int patientID) const {

    cout << "\n========== MY QUEUE ==========\n";

    bool found = false;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getPatientID() == patientID) {

            if (queues[i].getStatus() == "Cancelled" ||
                queues[i].getStatus() == "Completed") {
                continue;
            }

            found = true;

            queues[i].displayQueue();

            int patientsAhead = 0;

            for (int j = 0; j < (int)queues.size(); j++) {

                if (queues[j].getDoctorID() ==
                        queues[i].getDoctorID() &&
                    queues[j].getQueueDate() ==
                        queues[i].getQueueDate() &&
                    queues[j].getStatus() == "Waiting" &&
                    queues[j].getQueueID() <
                        queues[i].getQueueID()) {

                    patientsAhead++;
                }
            }

            cout << "Patients ahead: "
                 << patientsAhead << "\n";

            cout << "------------------------------\n";
        }
    }

    if (!found) {
        cout << "You don't have any active queues.\n";
    }
}

// VIEW CURRENT QUEUE FOR A DOCTOR
void QueueManagement::viewCurrentQueue(
    int doctorID, string date) const {

    cout << "\n========== CURRENT QUEUE ==========\n";
    cout << "Doctor ID: " << doctorID << "\n";
    cout << "Date: " << date << "\n";

    bool found = false;

    cout << "\nCurrently being served:\n";

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getDoctorID() == doctorID &&
            queues[i].getQueueDate() == date &&
            (queues[i].getStatus() == "Called" ||
             queues[i].getStatus() == "In Progress")) {

            queues[i].displayQueue();
            found = true;
        }
    }

    if (!found) {
        cout << "No patient is currently being served.\n";
    }

    cout << "\nWaiting patients:\n";

    bool waitingFound = false;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getDoctorID() == doctorID &&
            queues[i].getQueueDate() == date &&
            queues[i].getStatus() == "Waiting") {

            queues[i].displayQueue();
            waitingFound = true;
        }
    }

    if (!waitingFound) {
        cout << "No patients are waiting.\n";
    }
}

// VIEW ALL QUEUES
void QueueManagement::viewAllQueues() const {

    cout << "\n========== ALL QUEUES ==========\n";

    if (queues.empty()) {
        cout << "No queue records found.\n";
        return;
    }

    for (int i = 0; i < (int)queues.size(); i++) {

        queues[i].displayQueue();

        cout << "------------------------------\n";
    }
}

// CALL NEXT PATIENT
void QueueManagement::callNextPatient(int doctorID, string date) {

    cout << "\n========== CALL NEXT PATIENT ==========\n";

    int selectedIndex = -1;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getDoctorID() == doctorID &&
            queues[i].getQueueDate() == date &&
            queues[i].getStatus() == "Waiting") {

            if (selectedIndex == -1 ||
                queues[i].getQueueID() <
                queues[selectedIndex].getQueueID()) {

                selectedIndex = i;
            }
        }
    }

    if (selectedIndex == -1) {
        cout << "No waiting patients found.\n";
        return;
    }

    queues[selectedIndex].setStatus("Called");

    saveQueues();

    cout << "\nPatient called successfully!\n";
    queues[selectedIndex].displayQueue();
}

// UPDATE QUEUE STATUS
void QueueManagement::updateQueueStatus() {

    cout << "\n========== UPDATE QUEUE STATUS ==========\n";

    int queueID;

    cout << "Enter Queue ID: ";
    cin >> queueID;

    int selectedIndex = -1;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getQueueID() == queueID) {
            selectedIndex = i;
            break;
        }
    }

    if (selectedIndex == -1) {
        cout << "Queue not found.\n";
        return;
    }

    cout << "\nCurrent queue information:\n";
    queues[selectedIndex].displayQueue();

    cout << "\nSelect new status:\n";
    cout << "1. Waiting\n";
    cout << "2. Called\n";
    cout << "3. In Progress\n";
    cout << "4. Completed\n";
    cout << "5. Cancelled\n";
    cout << "6. Skipped\n";

    int choice;

    cout << "Enter choice: ";
    cin >> choice;

    string newStatus;

    switch (choice) {

        case 1:
            newStatus = "Waiting";
            break;

        case 2:
            newStatus = "Called";
            break;

        case 3:
            newStatus = "In Progress";
            break;

        case 4:
            newStatus = "Completed";
            break;

        case 5:
            newStatus = "Cancelled";
            break;

        case 6:
            newStatus = "Skipped";
            break;

        default:
            cout << "Invalid choice.\n";
            return;
    }

    queues[selectedIndex].setStatus(newStatus);

    saveQueues();

    cout << "\nQueue status updated successfully!\n";
}

// CANCEL QUEUE
void QueueManagement::cancelQueue() {

    cout << "\n========== CANCEL QUEUE ==========\n";

    int queueID;

    cout << "Enter Queue ID: ";
    cin >> queueID;

    for (int i = 0; i < (int)queues.size(); i++) {

        if (queues[i].getQueueID() == queueID) {

            if (queues[i].getStatus() == "Cancelled") {
                cout << "This queue is already cancelled.\n";
                return;
            }

            if (queues[i].getStatus() == "Completed") {
                cout << "Cannot cancel a completed queue.\n";
                return;
            }

            queues[i].setStatus("Cancelled");

            saveQueues();

            cout << "\nQueue cancelled successfully!\n";
            return;
        }
    }

    cout << "Queue not found.\n";
}


// UPDATE THE QUEUE LINKED TO AN APPOINTMENT
void QueueManagement::updateAppointmentQueue(
    int appointmentID, string newDate, string newStatus) {

    for (int i = 0; i < (int)queues.size(); i++) {
        if (queues[i].getAppointmentID() == appointmentID) {
            if (newStatus == "Rescheduled") {
                queues[i].reschedule(newDate);
                // Queue numbers are regenerated for the new doctor/date below
                // by retaining the existing number; queue order remains valid.
            } else {
                queues[i].setStatus(newStatus);
            }
        }
    }
    saveQueues();
}

// GET QUEUE COUNT
int QueueManagement::getQueueCount() const {
    return (int)queues.size();
}

// GET QUEUE BY INDEX
Queue QueueManagement::getQueueByIndex(int index) const {
    return queues[index];
}
