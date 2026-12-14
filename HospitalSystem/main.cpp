
#include <iostream>
#include <limits>
#include <string>

#include "Authentication/Auth.h"
#include "Patient/PatientManagement.h"
#include "Doctor/DoctorManagement.h"
#include "Appointment/AppointmentManagement.h"
#include "Queue/QueueManagement.h"
#include "Report/ReportManagement.h"

using namespace std;


// ADMIN DASHBOARD

void adminMenu(
    PatientManagement &patientSystem,
    DoctorManagement &doctorSystem,
    QueueManagement &queueSystem,
    ReportManagement &reportSystem,
    AppointmentManagement &appointmentSystem
) {

    int choice;

    do {

        cout << "\n================================\n";
        cout << "         ADMIN DASHBOARD\n";
        cout << "================================\n";
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Queue Management\n";
        cout << "4. Reports\n";
        cout << "5. Appointment Management\n";
        cout << "0. Logout\n";
        cout << "================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice) {

            // PATIENT MANAGEMENT

            case 1: {

                int patientChoice;

                do {

                    cout << "\n================================\n";
                    cout << "       PATIENT MANAGEMENT\n";
                    cout << "================================\n";
                    cout << "1. Register Patient\n";
                    cout << "2. View All Patients\n";
                    cout << "3. Search Patient\n";
                    cout << "4. Update Patient Information\n";
                    cout << "5. Delete Patient Record\n";
                    cout << "0. Back to Admin Dashboard\n";
                    cout << "================================\n";

                    cout << "Enter your choice: ";

                    if (!(cin >> patientChoice)) {

                        cout << "Invalid input!\n";

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        continue;
                    }

                    switch (patientChoice) {

                        case 1:
                            patientSystem.registerPatient();
                            break;

                        case 2:
                            patientSystem.viewPatients();
                            break;

                        case 3:
                            patientSystem.searchPatient();
                            break;

                        case 4:
                            patientSystem.updatePatient();
                            break;

                        case 5:
                            patientSystem.deletePatient();
                            break;

                        case 0:
                            cout << "Returning to Admin Dashboard...\n";
                            break;

                        default:
                            cout << "Invalid choice!\n";
                    }

                } while (patientChoice != 0);

                break;
            }


            // DOCTOR MANAGEMENT

            case 2: {

                int doctorChoice;

                do {

                    cout << "\n================================\n";
                    cout << "        DOCTOR MANAGEMENT\n";
                    cout << "================================\n";
                    cout << "1. Register Doctor\n";
                    cout << "2. View All Doctors\n";
                    cout << "3. Search Doctor\n";
                    cout << "4. Update Doctor Information\n";
                    cout << "5. Delete Doctor\n";
                    cout << "6. Set Doctor Schedule\n";
                    cout << "7. View Doctor Schedules\n";
                    cout << "0. Back to Admin Dashboard\n";
                    cout << "================================\n";

                    cout << "Enter your choice: ";

                    if (!(cin >> doctorChoice)) {

                        cout << "Invalid input!\n";

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        continue;
                    }

                    switch (doctorChoice) {

                        case 1:
                            doctorSystem.registerDoctor();
                            break;

                        case 2:
                            doctorSystem.viewDoctors();
                            break;

                        case 3:
                            doctorSystem.searchDoctor();
                            break;

                        case 4:
                            doctorSystem.updateDoctor();
                            break;

                        case 5:
                            doctorSystem.deleteDoctor();
                            break;

                        case 6:
                            doctorSystem.setDoctorSchedule();
                            break;

                        case 7:
                            doctorSystem.viewDoctorSchedules();
                            break;

                        case 0:
                            cout << "Returning to Admin Dashboard...\n";
                            break;

                        default:
                            cout << "Invalid choice!\n";
                    }

                } while (doctorChoice != 0);

                break;
            }


            // QUEUE MANAGEMENT

            case 3: {

                int queueChoice;

                do {

                    cout << "\n========== QUEUE MANAGEMENT ==========\n";
                    cout << "1. View All Queues\n";
                    cout << "2. View Current Queue\n";
                    cout << "3. Call Next Patient\n";
                    cout << "4. Update Queue Status\n";
                    cout << "5. Cancel Queue\n";
                    cout << "6. Generate Walk-in Queue\n";
                    cout << "0. Back to Admin Menu\n";

                    cout << "Enter choice: ";

                    if (!(cin >> queueChoice)) {

                        cout << "Invalid input!\n";

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        continue;
                    }

                    switch (queueChoice) {

                        case 1:
                            queueSystem.viewAllQueues();
                            break;

                        case 2: {

                            int doctorID;
                            string date;

                            cout << "Enter Doctor ID: ";
                            cin >> doctorID;

                            cout << "Enter date (YYYY-MM-DD): ";
                            cin >> date;

                            queueSystem.viewCurrentQueue(doctorID, date);

                            break;
                        }

                        case 3: {

                            int doctorID;
                            string date;

                            cout << "Enter Doctor ID: ";
                            cin >> doctorID;

                            cout << "Enter date (YYYY-MM-DD): ";
                            cin >> date;

                            queueSystem.callNextPatient(doctorID, date);

                            break;
                        }

                        case 4:
                            queueSystem.updateQueueStatus();
                            break;

                        case 5:
                            queueSystem.cancelQueue();
                            break;

                        case 6: {

                            int patientID;
                            int doctorID;
                            string date;

                            cout << "Enter Patient ID: ";
                            cin >> patientID;

                            cout << "Enter Doctor ID: ";
                            cin >> doctorID;

                            cout << "Enter date (YYYY-MM-DD): ";
                            cin >> date;

                            queueSystem.generateWalkInQueue(
                                patientID,
                                doctorID,
                                date
                            );

                            break;
                        }

                        case 0:
                            cout << "Returning to Admin Menu...\n";
                            break;

                        default:
                            cout << "Invalid choice!\n";
                    }

                } while (queueChoice != 0);

                break;
            }


            // REPORTS

            case 4: {

                int reportChoice;

                do {

                    cout << "\n========== REPORTS ==========\n";
                    cout << "1. Daily Report\n";
                    cout << "2. Weekly Report\n";
                    cout << "3. Monthly Report\n";
                    cout << "0. Back to Admin Menu\n";

                    cout << "Enter choice: ";

                    if (!(cin >> reportChoice)) {

                        cout << "Invalid input!\n";

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        continue;
                    }

                    switch (reportChoice) {

                        case 1:
                            reportSystem.generateDailyReport();
                            break;

                        case 2:
                            reportSystem.generateWeeklyReport();
                            break;

                        case 3:
                            reportSystem.generateMonthlyReport();
                            break;

                        case 0:
                            cout << "Returning to Admin Menu...\n";
                            break;

                        default:
                            cout << "Invalid choice!\n";
                    }

                } while (reportChoice != 0);

                break;
            }


            case 5: {
                int appointmentChoice;
                do {
                    cout << "\n========== APPOINTMENT MANAGEMENT ==========\n";
                    cout << "1. View All Appointments\n";
                    cout << "2. Search Appointment\n";
                    cout << "3. Update Appointment Status\n";
                    cout << "0. Back to Admin Dashboard\n";
                    cout << "Enter choice: ";
                    if (!(cin >> appointmentChoice)) {
                        cout << "Invalid input!\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    switch (appointmentChoice) {
                        case 1: appointmentSystem.viewAllAppointments(); break;
                        case 2: appointmentSystem.searchAppointment(); break;
                        case 3: appointmentSystem.updateAppointmentStatus(); break;
                        case 0: cout << "Returning to Admin Dashboard...\\n"; break;
                        default: cout << "Invalid choice!\\n";
                    }
                } while (appointmentChoice != 0);
                break;
            }

            case 0:
                cout << "\\nAdmin logged out successfully!\\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// PATIENT DASHBOARD

void patientDashboard(
    int patientID,
    PatientManagement &patientSystem,
    DoctorManagement &doctorSystem,
    AppointmentManagement &appointmentSystem,
    QueueManagement &queueSystem
) {

    int choice;

    do {

        cout << "\n========== PATIENT DASHBOARD ==========\n";
        cout << "1. View My Profile\n";
        cout << "2. View Doctor Information\n";
        cout << "3. Book Appointment\n";
        cout << "4. View My Appointments\n";
        cout << "5. Check Queue Status\n";
        cout << "0. Logout\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice) {

            // VIEW PERSONAL PROFILE

            case 1:
                patientSystem.viewPatientProfile(patientID);
                break;


            // VIEW AVAILABLE DOCTORS

            case 2:
                doctorSystem.viewAvailableDoctors();
                break;


            // BOOK APPOINTMENT

            case 3:
                appointmentSystem.bookAppointment(patientID);
                break;


            // VIEW APPOINTMENT HISTORY

            case 4:
                cout << "Appointment history coming soon.\n";
                break;


            // CHECK QUEUE STATUS

            case 5:
                queueSystem.viewPatientQueue(patientID);
                break;

            case 6:
                appointmentSystem.rescheduleAppointment(patientID);
                break;

            case 7:
                appointmentSystem.cancelAppointment(patientID);
                break;


            case 0:
                cout << "Logging out...\n";
                break;


            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);
}


// MAIN PROGRAM

int main() {

    PatientManagement patientSystem;
    DoctorManagement doctorSystem;
    QueueManagement queueSystem;

    AppointmentManagement appointmentSystem(
        doctorSystem,
        queueSystem
    );

    ReportManagement reportSystem(
        doctorSystem,
        appointmentSystem,
        queueSystem
    );

    Auth auth(patientSystem);

    int choice;

    do {

        cout << "\n================================\n";
        cout << "          HOSPITAL SYSTEM\n";
        cout << "================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Patient Registration\n";
        cout << "3. Patient Login\n";
        cout << "0. Exit\n";
        cout << "================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice) {

            // ADMIN LOGIN

            case 1:

                if (auth.adminLogin()) {

                    adminMenu(
                        patientSystem,
                        doctorSystem,
                        queueSystem,
                        reportSystem,
                        appointmentSystem
                    );
                }

                break;


            // PATIENT REGISTRATION

            case 2:
                auth.patientRegistration();
                break;


            // PATIENT LOGIN

            case 3: {

                int patientID = auth.patientLogin();

                if (patientID != -1) {

                    patientDashboard(
                        patientID,
                        patientSystem,
                        doctorSystem,
                        appointmentSystem,
                        queueSystem
                    );
                }

                break;
            }


            case 0:
                cout << "\nThank you for using Hospital System!\n";
                break;


            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
