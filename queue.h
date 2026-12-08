
#ifndef QUEUE_H
#define QUEUE_H

class Queue {
private:
    struct Node {
        int visitId;
        Node* next;

        Node(int id)
            : visitId(id), next(nullptr) {}
    };

    Node* front;
    Node* rear;

public:
    Queue();
    ~Queue();

    // Prevent unsafe copying
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool enqueue(int visitId);
    bool dequeue(int& visitId);
    bool peek(int& visitId) const;

    bool isEmpty() const;
    void display() const;
};

#endif
