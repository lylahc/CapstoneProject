//
// Created by Lylah Camire on 4/27/26.
//

#ifndef CAPSTONEPROJECT_ALERTHEAP_H
#define CAPSTONEPROJECT_ALERTHEAP_H
#include "DiseaseReport.h"
#include <vector>

class AlertHeap {
public:
    void insert(const DiseaseReport& report); //adds new report to the heap
    DiseaseReport extractMax(); //removes and returns report with highest severity score, after removing heap reorganized
    DiseaseReport& getMax(); //looks at highest severity report without removing it
    bool isEmpty() const; //returns true if there are no reports in heap
    int getSize() const; //returns how many reports are in hepa
    void printAll() const; //prints every report in heap

private:
    std::vector<DiseaseReport> heap; //vector holding all disease objects
    void heapifyUp(int index); //after inserting new report at bottom, moves it up until it's in right position
    void heapifyDown(int index); //after removing top report, moves it down until in right position

};


#endif //CAPSTONEPROJECT_ALERTHEAP_H