
#include "clinic.h"
#include <iostream>

using namespace std;

Clinic::Clinic(int id, const string& clinicName) {
    clinicId = id;
    name = clinicName;
    doctorId = 0;
}

int Clinic::getId() const {
    return clinicId;
}

string Clinic::getName() const {
    return name;
}

int Clinic::getDoctorId() const {
    return doctorId;
}

bool Clinic::assignDoctor(int id) {
    if (id <= 0)
        return false;

    doctorId = id;
    return true;
}

bool Clinic::unassignDoctor(int id) {
    if (doctorId != id)
        return false;

    doctorId = 0;
    return true;
}

bool Clinic::enqueueVisit(int visitId) {
    return waitingQueue.enqueue(visitId);
}

bool Clinic::callNextVisit(int& visitId) {
    return waitingQueue.dequeue(visitId);
}

bool Clinic::peekNextVisit(int& visitId) const {
    return waitingQueue.peek(visitId);
}

bool Clinic::isQueueEmpty() const {
    return waitingQueue.isEmpty();
}

void Clinic::displayInfo() const {
    cout << "Clinic ID: " << clinicId << endl;
    cout << "Clinic Name: " << name << endl;

    if (doctorId == 0)
        cout << "Assigned Doctor: Not assigned\n";
    else
        cout << "Assigned Doctor ID: " << doctorId << endl;

    cout << "--------------------\n";
}

void Clinic::displayQueue() const {
    cout << name << " Queue:\n";
    waitingQueue.display();
}
