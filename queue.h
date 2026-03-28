#ifndef QUEUE_H
#define QUEUE_H

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

class Queue {
private:
    Node* front;
    Node* rear;
    int size;
public:
    Queue();
    ~Queue();
    bool isEmpty();
    void enqueueFront(int val);
    void enqueueRear(int val);
    int dequeueFront();
    int dequeueRear();
    int peekFront();
    int peekRear();
    void print();
};

#endif // QUEUE_H