
#include "patient_list.h"
#include <cassert>
#include <iostream>

using namespace std;

int main() {
    PatientList patients;

    cout << "=== PatientList Tests ===\n";

    // Test 1: Add patients
    assert(patients.addPatient({1001, "Ahmed", 20, "01011111111"}));
    assert(patients.addPatient({1002, "Mona", 21, "01022222222"}));
    assert(patients.addPatient({1003, "Omar", 22, "01033333333"}));
    cout << "PASS: Add patients\n";

    // Test 2: Reject duplicate and invalid IDs
    assert(!patients.addPatient({1001, "Duplicate", 25, "01044444444"}));
    assert(!patients.addPatient({0, "Invalid", 25, "01055555555"}));
    assert(!patients.addPatient({-1, "Invalid", 25, "01066666666"}));
    cout << "PASS: Reject duplicate and invalid IDs\n";

    // Test 3: Search
    assert(patients.findPatient(1002) != nullptr);
    assert(patients.findPatient(1002)->name == "Mona");
    assert(patients.findPatient(9999) == nullptr);
    cout << "PASS: Search patients\n";

    // Test 4: Update
    assert(patients.updatePatient(
        1002, {1002, "Mona Ahmed", 22, "01077777777"}
    ));
    assert(patients.findPatient(1002)->name == "Mona Ahmed");
    assert(!patients.updatePatient(
        9999, {9999, "Unknown", 20, "01088888888"}
    ));
    assert(!patients.updatePatient(
        1002, {2000, "Wrong ID", 20, "01099999999"}
    ));
    cout << "PASS: Update patients\n";

    // Test 5: Delete head, middle, and tail
    assert(patients.deletePatient(1003));
    assert(patients.findPatient(1003) == nullptr);

    assert(patients.deletePatient(1002));
    assert(patients.findPatient(1002) == nullptr);

    assert(patients.deletePatient(1001));
    assert(patients.findPatient(1001) == nullptr);

    assert(!patients.deletePatient(9999));
    cout << "PASS: Delete head, middle, tail, and missing ID\n";

    // Test 6: Empty list
    assert(patients.findPatient(1001) == nullptr);
    assert(!patients.deletePatient(1001));
    cout << "PASS: Empty list handling\n";

    cout << "\nALL PATIENT LIST TESTS PASSED\n";

    return 0;
}
