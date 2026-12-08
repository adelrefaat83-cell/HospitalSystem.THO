#include "patient_list.h"
#include "hash_table.h"
#include "doctor_list.h"
#include "clinic_manager.h"
#include "visit_manager.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

bool readInt(const string& prompt, int& value) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            return false;

        try {
            size_t used = 0;
            long long parsed = stoll(line, &used);
            if (used == line.size() &&
                parsed >= numeric_limits<int>::min() &&
                parsed <= numeric_limits<int>::max()) {
                value = static_cast<int>(parsed);
                return true;
            }
        } catch (...) {
        }
        cout << "Please enter a valid whole number.\n";
    }
}

bool readPhone(const string& prompt, string& value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value))
            return false;

        bool digitsOnly = !value.empty();
        for (char digit : value) {
            if (digit < '0' || digit > '9') {
                digitsOnly = false;
                break;
            }
        }
        if (digitsOnly && value.size() >= 10 && value.size() <= 15)
            return true;

        cout << "Please enter 10 to 15 digits only. Try again.\n";
    }
}
bool readText(const string& prompt, string& value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value))
            return false;
        if (!value.empty())
            return true;
        cout << "Value cannot be empty.\n";
    }
}

bool hasActiveVisit(VisitManager& visits, int patientId);

void patientMenu(PatientList& patientList, HashTable& patientIndex,
                 VisitManager& visits) {
    while (true) {
        cout << "\n--- Patients ---\n"
             << "1. Add patient\n2. Search patient\n3. Update patient\n"
             << "4. Delete patient\n5. Display all patients\n0. Back\n";
        int choice;
        if (!readInt("Choice: ", choice)) return;
        if (choice == 0) return;

        int id;
        if (choice == 1) {
            Patient patient{};
            if (!readInt("Patient ID: ", patient.id) ||
                !readText("Name: ", patient.name) ||
                !readInt("Age: ", patient.age) ||
                !readPhone("Phone: ", patient.phone)) return;
            if (patient.id <= 0 || patient.age < 0) {
                cout << "ID must be positive and age cannot be negative.\n";
                continue;
            }
            if (!patientList.addPatient(patient)) {
                cout << "Patient could not be added (duplicate or invalid ID).\n";
                continue;
            }
            Patient* ownedRecord = patientList.findPatient(patient.id);
            if (!patientIndex.insert(ownedRecord)) {
                patientList.deletePatient(patient.id);
                cout << "Patient index rejected the record; patient was not added.\n";
            } else {
                cout << "Patient added.\n";
            }
        } else if (choice == 2) {
            if (!readInt("Patient ID: ", id)) return;
            Patient* patient = patientIndex.search(id);
            if (!patient) cout << "Patient not found.\n";
            else cout << "ID: " << patient->id << "\nName: " << patient->name
                      << "\nAge: " << patient->age << "\nPhone: " << patient->phone << "\n";
        } else if (choice == 3) {
            if (!readInt("Patient ID to update: ", id)) return;
            Patient updated{};
            updated.id = id;
            if (!readText("New name: ", updated.name) ||
                !readInt("New age: ", updated.age) ||
                !readPhone("New phone: ", updated.phone)) return;
            if (updated.age < 0) cout << "Age cannot be negative.\n";
            else cout << (patientList.updatePatient(id, updated) ? "Patient updated.\n" : "Patient not found.\n");
        } else if (choice == 4) {
            if (!readInt("Patient ID to delete: ", id)) return;
            if (hasActiveVisit(visits, id)) {
                cout << "Cannot delete patient: an active Waiting or Called visit exists.\n";
            } else if (!patientIndex.search(id)) {
                cout << "Patient not found.\n";
            } else if (patientIndex.remove(id)) {
                if (patientList.deletePatient(id)) cout << "Patient deleted.\n";
                else cout << "Index entry removed, but patient record was not found.\n";
            } else {
                cout << "Could not remove patient index entry; record was retained.\n";
            }
        } else if (choice == 5) {
            patientList.displayPatients();
        } else cout << "Unknown menu choice.\n";
    }
}

