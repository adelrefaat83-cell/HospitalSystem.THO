
#include "doctor_list.h"
#include <iostream>

using namespace std;

DoctorList::DoctorList() {
    head = nullptr;
}

DoctorList::~DoctorList() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
}

bool DoctorList::addDoctor(const Doctor& doctor) {
    if (doctor.id <= 0 || doctor.clinicId <= 0)
        return false;

    if (findDoctor(doctor.id) != nullptr)
        return false;

    Node* newNode = new Node(doctor);
    newNode->next = head;
    head = newNode;

    return true;
}

Doctor* DoctorList::findDoctor(int id) {
    if (id <= 0)
        return nullptr;

    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == id)
            return &(current->data);

        current = current->next;
    }

    return nullptr;
}

bool DoctorList::updateDoctor(int id, const Doctor& updatedData) {
    Doctor* doctor = findDoctor(id);

    if (doctor == nullptr)
        return false;

    if (updatedData.id != id || updatedData.clinicId <= 0)
        return false;

    doctor->name = updatedData.name;
    doctor->clinicId = updatedData.clinicId;

    return true;
}

bool DoctorList::deleteDoctor(int id) {
    if (head == nullptr || id <= 0)
        return false;

    if (head->data.id == id) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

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

void DoctorList::displayDoctors() const {
    if (head == nullptr) {
        cout << "No doctors found.\n";
        return;
    }

    Node* current = head;

    while (current != nullptr) {
        cout << "Doctor ID: " << current->data.id << endl;
        cout << "Name: " << current->data.name << endl;
        cout << "Clinic ID: " << current->data.clinicId << endl;
        cout << "--------------------\n";

        current = current->next;
    }
}
