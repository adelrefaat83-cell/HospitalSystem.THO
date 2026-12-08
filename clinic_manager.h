
#ifndef CLINIC_MANAGER_H
#define CLINIC_MANAGER_H

#include "clinic.h"
#include "doctor_list.h"

class ClinicManager {
private:
    Clinic generalMedicine;
    Clinic dentistry;

    Clinic* getClinic(int clinicId);

public:
    ClinicManager();
bool clinicExists(int clinicId) const;
    bool assignDoctor(int clinicId, int doctorId,
                      DoctorList& doctors);
    bool moveDoctorAssignment(int doctorId, int newClinicId);
    void removeDoctorAssignment(int doctorId);

    bool enqueueVisit(int clinicId, int visitId);
    bool callNextVisit(int clinicId, int& visitId);

    void displayClinics() const;
    void displayAllQueues() const;
};

#endif