void doctorMenu(DoctorList& doctors, ClinicManager& clinics) {
    while (true) {
        cout << "\n--- Doctors ---\n1. Add doctor\n2. Search doctor\n"
             << "3. Update doctor\n4. Delete doctor\n5. Display doctors\n"
             << "6. Assign doctor to clinic\n0. Back\n";
        int choice;
        if (!readInt("Choice: ", choice)) return;
        if (choice == 0) return;
        int doctorId;
        if (choice == 1) {
            Doctor doctor{};
            if (!readInt("Doctor ID: ", doctor.id) ||
                !readText("Name: ", doctor.name) ||
                !readInt("Clinic ID (1=General Medicine, 2=Dentistry): ", doctor.clinicId)) return;
            if (!clinics.clinicExists(doctor.clinicId)) {
                cout << "Invalid clinic. Use clinic ID 1 or 2.\n";
            } else if (doctors.addDoctor(doctor)) cout << "Doctor added.\n";
            else cout << "Doctor could not be added (duplicate or invalid ID).\n";
        } else if (choice == 2) {
            if (!readInt("Doctor ID: ", doctorId)) return;
            Doctor* doctor = doctors.findDoctor(doctorId);
            if (!doctor) cout << "Doctor not found.\n";
            else cout << "Doctor ID: " << doctor->id << "\nName: " << doctor->name
                      << "\nClinic ID: " << doctor->clinicId << "\n";
        } else if (choice == 3) {
            if (!readInt("Doctor ID to update: ", doctorId)) return;
            Doctor* current = doctors.findDoctor(doctorId);
            if (!current) {
                cout << "Doctor not found.\n";
                continue;
            }
            Doctor updated = *current;
            if (!readText("New name: ", updated.name) ||
                !readInt("New clinic ID (1=General Medicine, 2=Dentistry): ", updated.clinicId)) return;
            if (!clinics.clinicExists(updated.clinicId)) {
                cout << "Invalid clinic. Use clinic ID 1 or 2.\n";
            } else if (updated.clinicId != current->clinicId &&
                       !clinics.moveDoctorAssignment(doctorId, updated.clinicId)) {
                cout << "Doctor update rejected: target clinic already has another assigned doctor.\n";
            } else if (doctors.updateDoctor(doctorId, updated)) cout << "Doctor updated.\n";
            else cout << "Doctor update failed.\n";
        } else if (choice == 4) {
            if (!readInt("Doctor ID to delete: ", doctorId)) return;
            if (doctors.deleteDoctor(doctorId)) {
                clinics.removeDoctorAssignment(doctorId);
                cout << "Doctor deleted.\n";
            } else cout << "Doctor not found.\n";
        } else if (choice == 5) doctors.displayDoctors();
        else if (choice == 6) {
            int clinicId;
            if (!readInt("Clinic ID: ", clinicId) || !readInt("Doctor ID: ", doctorId)) return;
            cout << (clinics.assignDoctor(clinicId, doctorId, doctors)
                     ? "Doctor assigned.\n"
                     : "Assignment rejected. Check that the clinic and doctor exist and match.\n");
        } else cout << "Unknown menu choice.\n";
    }
}

void visitMenu(VisitManager& visits, HashTable& patientIndex, ClinicManager& clinics) {
    while (true) {
        cout << "\n--- Visits ---\n1. Register visit\n2. Search visit\n"
             << "3. Display all visits\n4. Call next patient\n5. Complete visit\n"
             << "6. Cancel waiting visit\n0. Back\n";
        int choice;
        if (!readInt("Choice: ", choice)) return;
        if (choice == 0) return;
        int patientId, clinicId, visitId;
        if (choice == 1) {
            if (!readInt("Patient ID: ", patientId) || !readInt("Clinic ID (1 or 2): ", clinicId)) return;
            visits.registerVisit(patientId, clinicId, patientIndex, clinics);
        } else if (choice == 2) {
            if (!readInt("Visit ID: ", visitId)) return;
            Visit* visit = visits.findVisit(visitId);
            if (!visit) cout << "Visit not found.\n";
            else cout << "Visit " << visit->id << " | Patient " << visit->patientId
                      << " | Clinic " << visit->clinicId << " | Status "
                      << (visit->status == VisitStatus::Waiting ? "Waiting" :
                          visit->status == VisitStatus::Called ? "Called" :
                          visit->status == VisitStatus::Completed ? "Completed" : "Cancelled")
                      << "\n";
        } else if (choice == 3) visits.displayVisits();
        else if (choice == 4) {
            if (!readInt("Clinic ID (1 or 2): ", clinicId)) return;
            if (visits.callNextPatient(clinicId, clinics, visitId))
                cout << "Called visit " << visitId << ".\n";
            else cout << "No waiting visit available, or clinic ID is invalid.\n";
        } else if (choice == 5 || choice == 6) {
            if (!readInt("Visit ID: ", visitId)) return;
            bool ok = choice == 5 ? visits.completeVisit(visitId) : visits.cancelVisit(visitId);
            cout << (ok ? (choice == 5 ? "Visit completed.\n" : "Visit cancelled.\n")
                        : "Action rejected. Check the visit ID and its current status.\n");
        } else cout << "Unknown menu choice.\n";
    }
}

bool hasActiveVisit(VisitManager& visits, int patientId) {
    // The menu uses a non-owning const view by checking each existing visit
    // through VisitManager's public query API below.
    return visits.hasActiveVisitForPatient(patientId);
}

int main() {
    PatientList patients;
    HashTable patientIndex;
    DoctorList doctors;
    ClinicManager clinics;
    VisitManager visits;

    while (true) {
        cout << "\n=== Hospital Reception & Queue Management ===\n"
             << "1. Patients\n2. Doctors and clinic assignment\n"
             << "3. Clinics and queues\n4. Visits\n0. Exit\n";
        int choice;
        if (!readInt("Choice: ", choice)) break;
        if (choice == 0) break;
        if (choice == 1) patientMenu(patients, patientIndex, visits);
        else if (choice == 2) doctorMenu(doctors, clinics);
        else if (choice == 3) {
            cout << "\n--- Clinics ---\n";
            clinics.displayClinics();
            clinics.displayAllQueues();
        } else if (choice == 4) visitMenu(visits, patientIndex, clinics);
        else cout << "Unknown menu choice.\n";
    }

    cout << "Goodbye.\n";
    return 0;
}



