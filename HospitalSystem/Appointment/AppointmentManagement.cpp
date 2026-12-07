
#include "AppointmentManagement.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdio>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// CONVERT TIME (HH:MM) INTO MINUTES
int convertTimeToMinutes(string time) {
    int hour, minute;

    if (sscanf(time.c_str(), "%d:%d", &hour, &minute) != 2) {
        return -1;
    }

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return -1;
    }

    return hour * 60 + minute;
}

// CONVERT MINUTES INTO HH:MM
string convertMinutesToTime(int minutes) {
    int hour = minutes / 60;
    int minute = minutes % 60;

    char buffer[6];
    sprintf(buffer, "%02d:%02d", hour, minute);

    return string(buffer);
}

// GET WEEKDAY FROM DATE
int getWeekday(string date) {
    int year, month, day;

    if (sscanf(date.c_str(), "%d-%d-%d", &year, &month, &day) != 3) {
        return -1;
    }

    struct tm dateInfo = {};

    dateInfo.tm_year = year - 1900;
    dateInfo.tm_mon = month - 1;
    dateInfo.tm_mday = day;

    mktime(&dateInfo);

    // Check whether the date was valid
    if (dateInfo.tm_year != year - 1900 ||
        dateInfo.tm_mon != month - 1 ||
        dateInfo.tm_mday != day) {
        return -1;
    }

    return dateInfo.tm_wday;
}

// CHECK DOCTOR WORKING DAY
bool isDoctorWorking(string workingDay, int weekday) {
    string days[] = {
        "sunday", "monday", "tuesday", "wednesday",
        "thursday", "friday", "saturday"
    };

    // Convert working day to lowercase and remove spaces
    string schedule = "";

    for (int i = 0; i < (int)workingDay.length(); i++) {
        if (workingDay[i] != ' ') {
            schedule += tolower(workingDay[i]);
        }
    }

    // Check a single working day
    if (schedule.find('-') == string::npos) {
        return schedule == days[weekday];
    }

    // Check a range, such as Monday-Friday
    int separator = (int)schedule.find('-');

    string startDay = schedule.substr(0, separator);
    string endDay = schedule.substr(separator + 1);

    int start = -1;
    int end = -1;

    for (int i = 0; i < 7; i++) {
        if (days[i] == startDay) start = i;
        if (days[i] == endDay) end = i;
    }

    if (start == -1 || end == -1) {
        return false;
    }

    if (start <= end) {
        return weekday >= start && weekday <= end;
    }

    return weekday >= start || weekday <= end;
}


// CONSTRUCTOR
AppointmentManagement::AppointmentManagement(
    DoctorManagement &doctors,
    QueueManagement &queues
) : doctorSystem(doctors), queueSystem(queues) {

    nextID = 1;
    loadAppointments();
}

// SAVE APPOINTMENTS
void AppointmentManagement::saveAppointments() const {
    ofstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        cout << "Error saving appointments!\n";
        return;
    }

    for (int i = 0; i < (int)appointments.size(); i++) {
        file << appointments[i].getAppointmentID() << ","
             << appointments[i].getPatientID() << ","
             << appointments[i].getDoctorID() << ","
             << appointments[i].getAppointmentDate() << ","
             << appointments[i].getAppointmentTime() << ","
             << appointments[i].getStatus() << "\n";
    }

    file.close();
}

