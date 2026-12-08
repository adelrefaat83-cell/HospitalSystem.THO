
#include <iostream>

#include "patient_list.h"
#include "hash_table.h"
#include "clinic_manager.h"
#include "visit_manager.h"

using namespace std;

int main() {
    PatientList patientList;
    HashTable patientIndex;
    ClinicManager clinics;
    VisitManager visits;

    // Add patients to PatientList and HashTable
    Patient p1{1001, "Ahmed", 22, "01011111111"};
    Patient p2{1002, "Mona", 21, "01022222222"};

    patientList.addPatient(p1);
    patientList.addPatient(p2);

    patientIndex.insert(patientList.findPatient(1001));
    patientIndex.insert(patientList.findPatient(1002));

    cout << "=== Register Valid Visits ===\n";

    visits.registerVisit(1001, 1, patientIndex, clinics);
    visits.registerVisit(1002, 2, patientIndex, clinics);

    cout << "\n=== Register Invalid Patient ===\n";

    visits.registerVisit(9999, 1, patientIndex, clinics);

    cout << "\n=== Register Invalid Clinic ===\n";

    visits.registerVisit(1001, 3, patientIndex, clinics);

    cout << "\n=== Display All Visits ===\n";
    visits.displayVisits();

    cout << "\n=== Search Visit 5001 ===\n";

    Visit* found = visits.findVisit(5001);

    if (found != nullptr) {
        cout << "Found Visit: " << found->id << endl;
        cout << "Patient ID: " << found->patientId << endl;
    } else {
        cout << "Visit not found.\n";
    }

    cout << "\n=== Search Non-existing Visit ===\n";

    cout << (visits.findVisit(9999) != nullptr) << endl;

    cout << "\n=== Clinic Queues ===\n";
    clinics.displayAllQueues();

    return 0;
}
