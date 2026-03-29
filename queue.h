#ifndef QUEUE_H
#define QUEUE_H

struct Node {
    int data;// The value stored in the node
    Node* prev;// Pointer to the previous node in the queue
    Node* next;// Pointer to the next node in the queue
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}// Constructor to initialize a node with a given value and null pointers
};

class Queue {
private:
    Node* front;// Pointer to the front node of the queue
    Node* rear;//  Pointer to the rear node of the queue
    int size;// The number of elements in the queue
public:
    Queue();// Constructor to initialize an empty queue
    ~Queue();// Destructor to clean up memory used by the queue
    bool isEmpty();// Check if the queue is empty
    void enqueueFront(int val);// Add an element to the front of the queue
    void enqueueRear(int val);// Add an element to the rear of the queue
    int dequeueFront();// Remove an element from the front of the queue and return its value
    int dequeueRear();// Remove an element from the rear of the queue and return its value
    int peekFront();// Return the value at the front of the queue without removing it
    int peekRear();// Return the value at the rear of the queue without removing it
    void print();// Print the contents of the queue from front to rear
};

#endif // QUEUE_H