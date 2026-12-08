
#include "clinic_manager.h"
#include <iostream>

using namespace std;

ClinicManager::ClinicManager()
    : generalMedicine(1, "General Medicine"),
      dentistry(2, "Dentistry") {
}

Clinic* ClinicManager::getClinic(int clinicId) {
    if (clinicId == 1)
        return &generalMedicine;

    if (clinicId == 2)
        return &dentistry;

    return nullptr;
}

bool ClinicManager::assignDoctor(
    int clinicId, int doctorId, DoctorList& doctors) {

    Clinic* clinic = getClinic(clinicId);

    if (clinic == nullptr)
        return false;

    Doctor* doctor = doctors.findDoctor(doctorId);

    if (doctor == nullptr)
        return false;

    if (doctor->clinicId != clinicId)
        return false;

    // Do not replace another doctor already assigned to this clinic.
    int assignedDoctorId = clinic->getDoctorId();

    if (assignedDoctorId != 0 && assignedDoctorId != doctorId)
        return false;

    // Same doctor is already assigned: successful no-op.
    return clinic->assignDoctor(doctorId);
}

bool ClinicManager::moveDoctorAssignment(int doctorId, int newClinicId) {
    Clinic* target = getClinic(newClinicId);
    if (doctorId <= 0 || target == nullptr)
        return false;

    const int assignedDoctorId = target->getDoctorId();
    if (assignedDoctorId != 0 && assignedDoctorId != doctorId)
        return false;

    Clinic* source = nullptr;
    if (generalMedicine.getDoctorId() == doctorId)
        source = &generalMedicine;
    else if (dentistry.getDoctorId() == doctorId)
        source = &dentistry;

    if (source == target)
        return true;

    if (source != nullptr && !source->unassignDoctor(doctorId))
        return false;

    return target->assignDoctor(doctorId);
}

void ClinicManager::removeDoctorAssignment(int doctorId) {
    generalMedicine.unassignDoctor(doctorId);
    dentistry.unassignDoctor(doctorId);
}

bool ClinicManager::enqueueVisit(int clinicId, int visitId) {
    Clinic* clinic = getClinic(clinicId);

    if (clinic == nullptr)
        return false;

    return clinic->enqueueVisit(visitId);
}

bool ClinicManager::callNextVisit(int clinicId, int& visitId) {
    Clinic* clinic = getClinic(clinicId);

    if (clinic == nullptr)
        return false;

    return clinic->callNextVisit(visitId);
}

void ClinicManager::displayClinics() const {
    generalMedicine.displayInfo();
    dentistry.displayInfo();
}

void ClinicManager::displayAllQueues() const {
    generalMedicine.displayQueue();
    dentistry.displayQueue();
}
bool ClinicManager::clinicExists(int clinicId) const {
    return clinicId == 1 || clinicId == 2;
}
