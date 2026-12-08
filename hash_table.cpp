
#include "hash_table.h"
#include <iostream>

using namespace std;

// Constructor
HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        buckets[i] = nullptr;
    }
}

// Destructor
HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* current = buckets[i];

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;

            // Delete the hash node only.
            // Patient objects belong to PatientList.
            delete temp;
        }

        buckets[i] = nullptr;
    }
}

// Hash Function
int HashTable::hashFunction(int id) const {
    return id % TABLE_SIZE;
}

// Insert Patient Pointer
bool HashTable::insert(Patient* patient) {
    if (patient == nullptr || patient->id <= 0) {
        return false;
    }

    // Prevent duplicate IDs
    if (search(patient->id) != nullptr) {
        return false;
    }

    int index = hashFunction(patient->id);

    // Create a new node
    Node* newNode = new Node(patient);

    // Insert at the beginning of the chain
    newNode->next = buckets[index];
    buckets[index] = newNode;

    return true;
}

// Search Patient
Patient* HashTable::search(int id) const {
    if (id <= 0) {
        return nullptr;
    }

    int index = hashFunction(id);

    Node* current = buckets[index];

    while (current != nullptr) {
        if (current->patient->id == id) {
            return current->patient;
        }

        current = current->next;
    }

    return nullptr;
}

// Remove Patient Pointer
bool HashTable::remove(int id) {
    if (id <= 0) {
        return false;
    }

    int index = hashFunction(id);

    Node* current = buckets[index];
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->patient->id == id) {

            if (previous == nullptr) {
                buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }

            // Delete hash node only
            delete current;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

// Display Hash Table
void HashTable::display() const {
    bool empty = true;

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (buckets[i] != nullptr) {
            empty = false;

            cout << "Bucket [" << i << "]: ";

            Node* current = buckets[i];

            while (current != nullptr) {
                cout << current->patient->id;

                if (current->next != nullptr) {
                    cout << " -> ";
                }

                current = current->next;
            }

            cout << " -> NULL\n";
        }
    }

    if (empty) {
        cout << "Hash Table is empty.\n";
    }
}
