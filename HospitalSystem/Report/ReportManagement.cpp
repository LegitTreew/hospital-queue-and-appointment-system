
#include "ReportManagement.h"

#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdio>
#include <limits>
#include <fstream>
#include <sstream>

using namespace std;

// FORMAT TEXT SAFELY FOR CSV
static string csvEscape(string value) {
    string result = "\"";

    for (int i = 0; i < (int)value.length(); i++) {
        if (value[i] == '"') {
            result += "\"\"";
        } else {
            result += value[i];
        }
    }

    result += "\"";
    return result;
}

// CONVERT DATE (YYYY-MM-DD) INTO A NUMBER (YYYYMMDD)
// Returns -1 when the date is invalid
static int reportDateToNumber(string date) {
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

    return year * 10000 + month * 100 + day;
}

// CONVERT A STRUCT TM INTO A NUMBER (YYYYMMDD)
static int reportTmToNumber(const struct tm &dateInfo) {
    return (dateInfo.tm_year + 1900) * 10000 +
           (dateInfo.tm_mon + 1) * 100 +
           dateInfo.tm_mday;
}

// CONVERT A NUMBER (YYYYMMDD) INTO TEXT (YYYY-MM-DD)
static string reportNumberToText(int number) {
    char buffer[16];

    sprintf(buffer, "%04d-%02d-%02d",
            number / 10000,
            (number / 100) % 100,
            number % 100);

    return string(buffer);
}

// CONSTRUCTOR
ReportManagement::ReportManagement(
    DoctorManagement &doctors,
    AppointmentManagement &appointments,
    QueueManagement &queues
) : doctorSystem(doctors),
    appointmentSystem(appointments),
    queueSystem(queues) {
}

