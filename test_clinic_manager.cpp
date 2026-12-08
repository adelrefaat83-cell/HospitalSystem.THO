
#include <iostream>
#include "clinic_manager.h"

using namespace std;

int main() {
    DoctorList doctors;
    ClinicManager clinics;

    // Add doctors
    doctors.addDoctor({101, "Dr. Ali", 1});
    doctors.addDoctor({102, "Dr. Sara", 2});
    doctors.addDoctor({103, "Dr. Omar", 1});

    cout << "=== Assign Correct Doctors ===\n";

    cout << "General Medicine: "
         << clinics.assignDoctor(1, 101, doctors) << endl;

    cout << "Dentistry: "
         << clinics.assignDoctor(2, 102, doctors) << endl;

    cout << "\n=== Wrong Clinic Assignment ===\n";

    cout << "Assign Doctor 102 to Clinic 1: "
         << clinics.assignDoctor(1, 102, doctors) << endl;

    cout << "\n=== Non-existing Doctor ===\n";

    cout << "Assign Doctor 999: "
         << clinics.assignDoctor(1, 999, doctors) << endl;

    cout << "\n=== Invalid Clinic ===\n";

    cout << "Assign to Clinic 3: "
         << clinics.assignDoctor(3, 103, doctors) << endl;

    cout << "\n=== Display Clinics ===\n";
    clinics.displayClinics();

    cout << "\n=== Add Visits ===\n";

    cout << clinics.enqueueVisit(1, 5001) << endl;
    cout << clinics.enqueueVisit(1, 5002) << endl;
    cout << clinics.enqueueVisit(2, 6001) << endl;

    cout << "\n=== Invalid Clinic Visit ===\n";
    cout << clinics.enqueueVisit(3, 7001) << endl;

    cout << "\n=== All Queues ===\n";
    clinics.displayAllQueues();

    cout << "\n=== Call Next Visit ===\n";

    int visitId;

    if (clinics.callNextVisit(1, visitId))
        cout << "Called Visit: " << visitId << endl;
    else
        cout << "No waiting visits.\n";

    cout << "\n=== Queues After Calling ===\n";
    clinics.displayAllQueues();

    return 0;
}
