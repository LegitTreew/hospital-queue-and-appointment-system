#include "ReportManagement.h"

#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdio>
#include <limits>
#include <fstream>

using namespace std;

namespace {

int dateToNumber(const string &date) {
    int year, month, day;
    char extra;

    if (sscanf(date.c_str(), "%d-%d-%d%c", &year, &month, &day, &extra) != 3)
        return -1;

    tm info = {};
    info.tm_year = year - 1900;
    info.tm_mon = month - 1;
    info.tm_mday = day;
    mktime(&info);

    if (info.tm_year != year - 1900 || info.tm_mon != month - 1 || info.tm_mday != day)
        return -1;

    return year * 10000 + month * 100 + day;
}

string numberToDate(int value) {
    char buffer[16];
    sprintf(buffer, "%04d-%02d-%02d", value / 10000,
            (value / 100) % 100, value % 100);
    return buffer;
}

string csvEscape(const string &value) {
    string result = "\"";
    for (size_t i = 0; i < value.length(); ++i) {
        if (value[i] == '"') result += "\"\"";
        else result += value[i];
    }
    return result + "\"";
}

struct ReportTotals {
    int appointments = 0;
    int scheduled = 0;
    int completedAppointments = 0;
    int cancelledAppointments = 0;
    int queues = 0;
    int waiting = 0;
    int completedQueues = 0;
    int cancelledQueues = 0;
};

bool inDateRange(const string &date, int fromDate, int toDate) {
    int value = dateToNumber(date);
    return value >= fromDate && value <= toDate;
}

} // namespace

ReportManagement::ReportManagement(
    DoctorManagement &doctors,
    AppointmentManagement &appointments,
    QueueManagement &queues
) : doctorSystem(doctors), appointmentSystem(appointments), queueSystem(queues) {
}

void ReportManagement::generateReport(
    string title, string period, int fromDate, int toDate) const {

    ReportTotals totals;

    for (int i = 0; i < appointmentSystem.getAppointmentCount(); ++i) {
        Appointment appointment = appointmentSystem.getAppointmentByIndex(i);
        if (!inDateRange(appointment.getAppointmentDate(), fromDate, toDate)) continue;

        ++totals.appointments;
        if (appointment.getStatus() == "Scheduled") ++totals.scheduled;
        else if (appointment.getStatus() == "Completed") ++totals.completedAppointments;
        else if (appointment.getStatus() == "Cancelled") ++totals.cancelledAppointments;
    }

    for (int i = 0; i < queueSystem.getQueueCount(); ++i) {
        Queue queue = queueSystem.getQueueByIndex(i);
        if (!inDateRange(queue.getQueueDate(), fromDate, toDate)) continue;

        ++totals.queues;
        if (queue.getStatus() == "Waiting") ++totals.waiting;
        else if (queue.getStatus() == "Completed") ++totals.completedQueues;
        else if (queue.getStatus() == "Cancelled") ++totals.cancelledQueues;
    }

    cout << "\n========== " << title << " ==========\n";
    cout << "Period: " << period << "\n\n";
    cout << "Appointment Summary\n";
    cout << "Total appointments : " << totals.appointments << "\n";
    cout << "Scheduled          : " << totals.scheduled << "\n";
    cout << "Completed          : " << totals.completedAppointments << "\n";
    cout << "Cancelled          : " << totals.cancelledAppointments << "\n\n";
    cout << "Queue Summary\n";
    cout << "Total queues       : " << totals.queues << "\n";
    cout << "Waiting            : " << totals.waiting << "\n";
    cout << "Completed          : " << totals.completedQueues << "\n";
    cout << "Cancelled          : " << totals.cancelledQueues << "\n";

    if (totals.appointments == 0 && totals.queues == 0)
        cout << "\nNo records found for this period.\n";

    cout << "\n================================\n";
    exportReportToCSV(title, period, fromDate, toDate);
}

void ReportManagement::generateDailyReport() const {
    string date;
    cout << "\nEnter date (YYYY-MM-DD): ";
    cin >> date;

    int value = dateToNumber(date);
    if (value == -1) {
        cout << "Invalid date. Please use YYYY-MM-DD.\n";
        return;
    }
    generateReport("DAILY REPORT", numberToDate(value), value, value);
}

void ReportManagement::generateWeeklyReport() const {
    string date;
    cout << "\nEnter any date in the week (YYYY-MM-DD): ";
    cin >> date;

    int value = dateToNumber(date);
    if (value == -1) {
        cout << "Invalid date. Please use YYYY-MM-DD.\n";
        return;
    }

    tm info = {};
    info.tm_year = value / 10000 - 1900;
    info.tm_mon = (value / 100) % 100 - 1;
    info.tm_mday = value % 100;
    mktime(&info);

    int daysFromMonday = (info.tm_wday + 6) % 7;
    tm monday = info;
    monday.tm_mday -= daysFromMonday;
    mktime(&monday);

    tm sunday = monday;
    sunday.tm_mday += 6;
    mktime(&sunday);

    int start = (monday.tm_year + 1900) * 10000 +
                (monday.tm_mon + 1) * 100 + monday.tm_mday;
    int end = (sunday.tm_year + 1900) * 10000 +
              (sunday.tm_mon + 1) * 100 + sunday.tm_mday;

    generateReport("WEEKLY REPORT", numberToDate(start) + " to " +
                   numberToDate(end), start, end);
}

