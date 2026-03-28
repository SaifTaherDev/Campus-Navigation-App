#include "queue.h"
#include <iostream>
using namespace std;

Queue::Queue() : front(nullptr), rear(nullptr), size(0) {}

Queue::~Queue() {
    while (!isEmpty()) dequeueFront();
}

bool Queue::isEmpty() {
    return size == 0;
}

void Queue::enqueueFront(int val) {
    Node* newNode = new Node(val);
    if (isEmpty()) {
        front = rear = newNode;
    } else {
        newNode->next = front;
        front->prev = newNode;
        front = newNode;
    }
    size++;
}

void Queue::enqueueRear(int val) {
    Node* newNode = new Node(val);
    if (isEmpty()) {
        front = rear = newNode;
    } else {
        newNode->prev = rear;
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

int Queue::dequeueFront() {
    if (isEmpty()) {
        cout << "Queue is empty\n";
        return -1;
    }
    Node* temp = front;
    int val = temp->data;
    front = front->next;
    if (front) front->prev = nullptr;
    else rear = nullptr;
    delete temp;
    size--;
    return val;
}

int Queue::dequeueRear() {
    if (isEmpty()) {
        cout << "Queue is empty\n";
        return -1;
    }
    Node* temp = rear;
    int val = temp->data;
    rear = rear->prev;
    if (rear) rear->next = nullptr;
    else front = nullptr;
    delete temp;
    size--;
    return val;
}

int Queue::peekFront() {
    if (isEmpty()) { cout << "Queue is empty\n"; return -1; }
    return front->data;
}

int Queue::peekRear() {
    if (isEmpty()) { cout << "Queue is empty\n"; return -1; }
    return rear->data;
}

void Queue::print() {
    Node* curr = front;
    cout << "Queue: ";
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}