
#include <iostream>
#include "clinic.h"

using namespace std;

int main() {
    Clinic general(1, "General Medicine");
    Clinic dentistry(2, "Dentistry");

    cout << "=== Assign Doctors ===\n";

    cout << general.assignDoctor(101) << endl;
    cout << dentistry.assignDoctor(102) << endl;

    cout << "\n=== Invalid Doctor Test ===\n";
    cout << general.assignDoctor(-1) << endl;

    cout << "\n=== Clinic Information ===\n";
    general.displayInfo();
    dentistry.displayInfo();

    cout << "\n=== Add Visits ===\n";

    general.enqueueVisit(5001);
    general.enqueueVisit(5002);
    general.enqueueVisit(5003);

    dentistry.enqueueVisit(6001);
    dentistry.enqueueVisit(6002);

    cout << "\n=== General Medicine Queue ===\n";
    general.displayQueue();

    cout << "\n=== Dentistry Queue ===\n";
    dentistry.displayQueue();

    cout << "\n=== Call Next Visit: General ===\n";

    int visitId;

    if (general.callNextVisit(visitId))
        cout << "Called Visit ID: " << visitId << endl;

    cout << "\n=== Queues After Calling ===\n";

    general.displayQueue();
    dentistry.displayQueue();

    cout << "\n=== Queue Independence Test ===\n";

    cout << "General Empty: "
         << general.isQueueEmpty() << endl;

    cout << "Dentistry Empty: "
         << dentistry.isQueueEmpty() << endl;

    return 0;
}