// GENERATE REPORT FOR A DATE RANGE
void ReportManagement::generateReport(
    string title,
    string period,
    int fromDate,
    int toDate) const {

    cout << "\n========== " << title << " ==========\n";
    cout << "Period: " << period << "\n";

    // APPOINTMENT COUNTERS
    int totalAppointments = 0;
    int scheduledAppointments = 0;
    int completedAppointments = 0;
    int cancelledAppointments = 0;

    // QUEUE COUNTERS
    int totalQueues = 0;
    int appointmentQueues = 0;
    int walkInQueues = 0;
    int waitingQueues = 0;
    int calledQueues = 0;
    int inProgressQueues = 0;
    int completedQueues = 0;
    int cancelledQueues = 0;
    int skippedQueues = 0;

    // COUNT APPOINTMENTS
    for (int i = 0; i < appointmentSystem.getAppointmentCount(); i++) {

        Appointment current = appointmentSystem.getAppointmentByIndex(i);

        int date = reportDateToNumber(current.getAppointmentDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        totalAppointments++;

        if (current.getStatus() == "Scheduled") {
            scheduledAppointments++;
        } else if (current.getStatus() == "Completed") {
            completedAppointments++;
        } else if (current.getStatus() == "Cancelled") {
            cancelledAppointments++;
        }
    }

    // COUNT QUEUES
    for (int i = 0; i < queueSystem.getQueueCount(); i++) {

        Queue current = queueSystem.getQueueByIndex(i);

        int date = reportDateToNumber(current.getQueueDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        totalQueues++;

        if (current.getAppointmentID() == 0) {
            walkInQueues++;
        } else {
            appointmentQueues++;
        }

        if (current.getStatus() == "Waiting") {
            waitingQueues++;
        } else if (current.getStatus() == "Called") {
            calledQueues++;
        } else if (current.getStatus() == "In Progress") {
            inProgressQueues++;
        } else if (current.getStatus() == "Completed") {
            completedQueues++;
        } else if (current.getStatus() == "Cancelled") {
            cancelledQueues++;
        } else if (current.getStatus() == "Skipped") {
            skippedQueues++;
        }
    }

    // CHECK WHETHER RECORDS EXIST
    if (totalAppointments == 0 && totalQueues == 0) {
        cout << "\nNo appointment or queue records found for this period.\n";
        cout << "An empty report will still be exported.\n";
    }

    // APPOINTMENT SUMMARY
    cout << "\n--- Appointment Summary ---\n";
    cout << "Total Appointments : " << totalAppointments << "\n";
    cout << "Scheduled          : " << scheduledAppointments << "\n";
    cout << "Completed          : " << completedAppointments << "\n";
    cout << "Cancelled          : " << cancelledAppointments << "\n";

    // QUEUE SUMMARY
    cout << "\n--- Queue Summary ---\n";
    cout << "Total Queues       : " << totalQueues << "\n";
    cout << "From Appointments  : " << appointmentQueues << "\n";
    cout << "Walk-in            : " << walkInQueues << "\n";
    cout << "Waiting            : " << waitingQueues << "\n";
    cout << "Called             : " << calledQueues << "\n";
    cout << "In Progress        : " << inProgressQueues << "\n";
    cout << "Completed          : " << completedQueues << "\n";
    cout << "Cancelled          : " << cancelledQueues << "\n";
    cout << "Skipped            : " << skippedQueues << "\n";

    // DOCTOR SUMMARY
    cout << "\n--- Doctor Summary ---\n";

    cout << left
         << setw(6) << "ID"
         << setw(22) << "Doctor"
         << setw(14) << "Appointments"
         << setw(8) << "Queues"
         << setw(10) << "Served" << "\n";

    cout << "------------------------------------------------------------\n";

    bool doctorActivity = false;

    for (int i = 0; i < doctorSystem.getDoctorCount(); i++) {

        Doctor doctor = doctorSystem.getDoctorByIndex(i);

        int doctorAppointments = 0;
        int doctorQueues = 0;
        int doctorServed = 0;

        for (int j = 0; j < appointmentSystem.getAppointmentCount(); j++) {

            Appointment current = appointmentSystem.getAppointmentByIndex(j);

            int date = reportDateToNumber(current.getAppointmentDate());

            if (current.getDoctorID() == doctor.getID() &&
                date >= fromDate && date <= toDate) {

                doctorAppointments++;
            }
        }

        for (int j = 0; j < queueSystem.getQueueCount(); j++) {

            Queue current = queueSystem.getQueueByIndex(j);

            int date = reportDateToNumber(current.getQueueDate());

            if (current.getDoctorID() == doctor.getID() &&
                date >= fromDate && date <= toDate) {

                doctorQueues++;

                if (current.getStatus() == "Completed") {
                    doctorServed++;
                }
            }
        }

        if (doctorAppointments == 0 && doctorQueues == 0) {
            continue;
        }

        doctorActivity = true;

        cout << left
             << setw(6) << doctor.getID()
             << setw(22) << doctor.getName().substr(0, 20)
             << setw(14) << doctorAppointments
             << setw(8) << doctorQueues
             << setw(10) << doctorServed << "\n";
    }

    if (!doctorActivity) {
        cout << "No doctor activity found.\n";
    }

    // APPOINTMENT DETAILS
    cout << "\n--- Appointment Details ---\n";

    if (totalAppointments == 0) {
        cout << "No appointments found.\n";
    } else {

        cout << left
             << setw(6) << "ID"
             << setw(12) << "Date"
             << setw(8) << "Time"
             << setw(10) << "Patient"
             << setw(8) << "Doctor"
             << setw(12) << "Status" << "\n";

        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < appointmentSystem.getAppointmentCount(); i++) {

            Appointment current = appointmentSystem.getAppointmentByIndex(i);

            int date = reportDateToNumber(current.getAppointmentDate());

            if (date < fromDate || date > toDate) {
                continue;
            }

            cout << left
                 << setw(6) << current.getAppointmentID()
                 << setw(12) << reportNumberToText(date)
                 << setw(8) << current.getAppointmentTime()
                 << setw(10) << current.getPatientID()
                 << setw(8) << current.getDoctorID()
                 << setw(12) << current.getStatus() << "\n";
        }
    }

    // QUEUE DETAILS
    cout << "\n--- Queue Details ---\n";

    if (totalQueues == 0) {
        cout << "No queues found.\n";
    } else {

        cout << left
             << setw(8) << "Queue"
             << setw(12) << "Date"
             << setw(10) << "Patient"
             << setw(8) << "Doctor"
             << setw(12) << "Type"
             << setw(12) << "Status" << "\n";

        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < queueSystem.getQueueCount(); i++) {

            Queue current = queueSystem.getQueueByIndex(i);

            int date = reportDateToNumber(current.getQueueDate());

            if (date < fromDate || date > toDate) {
                continue;
            }

            string type = "Appointment";

            if (current.getAppointmentID() == 0) {
                type = "Walk-in";
            }

            cout << left
                 << setw(8) << current.getQueueNumber()
                 << setw(12) << reportNumberToText(date)
                 << setw(10) << current.getPatientID()
                 << setw(8) << current.getDoctorID()
                 << setw(12) << type
                 << setw(12) << current.getStatus() << "\n";
        }
    }

    cout << "\n========== END OF REPORT ==========\n";

    // EXPORT THE REPORT TO CSV
    exportReportToCSV(
        title,
        period,
        fromDate,
        toDate
    );
}

// GENERATE DAILY REPORT
void ReportManagement::generateDailyReport() const {

    string date;

    cout << "\nEnter date (YYYY-MM-DD): ";
    cin >> date;

    int dateNumber = reportDateToNumber(date);

    if (dateNumber == -1) {
        cout << "Invalid date format or date!\n";
        return;
    }

    generateReport(
        "DAILY REPORT",
        reportNumberToText(dateNumber),
        dateNumber,
        dateNumber
    );
}

