
# Hospital Queue and Appointment Management System

A C++ console-based application designed to manage hospital operations, including patient registration, doctor information, appointment scheduling, queue management, and administrative reporting.

---

## 1. Project Overview

The Hospital Queue and Appointment Management System is developed to simplify and organize basic hospital administrative activities.

The system provides two main user roles: Administrators and Patients.

Administrators can manage patient records, doctor information, appointment records, and patient queues. They can also generate daily, weekly, and monthly reports to monitor hospital activities.

Patients can register for an account, log in, view available doctors, book appointments, and check their queue status.

The application uses a modular programming structure with CSV files for data storage.

---

## 2. Features

### 2.1 Authentication
- Administrator login.
- Patient registration.
- Patient login.
- Separate administrator and patient dashboards.

### 2.2 Patient Management
- Register new patients.
- View all registered patients.
- Search for patients.
- Update patient information.
- Delete patient records.

### 2.3 Doctor Management
- Register new doctors.
- View all registered doctors.
- Search for doctors.
- Update doctor information.
- Delete doctor records.
- Set doctor working schedules.
- View doctor schedules.

### 2.4 Appointment Management
- Book appointments with available doctors.
- View appointment information.
- Manage appointment statuses.
- Reschedule and cancel appointments (where implemented).
- Check appointment records.

### 2.5 Queue Management
- Automatically generate queue numbers for appointments.
- Generate walk-in queues.
- View individual patient queue information.
- View current queues by doctor and date.
- Call the next patient.
- Update queue statuses.
- Cancel queues.

Queue statuses include:
- Waiting
- Called
- In Progress
- Completed
- Cancelled
- Skipped

Queue numbers are generated separately for each doctor and appointment date.

### 2.6 Report Management
Administrators can generate reports based on different time periods:

- Daily Reports
- Weekly Reports
- Monthly Reports

Reports include:
- Total appointments.
- Appointment status summaries.
- Total queues.
- Queue status summaries.
- Appointment and walk-in queue statistics.
- Doctor activity summaries.
- Individual appointment records.
- Individual queue records.

Generated reports are automatically exported into CSV files, which can be opened using spreadsheet applications such as Microsoft Excel.

---

## 3. Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Main programming language |
| GCC / g++ | C++ compiler |
| C++11 | Language standard |
| Visual Studio Code | Development environment |
| CSV | Data storage and report export |

---

## 4. Project Structure

The project uses a modular folder structure to separate different system functionalities.

```text
HospitalSystem/
│
├── main.cpp
│
├── Authentication/
│   ├── Auth.h
│   └── Auth.cpp
│
├── Patient/
│   ├── Patient.h
│   ├── Patient.cpp
│   ├── PatientManagement.h
│   └── PatientManagement.cpp
│
├── Doctor/
│   ├── Doctor.h
│   ├── Doctor.cpp
│   ├── DoctorManagement.h
│   └── DoctorManagement.cpp
│
├── Appointment/
│   ├── Appointment.h
│   ├── Appointment.cpp
│   ├── AppointmentManagement.h
│   └── AppointmentManagement.cpp
│
├── Queue/
│   ├── Queue.h
│   ├── Queue.cpp
│   ├── QueueManagement.h
│   └── QueueManagement.cpp
│
├── Report/
│   ├── ReportManagement.h
│   └── ReportManagement.cpp
│
├── database/
│   ├── patients.csv
│   ├── doctors.csv
│   ├── appointments.csv
│   └── queues.csv
│
└── README.md
```

### Folder Descriptions

| Folder / File | Description |
|---|---|
| `main.cpp` | Main entry point of the application and dashboard navigation. |
| `Authentication/` | Handles administrator and patient authentication. |
| `Patient/` | Contains patient information and patient management functions. |
| `Doctor/` | Contains doctor information and doctor schedule management. |
| `Appointment/` | Handles appointment booking and management. |
| `Queue/` | Handles queue generation and queue status management. |
| `Report/` | Generates daily, weekly, and monthly reports and exports them to CSV. |
| `database/` | Stores system records in CSV format. |

---

## 5. Requirements

Before running the application, make sure the following tools are installed:

- Visual Studio Code or another C++ development environment.
- GCC / g++ compiler.
- C++11 or later compiler support.

---

## 6. Installation and Setup

### Step 1: Download or Clone the Repository

Clone the repository using Git:

```bash
git clone <repository-url>
```

Alternatively, download the project as a ZIP file and extract it.

### Step 2: Open the Project

Open the extracted `HospitalSystem` folder in Visual Studio Code.

Make sure the terminal is located in the main project directory, where `main.cpp` is located.

### Step 3: Compile the Program

Run the following command in the terminal:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp Authentication/Auth.cpp Patient/Patient.cpp Patient/PatientManagement.cpp Doctor/Doctor.cpp Doctor/DoctorManagement.cpp Appointment/Appointment.cpp Appointment/AppointmentManagement.cpp Queue/Queue.cpp Queue/QueueManagement.cpp Report/ReportManagement.cpp -o HospitalSystem.exe
```

If compilation is successful, the executable file `HospitalSystem.exe` will be created.

---

## 7. How to Run

After successfully compiling the program, execute the following command:

```powershell
.\HospitalSystem.exe
```

The main menu will provide the following options:

1. Admin Login
2. Patient Registration
3. Patient Login
4. Exit

Select the appropriate option to access the system.

---

## 8. Default Administrator Credentials

The system provides predefined administrator credentials for accessing the administrative dashboard.

| Account | Username | Password |
|---|---|---|
| Administrator | admin | admin123 |

Patients must register before logging into the system.

**Note:** These are development credentials. They should be changed and securely stored before any real-world deployment.

---

## 9. Database Management

The system uses CSV (Comma-Separated Values) files to store information.

The database files are located inside the `database/` folder.

| File | Description |
|---|---|
| `patients.csv` | Stores patient information. |
| `doctors.csv` | Stores doctor information and schedules. |
| `appointments.csv` | Stores appointment records. |
| `queues.csv` | Stores queue records and statuses. |

The application reads and updates these files during system operations.

**Important:** Keep the `database/` folder in the project directory when running the application. Do not delete the CSV files if you want to preserve existing records.

---

## 10. Report Generation and CSV Export

The Report Management module allows administrators to generate reports for different time periods.

### Available Report Types

| Report Type | Description |
|---|---|
| Daily Report | Displays records for a selected date. |
| Weekly Report | Displays records within a selected week. |
| Monthly Report | Displays records within a selected month. |

### CSV Export

After generating a report, the system automatically creates a CSV file containing the report information.

Examples of generated filenames:

```text
daily_report_2026-12-07.csv
weekly_report_2026-12-07_to_2026-12-13.csv
monthly_report_2026-12.csv
```

The exported CSV files are saved in the directory from which the application is executed.

They can be opened and viewed using Microsoft Excel or other spreadsheet applications.

---

## 11. Authors and Contributors

This project was developed as part of a group programming project.

| Name |
|---|---|
| [Handy] | 
| [Denis] | 
| [Nael]  | 


---

## 12. License

This project was developed for educational purposes as part of a programming course.
