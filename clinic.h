
#ifndef CLINIC_H
#define CLINIC_H

#include <string>
#include "queue.h"

class Clinic {
private:
    int clinicId;
    std::string name;
    int doctorId;
    Queue waitingQueue;

public:
    Clinic(int id, const std::string& clinicName);

    Clinic(const Clinic&) = delete;
    Clinic& operator=(const Clinic&) = delete;

    int getId() const;
    std::string getName() const;
    int getDoctorId() const;

    bool assignDoctor(int id);
    bool unassignDoctor(int id);

    bool enqueueVisit(int visitId);
    bool callNextVisit(int& visitId);
    bool peekNextVisit(int& visitId) const;

    bool isQueueEmpty() const;
    void displayInfo() const;
    void displayQueue() const;
};

#endif
