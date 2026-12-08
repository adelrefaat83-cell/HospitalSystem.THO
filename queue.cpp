
#include "queue.h"
#include <iostream>

using namespace std;

// Constructor
Queue::Queue() {
    front = nullptr;
    rear = nullptr;
}

// Destructor
Queue::~Queue() {
    int removedId;

    while (dequeue(removedId)) {
        // Remove all remaining nodes
    }
}

// Check if Queue is empty
bool Queue::isEmpty() const {
    return front == nullptr;
}

// Enqueue: add at the rear
bool Queue::enqueue(int visitId) {
    if (visitId <= 0) {
        return false;
    }

    Node* newNode = new Node(visitId);

    if (isEmpty()) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    return true;
}

// Dequeue: remove from the front
bool Queue::dequeue(int& visitId) {
    if (isEmpty()) {
        return false;
    }

    Node* temp = front;

    visitId = temp->visitId;

    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;

    return true;
}

// Peek: read front without removing it
bool Queue::peek(int& visitId) const {
    if (isEmpty()) {
        return false;
    }

    visitId = front->visitId;
    return true;
}

// Display Queue
void Queue::display() const {
    if (isEmpty()) {
        cout << "Queue is empty.\n";
        return;
    }

    Node* current = front;

    cout << "Front -> ";

    while (current != nullptr) {
        cout << current->visitId << " -> ";
        current = current->next;
    }

    cout << "NULL\n";
}