// LOAD APPOINTMENTS
void AppointmentManagement::loadAppointments() {
    ifstream file(FILE_NAME.c_str());

    if (!file.is_open()) {
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string idStr;
        string patientStr;
        string doctorStr;
        string date;
        string time;
        string status;

        getline(ss, idStr, ',');
        getline(ss, patientStr, ',');
        getline(ss, doctorStr, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');
        getline(ss, status, ',');

        if (idStr.empty() || patientStr.empty() ||
            doctorStr.empty()) {
            continue;
        }

        int id = stoi(idStr);
        int patientID = stoi(patientStr);
        int doctorID = stoi(doctorStr);

        Appointment appointment(
            id,
            patientID,
            doctorID,
            date,
            time,
            status
        );

        appointments.push_back(appointment);

        if (id >= nextID) {
            nextID = id + 1;
        }
    }

    file.close();
} 
// BOOK APPOINTMENT
void AppointmentManagement::bookAppointment(int patientID) {

    cout << "\n========== APPOINTMENT BOOKING ==========\n";

    // CHECK WHETHER DOCTORS EXIST
    if (doctorSystem.getDoctorCount() == 0) {
        cout << "No doctors available. Please try again later.\n";
        return;
    }

    // DISPLAY DOCTORS
    cout << "\n--- Available Doctors ---\n";

    doctorSystem.viewAvailableDoctors();

    // SELECT DOCTOR
    int doctorID;

    cout << "\nEnter Doctor ID: ";

    if (!(cin >> doctorID)) {
        cout << "Invalid Doctor ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Doctor selectedDoctor(0, "", "", "", "", "", "");
    bool doctorFound = false;

    for (int i = 0; i < doctorSystem.getDoctorCount(); i++) {

        Doctor currentDoctor = doctorSystem.getDoctorByIndex(i);

        if (currentDoctor.getID() == doctorID) {
            selectedDoctor = currentDoctor;
            doctorFound = true;
            break;
        }
    }

    if (!doctorFound) {
        cout << "Doctor not found!\n";
        return;
    }

    cout << "\nSelected Doctor: " << selectedDoctor.getName();
    cout << "\nDepartment: " << selectedDoctor.getSpecialization();

    // ENTER APPOINTMENT DATE
    string appointmentDate;

    cout << "\n\nEnter appointment date (YYYY-MM-DD): ";
    cin >> appointmentDate;

    int weekday = getWeekday(appointmentDate);

    if (weekday == -1) {
        cout << "Invalid date format or date!\n";
        return;
    }

    // CHECK DOCTOR WORKING DAY
    if (!isDoctorWorking(selectedDoctor.getWorkingDay(), weekday)) {
        cout << "This doctor does not work on that day.\n";
        return;
    }

    // GET DOCTOR WORKING HOURS
    int startMinutes = convertTimeToMinutes(selectedDoctor.getStartTime());
    int endMinutes = convertTimeToMinutes(selectedDoctor.getEndTime());

    if (startMinutes < 0 || endMinutes < 0 ||
        endMinutes <= startMinutes) {
        cout << "Doctor schedule is invalid. Please contact admin.\n";
        return;
    }

    // DISPLAY AVAILABLE TIME SLOTS
    cout << "\n--- Available Appointment Slots ---\n";

    int slotCount = 0;

    for (int time = startMinutes; time + 30 <= endMinutes; time += 30) {

        bool booked = false;

        for (int i = 0; i < (int)appointments.size(); i++) {

            if (appointments[i].getDoctorID() == doctorID &&
                appointments[i].getAppointmentDate() == appointmentDate &&
                appointments[i].getAppointmentTime() == convertMinutesToTime(time) &&
                appointments[i].getStatus() != "Cancelled") {

                booked = true;
                break;
            }
        }

        if (!booked) {
            cout << ++slotCount << ". "
                 << convertMinutesToTime(time) << "\n";
        }
    }

    if (slotCount == 0) {
        cout << "No available appointment slots.\n";
        return;
    }

    // SELECT APPOINTMENT TIME
    int selectedSlot;

    cout << "\nSelect a time slot (enter number): ";

    if (!(cin >> selectedSlot)) {
        cout << "Invalid selection!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (selectedSlot < 1 || selectedSlot > slotCount) {
        cout << "Invalid time slot selection!\n";
        return;
    }

    // FIND SELECTED TIME
    int currentSlot = 0;
    string selectedTime;

    for (int time = startMinutes; time + 30 <= endMinutes; time += 30) {

        bool booked = false;

        for (int i = 0; i < (int)appointments.size(); i++) {

            if (appointments[i].getDoctorID() == doctorID &&
                appointments[i].getAppointmentDate() == appointmentDate &&
                appointments[i].getAppointmentTime() == convertMinutesToTime(time) &&
                appointments[i].getStatus() != "Cancelled") {

                booked = true;
                break;
            }
        }

        if (!booked) {
            currentSlot++;

            if (currentSlot == selectedSlot) {
                selectedTime = convertMinutesToTime(time);
                break;
            }
        }
    }

    // CREATE APPOINTMENT
    Appointment newAppointment(
        nextID,
        patientID,
        doctorID,
        appointmentDate,
        selectedTime,
        "Scheduled"
    );

    appointments.push_back(newAppointment);

    // SAVE TO CSV
    saveAppointments();
    
    queueSystem.generateAppointmentQueue(
    patientID,
    doctorID,
    nextID,
    appointmentDate
);
    // DISPLAY CONFIRMATION
    cout << "\nAppointment booked successfully!\n";
    cout << "Appointment ID: " << nextID << "\n";
    cout << "Doctor: " << selectedDoctor.getName() << "\n";
    cout << "Date: " << appointmentDate << "\n";
    cout << "Time: " << selectedTime << "\n";
    cout << "Status: Scheduled\n";

    nextID++;
}

// GET APPOINTMENT COUNT
int AppointmentManagement::getAppointmentCount() const {
    return (int)appointments.size();
}

// GET APPOINTMENT BY INDEX
Appointment AppointmentManagement::getAppointmentByIndex(int index) const {
    return appointments[index];
}
