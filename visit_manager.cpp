
#include "visit_manager.h"
#include <iostream>

using namespace std;

VisitManager::VisitManager() {
    head = nullptr;
    nextVisitId = 5001;
}

VisitManager::~VisitManager() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
}

bool VisitManager::registerVisit(
    int patientId,
    int clinicId,
    HashTable& patients,
    ClinicManager& clinics
) {
    // Check patient
    if (patients.search(patientId) == nullptr) {
        cout << "Error: Patient does not exist.\n";
        return false;
    }

    // Check clinic
    if (!clinics.clinicExists(clinicId)) {
        cout << "Error: Clinic does not exist.\n";
        return false;
    }

    // Create visit
    Visit newVisit{
        nextVisitId,
        patientId,
        clinicId,
        VisitStatus::Waiting
    };

    // Add visit to linked list
    Node* newNode = new Node(newVisit);
    newNode->next = head;
    head = newNode;

    // Add visit ID to clinic queue
    if (!clinics.enqueueVisit(clinicId, nextVisitId)) {
        head = newNode->next;
        delete newNode;
        return false;
    }

    cout << "Visit registered successfully.\n";
    cout << "Visit ID: " << nextVisitId << endl;

    nextVisitId++;

    return true;
}

Visit* VisitManager::findVisit(int visitId) {
    if (visitId <= 0)
        return nullptr;

    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == visitId)
            return &(current->data);

        current = current->next;
    }


    return nullptr;
}

bool VisitManager::callNextPatient(
    int clinicId,
    ClinicManager& clinics,
    int& visitId
) {
    if (!clinics.clinicExists(clinicId))
        return false;

    int currentVisitId;

    while (clinics.callNextVisit(clinicId, currentVisitId)) {

        Visit* visit = findVisit(currentVisitId);

        // Skip cancelled or invalid queue entries
        if (visit == nullptr)
            continue;

        if (visit->clinicId != clinicId)
            continue;

        if (visit->status != VisitStatus::Waiting)
            continue;

        visit->status = VisitStatus::Called;
        visitId = currentVisitId;

        return true;
    }

    return false;
}

bool VisitManager::completeVisit(int visitId) {
    Visit* visit = findVisit(visitId);

    if (visit == nullptr)
        return false;

    if (visit->status != VisitStatus::Called)
        return false;

    visit->status = VisitStatus::Completed;

    return true;
}

bool VisitManager::hasActiveVisitForPatient(int patientId) const {
    if (patientId <= 0) return false;
    Node* current = head;
    while (current != nullptr) {
        if (current->data.patientId == patientId &&
            (current->data.status == VisitStatus::Waiting || current->data.status == VisitStatus::Called)) return true;
        current = current->next;
    }
    return false;
}
bool VisitManager::cancelVisit(int visitId) {
    Visit* visit = findVisit(visitId);

    if (visit == nullptr)
        return false;

    if (visit->status != VisitStatus::Waiting)
        return false;

    visit->status = VisitStatus::Cancelled;

    return true;
}


void VisitManager::displayVisits() const {
    if (head == nullptr) {
        cout << "No visits found.\n";
        return;
    }

    Node* current = head;

    while (current != nullptr) {
        cout << "Visit ID: " << current->data.id << endl;
        cout << "Patient ID: " << current->data.patientId << endl;
        cout << "Clinic ID: " << current->data.clinicId << endl;

        cout << "Status: ";

        switch (current->data.status) {
        case VisitStatus::Waiting:
            cout << "Waiting";
            break;

        case VisitStatus::Called:
            cout << "Called";
            break;

        case VisitStatus::Completed:
            cout << "Completed";
            break;

        case VisitStatus::Cancelled:
            cout << "Cancelled";
            break;
        }

        cout << "\n--------------------\n";

        current = current->next;
    }
}

