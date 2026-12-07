
#ifndef DOCTORMANAGEMENT_H
#define DOCTORMANAGEMENT_H

#include <vector>
#include <string>
#include "Doctor.h"


using namespace std;

class DoctorManagement {
private:
    vector<Doctor> doctors;
    int nextID;

    const string FILE_NAME;

    void saveDoctors();
    void loadDoctors();

public:
    DoctorManagement();

    
    void registerDoctor();
    void viewDoctors() const;
    void searchDoctor() const;
    void updateDoctor();
    void deleteDoctor();

    void setDoctorSchedule();
    void viewDoctorSchedules() const;
    void viewAvailableDoctors() const;

    int getDoctorCount() const;
    Doctor getDoctorByIndex(int index) const;
};

#endif
