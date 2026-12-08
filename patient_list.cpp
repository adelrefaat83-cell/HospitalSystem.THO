
#include "patient_list.h"
#include <iostream>

using namespace std;

// Constructor
PatientList::PatientList() {
    head = nullptr;
}

// Destructor
PatientList::~PatientList() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
}

// Add Patient
bool PatientList::addPatient(const Patient& patient) {
    if (patient.id <= 0) {
        return false;
    }

    if (findPatient(patient.id) != nullptr) {
        return false;
    }

    Node* newNode = new Node(patient);
    newNode->next = head;
    head = newNode;

    return true;
}

// Search Patient
Patient* PatientList::findPatient(int id) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == id) {
            return &(current->data);
        }

        current = current->next;
    }

    return nullptr;
}

// Update Patient
bool PatientList::updatePatient(int id, const Patient& updatedData) {
    Patient* patient = findPatient(id);

    if (patient == nullptr) {
        return false;
    }

    if (updatedData.id != id || updatedData.id <= 0) {
        return false;
    }

    patient->name = updatedData.name;
    patient->age = updatedData.age;
    patient->phone = updatedData.phone;

    return true;
}

// Delete Patient
bool PatientList::deletePatient(int id) {
    if (head == nullptr) {
        return false;
    }

    // Case 1: Delete first node
    if (head->data.id == id) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    // Case 2: Delete a node in the middle or end
    Node* current = head;

    while (current->next != nullptr) {
        if (current->next->data.id == id) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
            return true;
        }

        current = current->next;
    }

    return false;
}

// Display All Patients
void PatientList::displayPatients() const {
    if (head == nullptr) {
        cout << "No patients found.\n";
        return;
    }

    Node* current = head;

    while (current != nullptr) {
        cout << "ID: " << current->data.id << endl;
        cout << "Name: " << current->data.name << endl;
        cout << "Age: " << current->data.age << endl;
        cout << "Phone: " << current->data.phone << endl;
        cout << "--------------------\n";

        current = current->next;
    }
}