void ReportManagement::generateMonthlyReport() const {
    int year, month;
    char separator;
    cout << "\nEnter month (YYYY-MM): ";

    if (!(cin >> year >> separator >> month) || separator != '-') {
        cout << "Invalid month. Please use YYYY-MM.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (year < 1900 || month < 1 || month > 12) {
        cout << "Invalid month.\n";
        return;
    }

    tm lastDay = {};
    lastDay.tm_year = year - 1900;
    lastDay.tm_mon = month;
    lastDay.tm_mday = 0;
    mktime(&lastDay);

    int start = year * 10000 + month * 100 + 1;
    int end = (lastDay.tm_year + 1900) * 10000 +
              (lastDay.tm_mon + 1) * 100 + lastDay.tm_mday;

    char period[8];
    sprintf(period, "%04d-%02d", year, month);
    generateReport("MONTHLY REPORT", period, start, end);
}

void ReportManagement::exportReportToCSV(
    string title, string period, int fromDate, int toDate) const {

    string filename = title;
    for (size_t i = 0; i < filename.length(); ++i) {
        if (filename[i] == ' ') filename[i] = '_';
        else if (filename[i] >= 'A' && filename[i] <= 'Z')
            filename[i] = static_cast<char>(filename[i] + ('a' - 'A'));
    }
    for (size_t i = 0; i < period.length(); ++i)
        if (period[i] == ' ') period[i] = '_';

    filename += "_" + period + ".csv";
    ofstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "\nCould not create CSV report.\n";
        return;
    }

    file << "Section,Metric,Value,Appointment ID,Date,Time,Patient ID,Doctor ID,Queue Number,Type,Status\n";

    int totalAppointments = 0, scheduled = 0, completed = 0, cancelled = 0;
    for (int i = 0; i < appointmentSystem.getAppointmentCount(); ++i) {
        Appointment appointment = appointmentSystem.getAppointmentByIndex(i);
        if (!inDateRange(appointment.getAppointmentDate(), fromDate, toDate)) continue;

        ++totalAppointments;
        if (appointment.getStatus() == "Scheduled") ++scheduled;
        else if (appointment.getStatus() == "Completed") ++completed;
        else if (appointment.getStatus() == "Cancelled") ++cancelled;
    }

    int totalQueues = 0, waiting = 0, completedQueues = 0, cancelledQueues = 0;
    for (int i = 0; i < queueSystem.getQueueCount(); ++i) {
        Queue queue = queueSystem.getQueueByIndex(i);
        if (!inDateRange(queue.getQueueDate(), fromDate, toDate)) continue;

        ++totalQueues;
        if (queue.getStatus() == "Waiting") ++waiting;
        else if (queue.getStatus() == "Completed") ++completedQueues;
        else if (queue.getStatus() == "Cancelled") ++cancelledQueues;
    }

    file << "Appointment Summary,Total Appointments," << totalAppointments << "\n";
    file << "Appointment Summary,Scheduled," << scheduled << "\n";
    file << "Appointment Summary,Completed," << completed << "\n";
    file << "Appointment Summary,Cancelled," << cancelled << "\n";
    file << "Queue Summary,Total Queues," << totalQueues << "\n";
    file << "Queue Summary,Waiting," << waiting << "\n";
    file << "Queue Summary,Completed," << completedQueues << "\n";
    file << "Queue Summary,Cancelled," << cancelledQueues << "\n";

    for (int i = 0; i < appointmentSystem.getAppointmentCount(); ++i) {
        Appointment appointment = appointmentSystem.getAppointmentByIndex(i);
        if (!inDateRange(appointment.getAppointmentDate(), fromDate, toDate)) continue;

        file << "Appointment Detail,,,"
             << appointment.getAppointmentID() << ","
             << csvEscape(appointment.getAppointmentDate()) << ","
             << csvEscape(appointment.getAppointmentTime()) << ","
             << appointment.getPatientID() << ","
             << appointment.getDoctorID() << ",,,"
             << csvEscape(appointment.getStatus()) << "\n";
    }

    for (int i = 0; i < queueSystem.getQueueCount(); ++i) {
        Queue queue = queueSystem.getQueueByIndex(i);
        if (!inDateRange(queue.getQueueDate(), fromDate, toDate)) continue;

        string type = queue.getAppointmentID() == 0 ? "Walk-in" : "Appointment";
        file << "Queue Detail,,,"
             << queue.getQueueID() << ","
             << csvEscape(queue.getQueueDate()) << ",,,"
             << queue.getPatientID() << ","
             << queue.getDoctorID() << ","
             << csvEscape(queue.getQueueNumber()) << ","
             << csvEscape(type) << ","
             << csvEscape(queue.getStatus()) << "\n";
    }

    file.close();
    cout << "\nCSV report created: " << filename << "\n";
}
