
#ifndef REPORTMANAGEMENT_H
#define REPORTMANAGEMENT_H

#include <string>
#include "../Doctor/DoctorManagement.h"
#include "../Appointment/AppointmentManagement.h"
#include "../Queue/QueueManagement.h"

using namespace std;

class ReportManagement {
private:
    DoctorManagement &doctorSystem;
    AppointmentManagement &appointmentSystem;
    QueueManagement &queueSystem;

    // Build and display a report for a date range
    void generateReport(string title, string period,
                        int fromDate, int toDate) const;

    // Export report to CSV
    void exportReportToCSV(string title, string period,
                           int fromDate, int toDate) const;

public:
    ReportManagement(DoctorManagement &doctors,
                     AppointmentManagement &appointments,
                     QueueManagement &queues);

    // Report generation
    void generateDailyReport() const;
    void generateWeeklyReport() const;
    void generateMonthlyReport() const;
};

#endif
