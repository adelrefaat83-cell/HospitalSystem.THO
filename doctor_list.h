
#ifndef DOCTOR_LIST_H
#define DOCTOR_LIST_H

#include "models.h"

class DoctorList {
private:
    struct Node {
        Doctor data;
        Node* next;

        Node(const Doctor& doctor)
            : data(doctor), next(nullptr) {}
    };

    Node* head;

public:
    DoctorList();
    ~DoctorList();

    DoctorList(const DoctorList&) = delete;
    DoctorList& operator=(const DoctorList&) = delete;

    bool addDoctor(const Doctor& doctor);
    Doctor* findDoctor(int id);
    bool updateDoctor(int id, const Doctor& updatedData);
    bool deleteDoctor(int id);

    void displayDoctors() const;
};

#endif
