
#include <iostream>
#include "queue.h"

using namespace std;

int main() {
    Queue generalQueue;
    Queue dentistryQueue;

    // Test empty queue
    cout << "=== Empty Queue Test ===\n";
    cout << generalQueue.isEmpty() << endl;

    // Enqueue visits
    generalQueue.enqueue(5001);
    generalQueue.enqueue(5002);
    generalQueue.enqueue(5003);

    dentistryQueue.enqueue(6001);
    dentistryQueue.enqueue(6002);

    cout << "\n=== General Medicine ===\n";
    generalQueue.display();

    cout << "\n=== Dentistry ===\n";
    dentistryQueue.display();

    // Peek
    int visitId;

    cout << "\n=== Peek Test ===\n";

    if (generalQueue.peek(visitId)) {
        cout << "Next Visit: " << visitId << endl;
    }

    // Dequeue
    cout << "\n=== Dequeue Test ===\n";

    if (generalQueue.dequeue(visitId)) {
        cout << "Called Visit: " << visitId << endl;
    }

    cout << "\n=== General Queue After Dequeue ===\n";
    generalQueue.display();

    // Invalid ID
    cout << "\n=== Invalid ID Test ===\n";
    cout << generalQueue.enqueue(-1) << endl;

    // Remove remaining elements
    generalQueue.dequeue(visitId);
    generalQueue.dequeue(visitId);

    cout << "\n=== Empty After Dequeue ===\n";
    cout << generalQueue.isEmpty() << endl;

    cout << "\n=== Dequeue Empty Queue ===\n";
    cout << generalQueue.dequeue(visitId) << endl;

    return 0;
}
