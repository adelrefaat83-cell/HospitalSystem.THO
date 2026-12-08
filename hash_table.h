
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "models.h"

class HashTable {
private:
    static const int TABLE_SIZE = 101;

    struct Node {
        Patient* patient;
        Node* next;

        Node(Patient* p)
            : patient(p), next(nullptr) {}
    };

    Node* buckets[TABLE_SIZE];

    int hashFunction(int id) const;

public:
    HashTable();
    ~HashTable();

    // Prevent unsafe copying
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(Patient* patient);
    Patient* search(int id) const;
    bool remove(int id);

    void display() const;
};

#endif
