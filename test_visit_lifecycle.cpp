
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

    // Add patients
    patientList.addPatient(
        {1001, "Ahmed", 22, "01011111111"}
    );

    patientList.addPatient(
        {1002, "Mona", 21, "01022222222"}
    );

    patientIndex.insert(patientList.findPatient(1001));
    patientIndex.insert(patientList.findPatient(1002));

    cout << "=== Register Visits ===\n";

    visits.registerVisit(1001, 1, patientIndex, clinics);
    visits.registerVisit(1002, 1, patientIndex, clinics);

    cout << "\n=== Cancel Visit 5001 ===\n";

    cout << "Cancel Result: "
         << visits.cancelVisit(5001) << endl;

    cout << "\n=== Call Next Patient ===\n";

    int visitId;

    if (visits.callNextPatient(1, clinics, visitId))
        cout << "Called Visit ID: " << visitId << endl;
    else
        cout << "No waiting visits.\n";

    cout << "\n=== Complete Visit 5002 ===\n";

    cout << "Complete Result: "
         << visits.completeVisit(5002) << endl;

    cout << "\n=== Try Completing Again ===\n";

    cout << visits.completeVisit(5002) << endl;

    cout << "\n=== Try Cancelling Completed Visit ===\n";

    cout << visits.cancelVisit(5002) << endl;

    cout << "\n=== Final Visit Records ===\n";

    visits.displayVisits();

    cout << "\n=== Queue After Processing ===\n";

    clinics.displayAllQueues();

    cout << "\n=== Call From Empty Queue ===\n";

    cout << visits.callNextPatient(1, clinics, visitId) << endl;

    return 0;
}