// GENERATE WEEKLY REPORT
void ReportManagement::generateWeeklyReport() const {

    string date;

    cout << "\nEnter any date in the week (YYYY-MM-DD): ";
    cin >> date;

    int dateNumber = reportDateToNumber(date);

    if (dateNumber == -1) {
        cout << "Invalid date format or date!\n";
        return;
    }

    int year = dateNumber / 10000;
    int month = (dateNumber / 100) % 100;
    int day = dateNumber % 100;

    // FIND THE WEEKDAY (0 = Sunday ... 6 = Saturday)
    struct tm dateInfo = {};

    dateInfo.tm_year = year - 1900;
    dateInfo.tm_mon = month - 1;
    dateInfo.tm_mday = day;

    mktime(&dateInfo);

    // WEEK RUNS FROM MONDAY TO SUNDAY
    int daysSinceMonday = (dateInfo.tm_wday + 6) % 7;

    // FIND MONDAY
    struct tm startInfo = {};

    startInfo.tm_year = year - 1900;
    startInfo.tm_mon = month - 1;
    startInfo.tm_mday = day - daysSinceMonday;

    mktime(&startInfo);

    // FIND SUNDAY
    struct tm endInfo = {};

    endInfo.tm_year = year - 1900;
    endInfo.tm_mon = month - 1;
    endInfo.tm_mday = day - daysSinceMonday + 6;

    mktime(&endInfo);

    int startDate = reportTmToNumber(startInfo);
    int endDate = reportTmToNumber(endInfo);

    generateReport(
        "WEEKLY REPORT",
        reportNumberToText(startDate) + " to " +
            reportNumberToText(endDate),
        startDate,
        endDate
    );
}

