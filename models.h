
#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Patient {
    int id;
    std::string name;
    int age;
    std::string phone;
};

struct Doctor {
    int id;
    std::string name;
    int clinicId;
};

enum class VisitStatus {
    Waiting,
    Called,
    Completed,
    Cancelled
};

struct Visit {
    int id;
    int patientId;
    int clinicId;
    VisitStatus status;
};

#endif
