
#ifndef VISIT_MANAGER_H
#define VISIT_MANAGER_H

#include "models.h"
#include "hash_table.h"
#include "clinic_manager.h"

class VisitManager {
private:
    struct Node {
        Visit data;
        Node* next;

        Node(const Visit& visit)
            : data(visit), next(nullptr) {}
    };

    Node* head;
    int nextVisitId;

public:
    VisitManager();
    ~VisitManager();

    VisitManager(const VisitManager&) = delete;
    VisitManager& operator=(const VisitManager&) = delete;

    bool registerVisit(
        int patientId,
        int clinicId,
        HashTable& patients,
        ClinicManager& clinics
    );

    Visit* findVisit(int visitId);
bool callNextPatient(
    int clinicId,
    ClinicManager& clinics,
    int& visitId
);

bool completeVisit(int visitId);
bool cancelVisit(int visitId);
    bool hasActiveVisitForPatient(int patientId) const;
    void displayVisits() const;
};

#endif