// GENERATE MONTHLY REPORT
void ReportManagement::generateMonthlyReport() const {

    int year, month;
    char separator;

    cout << "\nEnter month (YYYY-MM): ";

    if (!(cin >> year >> separator >> month) || separator != '-') {
        cout << "Invalid month format!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (year < 1900 || month < 1 || month > 12) {
        cout << "Invalid year or month!\n";
        return;
    }

    int startDate = year * 10000 + month * 100 + 1;
    int endDate = year * 10000 + month * 100 + 31;

    char buffer[16];

    sprintf(buffer, "%04d-%02d", year, month);

    generateReport(
        "MONTHLY REPORT",
        string(buffer),
        startDate,
        endDate
    );
}
// EXPORT REPORT TO CSV
void ReportManagement::exportReportToCSV(
    string title,
    string period,
    int fromDate,
    int toDate
) const {

    // Create a filename based on the report type and period
    string filename = title;

    for (int i = 0; i < (int)filename.length(); i++) {
        if (filename[i] == ' ') {
            filename[i] = '_';
        }

        if (filename[i] >= 'A' && filename[i] <= 'Z') {
            filename[i] = filename[i] + 32;
        }
    }

    for (int i = 0; i < (int)period.length(); i++) {
        if (period[i] == ' ') {
            period[i] = '_';
        }
    }

    filename += "_" + period + ".csv";

    ofstream file(filename.c_str());

    if (!file.is_open()) {
        cout << "\nError: Could not create CSV report file.\n";
        return;
    }

    // CSV column headings
    file << "Section,Metric,Value,"
         << "ID,Date,Time,Patient ID,Doctor ID,"
         << "Doctor Name,Queue Number,Type,Status,"
         << "Appointments,Queues,Served\n";

    // APPOINTMENT SUMMARY
    int totalAppointments = 0;
    int scheduledAppointments = 0;
    int completedAppointments = 0;
    int cancelledAppointments = 0;

    for (int i = 0; i < appointmentSystem.getAppointmentCount(); i++) {

        Appointment current =
            appointmentSystem.getAppointmentByIndex(i);

        int date = reportDateToNumber(current.getAppointmentDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        totalAppointments++;

        if (current.getStatus() == "Scheduled") {
            scheduledAppointments++;
        } else if (current.getStatus() == "Completed") {
            completedAppointments++;
        } else if (current.getStatus() == "Cancelled") {
            cancelledAppointments++;
        }
    }

    file << "Appointment Summary,Total Appointments,"
         << totalAppointments << "\n";

    file << "Appointment Summary,Scheduled,"
         << scheduledAppointments << "\n";

    file << "Appointment Summary,Completed,"
         << completedAppointments << "\n";

    file << "Appointment Summary,Cancelled,"
         << cancelledAppointments << "\n";

    // QUEUE SUMMARY
    int totalQueues = 0;
    int appointmentQueues = 0;
    int walkInQueues = 0;
    int waitingQueues = 0;
    int calledQueues = 0;
    int inProgressQueues = 0;
    int completedQueues = 0;
    int cancelledQueues = 0;
    int skippedQueues = 0;

    for (int i = 0; i < queueSystem.getQueueCount(); i++) {

        Queue current = queueSystem.getQueueByIndex(i);

        int date = reportDateToNumber(current.getQueueDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        totalQueues++;

        if (current.getAppointmentID() == 0) {
            walkInQueues++;
        } else {
            appointmentQueues++;
        }

        if (current.getStatus() == "Waiting") {
            waitingQueues++;
        } else if (current.getStatus() == "Called") {
            calledQueues++;
        } else if (current.getStatus() == "In Progress") {
            inProgressQueues++;
        } else if (current.getStatus() == "Completed") {
            completedQueues++;
        } else if (current.getStatus() == "Cancelled") {
            cancelledQueues++;
        } else if (current.getStatus() == "Skipped") {
            skippedQueues++;
        }
    }

    file << "Queue Summary,Total Queues,"
         << totalQueues << "\n";

    file << "Queue Summary,Appointment Queues,"
         << appointmentQueues << "\n";

    file << "Queue Summary,Walk-in Queues,"
         << walkInQueues << "\n";

    file << "Queue Summary,Waiting,"
         << waitingQueues << "\n";

    file << "Queue Summary,Called,"
         << calledQueues << "\n";

    file << "Queue Summary,In Progress,"
         << inProgressQueues << "\n";

    file << "Queue Summary,Completed,"
         << completedQueues << "\n";

    file << "Queue Summary,Cancelled,"
         << cancelledQueues << "\n";

    file << "Queue Summary,Skipped,"
         << skippedQueues << "\n";

    // DOCTOR SUMMARY
    for (int i = 0; i < doctorSystem.getDoctorCount(); i++) {

        Doctor doctor = doctorSystem.getDoctorByIndex(i);

        int doctorAppointments = 0;
        int doctorQueues = 0;
        int doctorServed = 0;

        for (int j = 0;
             j < appointmentSystem.getAppointmentCount();
             j++) {

            Appointment current =
                appointmentSystem.getAppointmentByIndex(j);

            int date = reportDateToNumber(
                current.getAppointmentDate()
            );

            if (current.getDoctorID() == doctor.getID() &&
                date >= fromDate && date <= toDate) {

                doctorAppointments++;
            }
        }

        for (int j = 0;
             j < queueSystem.getQueueCount();
             j++) {

            Queue current = queueSystem.getQueueByIndex(j);

            int date = reportDateToNumber(current.getQueueDate());

            if (current.getDoctorID() == doctor.getID() &&
                date >= fromDate && date <= toDate) {

                doctorQueues++;

                if (current.getStatus() == "Completed") {
                    doctorServed++;
                }
            }
        }

        if (doctorAppointments == 0 && doctorQueues == 0) {
            continue;
        }

        file << "Doctor Summary,,,";
        file << doctor.getID() << ",,,,,";
        file << csvEscape(doctor.getName()) << ",,,,";
        file << doctorAppointments << ",";
        file << doctorQueues << ",";
        file << doctorServed << "\n";
    }

    // APPOINTMENT DETAILS
    for (int i = 0; i < appointmentSystem.getAppointmentCount(); i++) {

        Appointment current =
            appointmentSystem.getAppointmentByIndex(i);

        int date = reportDateToNumber(current.getAppointmentDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        file << "Appointment Detail,,,";
        file << current.getAppointmentID() << ",";
        file << reportNumberToText(date) << ",";
        file << current.getAppointmentTime() << ",";
        file << current.getPatientID() << ",";
        file << current.getDoctorID() << ",";
        file << ",";
        file << ",";
        file << ",";
        file << csvEscape(current.getStatus()) << "\n";
    }

    // QUEUE DETAILS
    for (int i = 0; i < queueSystem.getQueueCount(); i++) {

        Queue current = queueSystem.getQueueByIndex(i);

        int date = reportDateToNumber(current.getQueueDate());

        if (date < fromDate || date > toDate) {
            continue;
        }

        string type = "Appointment";

        if (current.getAppointmentID() == 0) {
            type = "Walk-in";
        }

        file << "Queue Detail,,,";
        file << current.getQueueID() << ",";
        file << reportNumberToText(date) << ",";
        file << ",";
        file << current.getPatientID() << ",";
        file << current.getDoctorID() << ",";
        file << ",";
        file << csvEscape(current.getQueueNumber()) << ",";
        file << csvEscape(type) << ",";
        file << csvEscape(current.getStatus()) << "\n";
    }

    file.close();

    cout << "\nCSV report successfully created!\n";
    cout << "File name: " << filename << "\n";
}
