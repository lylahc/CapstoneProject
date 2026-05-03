//
// Created by Lylah Camire on 4/27/26.
//

#include "AlertHeap.h"

//returns true if vector has zero elements
bool AlertHeap::isEmpty() const {
    return heap.empty();
}

//returns how many elemnts in vector
int AlertHeap::getSize() const {
    return heap.size();
}

//returns reference to the report w highest severity score (without removing)
DiseaseReport& AlertHeap::getMax() {
    return heap[0];
}

//prints all reports in heap
void AlertHeap::printAll() const {
    for (const DiseaseReport& report : heap) {
        report.print();
    }
}

//moves newly inserted report up head until in right position
void AlertHeap::heapifyUp(int index) {
    while (index > 0) { //keeps going until reach top
        int parent = (index - 1) / 2; //formula to find parent in heap
        if (heap[index].severityScore > heap[parent].severityScore) { //checks if current report has higher severity score than its parent
            std::swap(heap[index], heap[parent]); //if yes, swaps current report w its parent
            index = parent; //updates index to parent's position
        } else {
            break; //report is in right place
        }
    }
}

//moves report down heap until in right position
void AlertHeap::heapifyDown(int index) {
    int size = heap.size(); //stores current heap size

    while (true) {
        int largest = index; //assume current is largest
        int left = 2 * index + 1; //left child index
        int right = 2 * index + 2; //right child index

        //check if left child has higher severity than the current
        if (left < size && heap[left].severityScore > heap[largest].severityScore) {
            largest = left;
        }

        //check if right child has higher severity than current
        if (right < size && heap[right].severityScore > heap[largest].severityScore) {
            largest = right;
        }

        //if largest is not the current swap it w largest child and continue moving down
        if (largest != index) {
            std::swap(heap[index], heap[largest]);
            index = largest;

        } else {
            break; //current is in right place
        }
    }
}

//takes new report and adds it to heap
void AlertHeap::insert(const DiseaseReport& report) {
    heap.push_back(report); //adds new report to very end of vector
    heapifyUp(heap.size() - 1); //calls heapifyUp on last index (where new report is)
}

//remove and return report w highest severity score
DiseaseReport AlertHeap::extractMax() {
    DiseaseReport max = heap[0]; //save top report before removing
    heap[0] = heap.back(); //moves last element in vector to top to fill gap in index 0 when its removed
    heap.pop_back(); //removes last element from vector since its already copied to index 0
    heapifyDown(0); //element at top is in wrong position so heapifyDown-ing it
    return max; //returns report w highest severity score
}
