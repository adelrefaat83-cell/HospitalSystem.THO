
#include <iostream>
#include "patient_list.h"
#include "hash_table.h"

using namespace std;

int main() {
    PatientList patients;
    HashTable hashTable;

    // Add patients to PatientList
    patients.addPatient({1001, "Ahmed", 20, "01011111111"});
    patients.addPatient({1102, "Mona", 21, "01022222222"});
    patients.addPatient({1203, "Omar", 22, "01033333333"});
    patients.addPatient({1002, "Ali", 23, "01044444444"});

    // Insert patient pointers into Hash Table
    hashTable.insert(patients.findPatient(1001));
    hashTable.insert(patients.findPatient(1102));
    hashTable.insert(patients.findPatient(1203));
    hashTable.insert(patients.findPatient(1002));

    cout << "=== Hash Table ===\n";
    hashTable.display();

    // Search
    cout << "\n=== Search Patient 1102 ===\n";

    Patient* found = hashTable.search(1102);

    if (found != nullptr) {
        cout << "Found: " << found->name << endl;
    } else {
        cout << "Patient not found.\n";
    }

    // Duplicate test
    cout << "\n=== Duplicate Test ===\n";

    Patient duplicate{1001, "Test", 25, "01055555555"};

    cout << "Duplicate insertion: "
         << hashTable.insert(&duplicate) << endl;

    // Remove
    cout << "\n=== Remove Patient 1102 ===\n";

    bool removed = hashTable.remove(1102);

    cout << (removed ? "Removed successfully.\n"
                     : "Removal failed.\n");

    // Remove from PatientList after removing from HashTable
    patients.deletePatient(1102);

    cout << "\n=== Hash Table After Removal ===\n";
    hashTable.display();

    return 0;
}
