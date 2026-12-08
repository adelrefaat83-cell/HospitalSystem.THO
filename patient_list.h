
#ifndef PATIENT_LIST_H
#define PATIENT_LIST_H

#include "models.h"

class PatientList {
private:
    struct Node {
        Patient data;
        Node* next;

        Node(const Patient& patient)
            : data(patient), next(nullptr) {}
    };

    Node* head;

public:
    PatientList();
    ~PatientList();

    // Prevent unsafe copying
    PatientList(const PatientList&) = delete;
    PatientList& operator=(const PatientList&) = delete;

    bool addPatient(const Patient& patient);
    Patient* findPatient(int id);
    bool updatePatient(int id, const Patient& updatedData);
    bool deletePatient(int id);

    void displayPatients() const;
};

#endif
