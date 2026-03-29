#include "Queue.h"
#include <iostream>
using namespace std;

Queue::Queue() : front(nullptr), rear(nullptr), size(0) {} // Constructor initializes an empty queue

Queue::~Queue() {
    while (!isEmpty()) dequeueFront(); // Destructor cleans up all nodes to prevent memory leaks
}

bool Queue::isEmpty() {
    return size == 0;// Check if the queue is empty by checking the size
}

void Queue::enqueueFront(int val) { // Add an element to the front of the queue
    Node* newNode = new Node(val); // Create a new node with the given value
    if (isEmpty()) {
        front = rear = newNode; // If the queue is empty, both front and rear point to the new node
    } else {
        newNode->next = front;// Link the new node to the current front node
        front->prev = newNode;// Link the new node to the current front node
        front = newNode; // Update the front pointer to the new node
    }
    size++; // Increment the size of the queue
}

void Queue::enqueueRear(int val) { // Add an element to the rear of the queue
    Node* newNode = new Node(val); // Create a new node with the given value
    if (isEmpty()) {// If the queue is empty, both front and rear point to the new node
        front = rear = newNode; // If the queue is empty, both front and rear point to the new node
    } else { // Link the new node to the current rear node
        newNode->prev = rear;// Link the new node to the current rear node
        rear->next = newNode;// Link the new node to the current rear node
        rear = newNode;// Update the rear pointer to the new node
    }
    size++; // Increment the size of the queue
}

int Queue::dequeueFront() { // Remove an element from the front of the queue
    if (isEmpty()) {// If the queue is empty, print a message and return -1
        cout << "Queue is empty\n";// If the queue is empty, print a message and return -1
        return -1;// If the queue is empty, print a message and return -1
    }
    Node* temp = front;// Store the current front node in a temporary variable
    int val = temp->data;// Store the value of the front node to return later
    front = front->next;// Update the front pointer to the next node
    if (front) front->prev = nullptr; // If the new front node exists, set its previous pointer to nullptr
    else rear = nullptr;// If the queue is now empty, set rear to nullptr
    delete temp;// Delete the old front node to free memory
    size--;// Decrement the size of the queue
    return val;// Return the value of the dequeued node
}

int Queue::dequeueRear() {// Remove an element from the rear of the queue
    if (isEmpty()) {// If the queue is empty, print a message and return -1
        cout << "Queue is empty\n";// If the queue is empty, print a message and return -1
        return -1;// If the queue is empty, print a message and return -1
    }
    Node* temp = rear;// Store the current rear node in a temporary variable
    int val = temp->data;// Store the value of the rear node to return later
    rear = rear->prev;// Update the rear pointer to the previous node
    if (rear) rear->next = nullptr;// If the new rear node exists, set its next pointer to nullptr
    else front = nullptr;// If the queue is now empty, set front to nullptr
    delete temp;// Delete the old rear node to free memory
    size--;// Decrement the size of the queue
    return val;// Return the value of the dequeued node
}

int Queue::peekFront() {// Return the value at the front of the queue without removing it
    if (isEmpty()) { cout << "Queue is empty\n"; return -1; }// If the queue is empty, print a message and return -1
    return front->data;// Return the value of the front node
}

int Queue::peekRear() {// Return the value at the rear of the queue without removing it
    if (isEmpty()) { cout << "Queue is empty\n"; return -1; }// If the queue is empty, print a message and return -1
    return rear->data;// Return the value of the rear node
}

void Queue::print() {// Print the contents of the queue from front to rear
    Node* curr = front;// Start from the front node
    cout << "Queue: ";// Print a header for the queue contents
    while (curr) {// Iterate through the queue until the end is reached
        cout << curr->data << " ";// Print the data of the current node followed by a space
        curr = curr->next;// Move to the next node in the queue
    }// After printing all nodes, print a newline for better formatting
    cout << endl;
}