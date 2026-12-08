
#include <iostream>
#include "doctor_list.h"

using namespace std;

int main() {
    DoctorList doctors;

    cout << "=== Add Doctors ===\n";
    cout << doctors.addDoctor({101, "Dr. Ali", 1}) << endl;
    cout << doctors.addDoctor({102, "Dr. Sara", 2}) << endl;
    cout << doctors.addDoctor({103, "Dr. Omar", 1}) << endl;

    cout << "\n=== Display All Doctors ===\n";
    doctors.displayDoctors();

    cout << "\n=== Search Doctor 102 ===\n";
    Doctor* found = doctors.findDoctor(102);

    if (found != nullptr)
        cout << "Found: " << found->name << endl;
    else
        cout << "Doctor not found.\n";

    cout << "\n=== Duplicate Test ===\n";
    cout << doctors.addDoctor({102, "Another Doctor", 1}) << endl;

    cout << "\n=== Invalid ID Test ===\n";
    cout << doctors.addDoctor({-1, "Invalid Doctor", 1}) << endl;

    cout << "\n=== Update Doctor 102 ===\n";
    cout << doctors.updateDoctor(
        102, {102, "Dr. Sara Ahmed", 2}
    ) << endl;

    cout << "\n=== Search After Update ===\n";
    found = doctors.findDoctor(102);

    if (found != nullptr)
        cout << "Updated Name: " << found->name << endl;

    cout << "\n=== Delete Doctor 101 ===\n";
    cout << doctors.deleteDoctor(101) << endl;

    cout << "\n=== Final Doctors ===\n";
    doctors.displayDoctors();

    cout << "\n=== Delete Non-existing Doctor ===\n";
    cout << doctors.deleteDoctor(999) << endl;

    return 0;
}
