#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "Vector.h"
#include <stdexcept>

// Storing one heap entry.
// nodeID is the node this entry refers to.
// distance is the current best-known distance from the source node to this node.
class HeapEntry {
    public:
        int nodeID;   // node this entry refers to
        int distance; // distance from the source node to this node

        HeapEntry(int id = 0, int d = 0) {
            nodeID = id;
            distance = d;
        }
};

// Implementing a binary min-heap for Dijkstra.
// If Dijkstra finds a better distance for a node, we add the node with its new distance to the heap.
// We do not remove the old distance because searching for it inside the heap would be extra work.
// This means the same node may appear more than once, and Dijkstra skips the old entry later.
class MinHeap {
    private:
        Vector<HeapEntry> data; // storing the heap entries in an array

        // Getting the parent index of the node at index i.
        int parent(int i) const {
            return (i - 1) / 2;
        }

        // Getting the left child index of the node at index i.
        int leftChild(int i) const {
            return 2 * i + 1;
        }

        // Getting the right child index of the node at index i.
        int rightChild(int i) const {
            return 2 * i + 2;
        }

        // Swapping two entries in the heap.
        void swap(int i, int j) {
            HeapEntry temp = data[i];
            data[i] = data[j];
            data[j] = temp;
        }

        // Moving an entry upward until the heap order is correct again.
        void bubbleUp(int i) {
            while (i > 0 && data[i].distance < data[parent(i)].distance) {
                swap(i, parent(i));
                i = parent(i);
            }
        }

        // Moving an entry downward until the heap order is correct again.
        void bubbleDown(int i) {
            int n = data.getSize();

            while (true) {
                int smallest = i;
                int left = leftChild(i);
                int right = rightChild(i);

                // Checking whether the left child is smaller.
                if (left < n && data[left].distance < data[smallest].distance) {
                    smallest = left;
                }

                // Checking whether the right child is smaller.
                if (right < n && data[right].distance < data[smallest].distance) {
                    smallest = right;
                }

                // Stopping when the current entry is already smaller than both children.
                if (smallest == i) {
                    break;
                }

                // Swapping with the smaller child and continuing downward.
                swap(i, smallest);
                i = smallest;
            }
        }

    public:
        // Adding a new node and distance entry to the heap.
        void push(int nodeID, int distance) {
            data.push_back(HeapEntry(nodeID, distance));

            // Moving the new entry upward if it is smaller than its parent.
            bubbleUp(data.getSize() - 1);
        }

        // Removing and returning the entry with the smallest distance.
        HeapEntry popMin() {
            if (isEmpty()) {
                throw std::runtime_error("MinHeap: popMin called on empty heap");
            }

            HeapEntry minEntry = data[0];

            // Moving the last entry to the root before removing the last position.
            data[0] = data[data.getSize() - 1];
            data.pop_back();

            // Restoring heap order after changing the root.
            if (!isEmpty()) {
                bubbleDown(0);
            }

            return minEntry;
        }

        // Checking whether the heap is empty.
        bool isEmpty() const {
            return data.getSize() == 0;
        }

        // Returning the number of entries currently stored in the heap.
        int getSize() const {
            return data.getSize();
        }
};

#endif